// Espmon's screen (espmon.zip's espmon.hpp: labels, value readouts, bars and the
// scrolling graph), without uix, so gfx2 and gfx3 draw the same screen from
// the same code. What each library does differently is in its painter
// (../gfx2/bench_cases.hpp and ../gfx3/src/bench_cases.hpp). No gfx here.
//
// The layout, the graph's sample mapping and its ring buffer are espmon.hpp's.
// The libraries needn't work alike, or look exactly alike: each painter draws
// the way that suits its library. A frame is drawn as uix draws it: into a
// strip buffer, a dirty rectangle at a time, each control clipped to the strip.
//
// A painter has:
//   ink                      a color ready to draw with
//   ink make(r, g, b, a)     one
//   ink solid(ink)           one without its alpha
//   uint16_t raw(ink)        what it's stored as
//   strip(w, h), backing(w, h)   sets the bitmaps' sizes (over the bench's memory)
//   strip_data(), strip_stride() the strip's memory
//   ring_fill(x1, y1, x2, y2)    black, in the backing
//   fill(x1, y1, x2, y2, ink)    a rectangle in the strip
//   gradient(x1, y1, x2, y2, end)    green to red across the rectangle, dimmed past end
//   frame(x1, y1, x2, y2, ink)   an outline in the strip
//   line(points, n, ink, w, clip...)     the graph's anti-aliased line, in the backing
//   copy(dx, dy, sx1, sy1, sx2, sy2)     part of the backing to the strip
//   value(i, text, w, h)     sets readout i's text, fitted to its box
//   value(i, x, y, ink)      draws it, its box's top left at x, y
//   section(i, text, w, h)   sets a vertical label's text
//   section(i, x, y, ink)    draws it
//   release()                gives back what's kept between draws
#ifndef ESPMON_SCENE_HPP
#define ESPMON_SCENE_HPP
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#ifndef ARDUINO
#include <type_traits>
#endif

namespace espmon_bench {
struct pt {
    int16_t x, y;
};
struct box {
    int x1, y1, x2, y2;
    int width() const { return x2 - x1 + 1; }
    int height() const { return y2 - y1 + 1; }
    bool touches(const box& r) const { return x1 <= r.x2 && r.x1 <= x2 && y1 <= r.y2 && r.y1 <= y2; }
};
static constexpr int k_width = 320, k_height = 240;
static constexpr int k_strip_bytes = 320 * 48 * 2;
static constexpr int k_samples = 101;

// A display Espmon has to run on, and what there is to draw in
//   partial   an SPI panel, with no PSRAM behind it: strips in a buffer of a tenth of a
//             frame, and at most 32 KB
//   direct    an RGB panel: straight into its frame buffer, which is in PSRAM
struct panel {
    const char* name;
    int width, height;
    bool direct;
    constexpr size_t frame_bytes() const { return size_t(width) * size_t(height) * 2u; }
    constexpr size_t buffer_bytes() const { return direct ? frame_bytes() : frame_bytes() / 10 < 32768 ? frame_bytes() / 10 : 32768; }
};
static constexpr panel k_panels[] = {
    {"240x135 partial", 240, 135, false},   // TTGO T-Display
    {"320x240 partial", 320, 240, false},   // the "cheap yellow display"
    {"800x480 direct", 800, 480, true},
    {"1024x600 direct", 1024, 600, true},
};

// the last 101 samples of one value
class history {
    uint8_t m_v[k_samples];
    int m_first, m_count;

   public:
    history() : m_v(), m_first(0), m_count(0) {}
    void clear() { m_first = m_count = 0; }
    int size() const { return m_count; }
    uint8_t at(int i) const {
        i += m_first;
        return m_v[i >= k_samples ? i - k_samples : i];
    }
    void put(uint8_t v) {
        if (m_count < k_samples) {
            m_v[m_count++] = v;
        } else {
            m_v[m_first] = v;
            if (++m_first == k_samples) m_first = 0;
        }
    }
};

// Espmon's data: four values that wander
class feed {
    uint32_t m_seed;
    int m_v[4];

   public:
    history lines[4];
    feed() { reset(); }
    void reset() {
        m_seed = 12345;
        const int start[4] = {60, 110, 160, 210};
        for (int i = 0; i < 4; ++i) {
            m_v[i] = start[i];
            lines[i].clear();
        }
    }
    void step() {
        for (int i = 0; i < 4; ++i) {
            m_seed = m_seed * 1103515245u + 12345u;
            int v = m_v[i] + int((m_seed >> 16) % 41) - 20;
            v = v < 0 ? 0 : v > 255 ? 255 : v;
            m_v[i] = v;
            lines[i].put(uint8_t(v));
        }
    }
    void fill() {
        for (int i = 0; i < k_samples; ++i) step();
    }
    int value(int i) const { return m_v[i]; }
};

template <typename Painter>
class scene {
    using ink = typename Painter::ink;
    Painter& p;
    ink m_colors[4], m_backs[4], m_gray, m_black, m_white;
    pt m_points[k_samples];
    int m_width, m_height, m_strip_bytes;
    bool m_direct;
    int m_ring_x;
    box m_graph;
    box m_sections[2], m_values[4], m_bars[4];
    char m_text[4][8];

    static int grid_offset(int span, int k) { return (span * k + 5) / 10; }

    // ---- the graph (espmon.hpp's graph control) ----
    // each line's samples from first on, into the ring's columns, clipped to [cx1, cx2]
    void graph_lines(const feed& f, int first, int cx1, int cx2, int dx) {
        const int w = m_graph.width(), h = m_graph.height();
        const int aw = w - 2, ah = h - 2, line = (h + 29) / 30;
        for (int l = 0; l < 4; ++l) {
            const history& s = f.lines[l];
            const int n = s.size();
            if (n < 2 || first >= n) continue;
            int k = 0;
            for (int j = first; j < n; ++j) {
                const int x = 1 + (j * (aw - 1) + (k_samples - 2)) / (k_samples - 1);
                const int y = 1 + ((255 - s.at(j)) * (ah - 1) + 254) / 255;
                const pt q = {int16_t((x > aw ? aw : x) + dx), int16_t(y)};
                if (k >= 2 && m_points[k - 1].y == q.y && m_points[k - 2].y == q.y) m_points[k - 1] = q;
                else m_points[k++] = q;
            }
            p.line(m_points, k, m_colors[l], line, cx1, 0, cx2, h - 1);
        }
    }

   public:
    explicit scene(Painter& painter, int width = k_width, int height = k_height, int strip_bytes = k_strip_bytes, bool direct = false)
        : p(painter), m_width(width), m_height(height), m_strip_bytes(strip_bytes), m_direct(direct), m_ring_x(0) {
        // green, orange, white, purple, at the graph's alpha of 192
        static const uint8_t c[4][3] = {{0, 128, 0}, {255, 165, 0}, {255, 255, 255}, {128, 0, 128}};
        for (int i = 0; i < 4; ++i) {
            m_colors[i] = p.make(c[i][0], c[i][1], c[i][2], 192);
            m_backs[i] = p.make(c[i][0] / 4, c[i][1] / 4, c[i][2] / 4, 255);
            m_text[i][0] = 0;
        }
        m_gray = p.make(128, 128, 128, 255);
        m_black = p.make(0, 0, 0, 255);
        m_white = p.make(255, 255, 255, 255);
        // espmon::init_screen()
        const int quarter = height / 4;
        m_sections[0] = {2, 4, width / 10 - 3, quarter - 4};
        m_sections[1] = {2, 4 + quarter + 3, width / 10 - 3, quarter * 2 - 1};
        const int half = m_sections[0].height() / 2, x = m_sections[0].x2 + 2;
        for (int i = 0; i < 4; ++i) {
            const int y = (i & 1) * (half + 2) + (i >> 1) * quarter + 4;
            m_values[i] = {x, y, x - 1 + width / 5, y + half};
            m_bars[i] = {x + 3 + width / 5, y, width - 1, y + half - 2};
        }
        const int graph_width = (width - 3) / 100 * 100 + 3, left = (width - graph_width) / 2;
        m_graph = {left, height / 2 + 1, left + graph_width - 1, height - 1};
    }
    // the graph alone, as tall as the screen
    void full_screen_graph() { m_graph = {8, 0, 310, 239}; }

    // redraws the graph's backing from every sample
    void rebuild(const feed& f) {
        m_ring_x = 0;
        p.backing(m_graph.width(), m_graph.height());
        p.ring_fill(0, 0, m_graph.width() - 1, m_graph.height() - 1);
        graph_lines(f, 0, 0, m_graph.width() - 1, 0);
    }
    // a sample has scrolled in: turns the ring, and redraws its tail
    void scroll(const feed& f) {
        const int w = m_graph.width(), h = m_graph.height(), aw = w - 2;
        const int step = (aw - 1) / (k_samples - 1), pad = (h + 29) / 30 / 2 + 1;
        m_ring_x = (m_ring_x + step) % w;
        const int l1 = aw - step - pad, l2 = w - 1, split = w - m_ring_x;
        struct {
            int l1, l2, dx;
        } pieces[2];
        int n = 0;
        if (l2 < split) {
            pieces[n++] = {l1, l2, m_ring_x};
        } else if (l1 >= split) {
            pieces[n++] = {l1, l2, m_ring_x - w};
        } else {
            pieces[n++] = {l1, split - 1, m_ring_x};
            pieces[n++] = {split, l2, m_ring_x - w};
        }
        for (int i = 0; i < n; ++i) p.ring_fill(pieces[i].l1 + pieces[i].dx, 0, pieces[i].l2 + pieces[i].dx, h - 1);
        for (int i = 0; i < n; ++i) {
            int first = (pieces[i].l1 - pad - 2 * step - 1) / step;
            if (first < 1) first = 1;
            graph_lines(f, first, pieces[i].l1 + pieces[i].dx, pieces[i].l2 + pieces[i].dx, pieces[i].dx);
        }
    }

   private:
    // gray where the strip is black (the same memory loop espmon.hpp has), in clip
    void grid_run(int x1, int y1, int x2, int y2, const box& clip) {
        if (x1 < clip.x1) x1 = clip.x1;
        if (y1 < clip.y1) y1 = clip.y1;
        if (x2 > clip.x2) x2 = clip.x2;
        if (y2 > clip.y2) y2 = clip.y2;
        uint8_t* row = p.strip_data() + size_t(y1) * p.strip_stride();
        const uint16_t gray = p.raw(m_gray);
        for (int y = y1; y <= y2; ++y, row += p.strip_stride()) {
            uint16_t* px = (uint16_t*)(void*)row;
            for (int x = x1; x <= x2; ++x) {
                if (px[x] == 0) px[x] = gray;
            }
        }
    }
    // r is the strip on the screen, and part what there is of it to draw
    void paint_graph(const box& r, const box& part) {
        const box clip = {part.x1 - r.x1, part.y1 - r.y1, part.x2 - r.x1, part.y2 - r.y1};
        const int w = m_graph.width(), h = m_graph.height(), ox = m_graph.x1 - r.x1, oy = m_graph.y1 - r.y1;
        const int y1 = oy < 0 ? -oy : 0, y2 = r.y2 < m_graph.y2 ? r.y2 - m_graph.y1 : h - 1;
        p.copy(ox, oy + y1, m_ring_x, y1, w - 1, y2);
        if (m_ring_x > 0) p.copy(ox + w - m_ring_x, oy + y1, 0, y1, m_ring_x - 1, y2);
        p.frame(ox, oy, ox + w - 1, oy + h - 1, m_gray);
        const int gy1 = y1 < 1 ? 1 : y1, gy2 = y2 > h - 2 ? h - 2 : y2;
        for (int k = 0; k <= 10; ++k) {
            const int x = ox + 1 + grid_offset(w - 3, k);
            grid_run(x, oy + gy1, x, oy + gy2, clip);
        }
        for (int k = 0; k <= 10; ++k) {
            const int y = 1 + grid_offset(h - 3, k);
            if (y >= gy1 && y <= gy2) grid_run(ox + 1, oy + y, ox + w - 2, oy + y, clip);
        }
    }
    // espmon.hpp's bar control; the second of each pair has a gradient under it
    void paint_bar(int i, int v, const box& r) {
        const box& b = m_bars[i];
        const int ox = b.x1 - r.x1, oy = b.y1 - r.y1, w = b.width(), h = b.height();
        const int x_end = v * w / 255 - 1;
        int y_end = h - 1;
        if (i & 1) {
            y_end = h * 2 / 3;
            p.gradient(ox, oy + y_end + 1, ox + w - 1, oy + h - 1, ox + x_end);
        }
        if (x_end >= 0) p.fill(ox, oy, ox + x_end, oy + y_end, p.solid(m_colors[i]));
        p.fill(ox + x_end + 1, oy, ox + w - 1, oy + y_end, m_backs[i]);
    }

   public:
    // sets the readouts, as a data packet does (v: the feed, or null for "---")
    void values(const feed* f) {
        for (int i = 0; i < 4; ++i) {
            char s[8];
            if (f == nullptr) strcpy(s, "---");
            else snprintf(s, sizeof(s), (i & 1) ? "%dC" : "%d%%", (f->value(i) & 0xFF) * 100 / 255);
            if (strcmp(s, m_text[i]) != 0) {
                strcpy(m_text[i], s);
                p.value(i, m_text[i], m_values[i].width(), m_values[i].height());
            }
        }
    }
    void sections() {
        p.section(0, "CPU", m_sections[0].width(), m_sections[0].height());
        p.section(1, "GPU", m_sections[1].width(), m_sections[1].height());
    }
    // draws what's in part. r is where the memory is on the screen
    void paint_part(const box& r, const box& part, const feed* f, bool graph_only) {
        p.fill(part.x1 - r.x1, part.y1 - r.y1, part.x2 - r.x1, part.y2 - r.y1, m_black);
        if (!graph_only) {
            for (int i = 0; i < 2; ++i) {
                if (m_sections[i].touches(part)) p.section(i, m_sections[i].x1 - r.x1, m_sections[i].y1 - r.y1, m_white);
            }
            for (int i = 0; i < 4; ++i) {
                if (m_values[i].touches(part)) p.value(i, m_values[i].x1 - r.x1, m_values[i].y1 - r.y1, m_white);
                if (m_bars[i].touches(part)) paint_bar(i, f != nullptr ? f->value(i) : 0, r);
            }
        }
        if (m_graph.touches(part)) paint_graph(r, part);
    }
    // draws part of the screen, a strip at a time. flush(x, y, w, h) gets each one
    template <typename Flush>
    void paint(const box& dirty, const feed* f, bool graph_only, Flush flush) {
        const int lines = m_direct ? dirty.height() : m_strip_bytes / (dirty.width() * 2);
        for (int y = dirty.y1; y <= dirty.y2; y += lines) {
            const box part = {dirty.x1, y, dirty.x2, y + lines - 1 < dirty.y2 ? y + lines - 1 : dirty.y2};
            // where the memory is on the screen: this part of it, or all of it
            const box r = m_direct ? whole() : part;
            p.strip(r.width(), r.height());
            paint_part(r, part, f, graph_only);
            flush(part.x1, part.y1, part.width(), part.height());
        }
    }
    const box& graph_box() const { return m_graph; }
    box whole() const { return box{0, 0, m_width - 1, m_height - 1}; }
    // what a data packet changes, but for the graph
    box readouts() const { return box{m_values[0].x1, 0, m_width - 1, m_height / 2 - 1}; }
    size_t backing_bytes() const { return size_t(m_graph.width()) * size_t(m_graph.height()) * 2u; }
};

// The cases, for either library's painter. Each call is a whole frame, from
// the data arriving to the last strip.
//   screen empty    Espmon with no data yet, all of it
//   screen full     every sample, all of it: the graph's lines are redrawn too
//   screen scroll   a data packet: the readouts, the bars and the graph's tail
//   graph ...       the same for a graph as tall as the screen, and nothing else
//   ... lines       only the graph's lines, into its backing (no strips)
template <typename Painter, typename Ctx, typename Capture>
void run_cases(Painter& p, const char* variant, Ctx& ctx, Capture capture) {
    static feed f;
    const box whole = {0, 0, k_width - 1, k_height - 1};
    for (int g = 0; g < 2; ++g) {
        scene<Painter> s(p);
        if (g) s.full_screen_graph();
        const char* const group = g ? "graph" : "screen";
        const box readouts = s.readouts();
        const box area = g ? s.graph_box() : whole;
        auto quiet = [](int, int, int, int) {};
        auto image = [&](const char* name) {
            capture(group, name, variant, [&](auto flush) { s.paint(area, f.lines[0].size() ? &f : nullptr, g != 0, flush); });
        };
        f.reset();
        auto empty = [&] {
            if (!g) {
                s.sections();
                s.values(nullptr);
            }
            s.rebuild(f);
            s.paint(area, nullptr, g != 0, quiet);
        };
        ctx.run(group, "empty", variant, empty);
        empty();
        image("empty");
        f.fill();
        auto full = [&] {
            if (!g) s.values(&f);
            s.rebuild(f);
            s.paint(area, &f, g != 0, quiet);
        };
        ctx.run(group, "full", variant, full);
        full();
        image("full");
        ctx.run(group, "full lines", variant, [&] { s.rebuild(f); });
        s.rebuild(f);
        auto scroll = [&] {
            f.step();
            s.scroll(f);
            if (!g) {
                s.values(&f);
                s.paint(readouts, &f, false, quiet);
            }
            s.paint(s.graph_box(), &f, true, quiet);
        };
        ctx.run(group, "scroll", variant, scroll);
        f.reset();
        f.fill();
        s.rebuild(f);
        for (int i = 0; i < 150; ++i) scroll();
        image("scroll");
        ctx.run(group, "scroll lines", variant, [&] {
            f.step();
            s.scroll(f);
        });
    }
}
// Espmon on each of the displays it has to run on, in the memory it has there (see panel).
//   full     every sample, all of the screen: the slowest frame there is
//   scroll   a data packet: what it does several times a second
// make(panel, backing) gives a painter, or null where there's no memory for it
template <typename Painter, typename Ctx, typename Make, typename Capture>
void run_panels(Ctx& ctx, Make make, Capture capture) {
    static feed f;
    for (const panel& d : k_panels) {
        size_t backing = 0;
        {
            // (only its layout)
            struct none final {
                struct ink {};
                ink make(int, int, int, int) const { return ink(); }
            } nothing;
            backing = scene<none>(nothing, d.width, d.height, int(d.buffer_bytes()), d.direct).backing_bytes();
        }
        Painter* const p = make(d, backing);
        if (p == nullptr) continue;
        scene<Painter> s(*p, d.width, d.height, int(d.buffer_bytes()), d.direct);
        const auto quiet = [](int, int, int, int) {};
        f.reset();
        f.fill();
        s.sections();
        const auto full = [&] {
            s.values(&f);
            s.rebuild(f);
            s.paint(s.whole(), &f, false, quiet);
        };
        ctx.run(d.name, "full", "", full);
        full();
        ctx.run(d.name, "scroll", "", [&] {
            f.step();
            s.scroll(f);
            s.values(&f);
            s.paint(s.readouts(), &f, false, quiet);
            s.paint(s.graph_box(), &f, true, quiet);
        });
        capture(*p, d, [&](auto flush) { s.paint(s.whole(), &f, false, flush); });
    }
}
// the desktop runner saves a picture of each frame, put together from its strips
template <typename Painter, typename Paint, typename OnImage>
void capture(Painter& p, const char* group, const char* name, const char* variant, Paint paint, OnImage on_image) {
#ifdef ARDUINO
    (void)p, (void)group, (void)name, (void)variant, (void)paint, (void)on_image;  // (no memory for it)
#else
    static uint8_t screen[k_width * k_height * 2];
    memset(screen, 0, sizeof(screen));
    paint([&](int x, int y, int w, int h) {
        for (int i = 0; i < h; ++i) memcpy(screen + size_t((y + i) * k_width + x) * 2, p.strip_data() + size_t(i) * p.strip_stride(), size_t(w) * 2);
    });
    char title[32];
    snprintf(title, sizeof(title), "%s %s", group, name);
    using bitmap_type = std::remove_const_t<std::remove_reference_t<decltype(p.strip_bitmap())>>;
    using size_type = std::remove_const_t<std::remove_reference_t<decltype(p.strip_bitmap().dimensions())>>;
    on_image(title, variant, bitmap_type(size_type(k_width, k_height), screen));
#endif
}
// the same, of a panel
template <typename Painter, typename Paint, typename OnImage>
void capture_panel(Painter& p, const panel& d, Paint paint, OnImage on_image) {
#ifdef ARDUINO
    (void)p, (void)d, (void)paint, (void)on_image;
#else
    static uint8_t screen[1024 * 600 * 2];
    paint([&](int x, int y, int w, int h) {
        const uint8_t* from = p.strip_data() + (d.direct ? size_t(y) * p.strip_stride() + size_t(x) * 2u : 0u);
        for (int i = 0; i < h; ++i) memcpy(screen + size_t((y + i) * d.width + x) * 2, from + size_t(i) * p.strip_stride(), size_t(w) * 2);
    });
    using bitmap_type = std::remove_const_t<std::remove_reference_t<decltype(p.strip_bitmap())>>;
    using size_type = std::remove_const_t<std::remove_reference_t<decltype(p.strip_bitmap().dimensions())>>;
    on_image(d.name, "", bitmap_type(size_type(d.width, d.height), screen));
#endif
}
}  // namespace espmon_bench
#endif
