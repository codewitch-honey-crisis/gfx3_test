#include <gfx_draw_image.hpp>
#include <gfx_vector_image.hpp>
namespace gfx {
namespace {
using helpers::paint_rgba;
// Rasterizes a picture's shapes for one draw. It's all in the image's memory, so
// the decoder and the rasterizer have the stack to themselves.
class shape_renderer final : public vector_image_sink {
    const helpers::shapes_draw& m_draw;
    helpers::raster_xform m_x;
    draw_cache m_own;
    draw_cache* m_cache;
    paint_rgba m_px[GFX_PAINT_CHUNK];
    uint8_t m_al[GFX_PAINT_CHUNK];

    // a gradient, rendered a chunk at a time and passed on with the coverage in its alpha
    template <typename Gradient>
    struct gradient_spans final {
        helpers::gradient_context<paint_rgba, Gradient> context;
        shape_renderer& owner;
        gradient_spans(const Gradient& g, shape_renderer& o)
            : context(g, matrix::create_translate(0, 0), o.m_draw.opacity, o.m_draw.transform, o.m_cache), owner(o) {}
        gfx_result run(int x, int y, int len, const uint8_t* cov, uint32_t uniform) {
            while (len > 0) {
                const int n = len < GFX_PAINT_CHUNK ? len : GFX_PAINT_CHUNK;
                context.fill(x, y, n, owner.m_px, owner.m_al);
                if (cov != nullptr || uniform != 255) {
                    for (int i = 0; i < n; ++i) owner.m_al[i] = uint8_t(helpers::div255(uint32_t(owner.m_al[i]) * (cov != nullptr ? cov[i] : uniform)));
                }
                const gfx_result r = owner.m_draw.target.pixels(x, y, n, owner.m_px, owner.m_al);
                if (r != gfx_result::success) return r;
                x += n;
                len -= n;
                if (cov != nullptr) cov += n;
            }
            return gfx_result::success;
        }
        gfx_result cover(int x, int y, int len, const uint8_t* cov) { return run(x, y, len, cov, 255); }
        gfx_result solid(int x, int y, int len, uint8_t a) { return run(x, y, len, nullptr, a); }
    };

    // the gradient in use: a few hundred bytes the stack doesn't have to hold
    using linear_type = linear_gradient<rgba_pixel<32>>;
    using radial_type = radial_gradient<rgba_pixel<32>>;
    union spans_room {
        gradient_spans<linear_type> linear;
        gradient_spans<radial_type> radial;
        spans_room() {}
        ~spans_room() {}
    } m_spans;

    gfx_result rasterize(const helpers::raster_source_ref& shape, const srect16& area, fill_rule rule, const helpers::raster_renderer_ref& to) {
        if (m_draw.clip_shape != nullptr) {
            return helpers::raster_rasterize_clipped_core(shape, rule, *m_draw.clip_shape, m_draw.clip_rule, area, m_cache, to, helpers::raster_clip_side::inside);
        }
        return helpers::raster_rasterize_core(shape, area, rule, m_cache, to);
    }
    // Setting up is in functions of its own, never inlined, so what it works with isn't on
    // the stack for the drawing.
    template <typename Gradient>
    GFX_NOINLINE helpers::raster_renderer_ref begin_gradient(const Gradient& gradient, bool* out_valid) {
        gradient_spans<Gradient>& spans = *new (helpers::place{&m_spans}) gradient_spans<Gradient>(gradient, *this);
        *out_valid = spans.context.valid();
        return helpers::make_raster_renderer(spans);
    }
    template <typename Gradient>
    gfx_result draw_gradient(const helpers::raster_source_ref& shape, const srect16& area, fill_rule rule, const Gradient& gradient) {
        bool valid;
        const helpers::raster_renderer_ref to = begin_gradient(gradient, &valid);
        const gfx_result r = valid ? rasterize(shape, area, rule, to) : gfx_result::success;
        reinterpret_cast<gradient_spans<Gradient>*>(&m_spans)->~gradient_spans<Gradient>();
        return r;
    }
    // the shape in use, moved to the destination
    using fill_edges = transformed_edges<geometry::view_type, helpers::raster_xform>;
    using line_edges = transformed_edges<stroke_edges<geometry::view_type>, helpers::raster_xform>;
    union edges_room {
        fill_edges fill;
        line_edges line;
        edges_room() {}
        ~edges_room() {}
    } m_edges;
    // false for one with nothing in the clip, which costs nothing more
    template <typename Edges>
    bool visible(const Edges& edges, srect16* out_area, helpers::raster_source_ref* out_shape) const {
        if (!edges.bounds(out_area)) return false;
        *out_area = out_area->normalize();
        if (!out_area->intersects(m_draw.clip)) return false;
        *out_area = out_area->crop(m_draw.clip);
        *out_shape = helpers::make_raster_source(edges);
        return true;
    }
    GFX_NOINLINE bool begin_fill(const geometry& shape, srect16* out_area, helpers::raster_source_ref* out_shape) {
        return visible(*new (helpers::place{&m_edges.fill}) fill_edges(shape.view(), m_x), out_area, out_shape);
    }
    GFX_NOINLINE bool begin_stroke(const geometry& shape, const stroke_style& style, srect16* out_area, helpers::raster_source_ref* out_shape) {
        stroke_style s = style;
        if (s.width.raw == 0) {
            // a pixel
            const uint32_t scale = m_x.max_scale(), w = scale == 0 ? 0 : (uint32_t(1) << 24) / scale;
            s.width.raw = w == 0 ? 1 : w > 0x3FFFFFu ? 0x3FFFFF : int32_t(w);
        }
        return visible(*new (helpers::place{&m_edges.line}) line_edges(stroke_edges<geometry::view_type>(shape.view(), helpers::stroke_params(s)), m_x), out_area, out_shape);
    }
    gfx_result draw(const helpers::raster_source_ref& shape, const srect16& area, fill_rule rule, const vector_paint& paint) {
        if (paint.linear != nullptr) return draw_gradient(shape, area, rule, *paint.linear);
        if (paint.radial != nullptr) return draw_gradient(shape, area, rule, *paint.radial);
        const uint8_t a = uint8_t(helpers::div255(uint32_t(paint.color.opacity8()) * m_draw.opacity));
        if (a == 0) return gfx_result::success;
        m_draw.target.color(paint.color.opacity8(a));
        return rasterize(shape, area, rule, helpers::make_raster_renderer(m_draw.target));
    }

   public:
    shape_renderer(const helpers::shapes_draw& draw, allocator& alloc)
        : m_draw(draw), m_x(draw.transform), m_own(alloc, 0, GFX_VECTOR_IMAGE_CACHE_SIZE), m_cache(draw.cache), m_px(), m_al(), m_spans(), m_edges() {
        // (a cache with nothing in it that can't grow is no cache)
        if (m_cache == nullptr || (m_cache->size() == 0 && !m_cache->can_grow())) m_cache = &m_own;
    }
    ~shape_renderer() = default;
    gfx_result fill(const geometry& shape, const vector_paint& paint, fill_rule rule) override {
        srect16 area;
        helpers::raster_source_ref edges;
        return begin_fill(shape, &area, &edges) ? draw(edges, area, rule, paint) : gfx_result::success;
    }
    gfx_result stroke(const geometry& shape, const vector_paint& paint, const stroke_style& style) override {
        srect16 area;
        helpers::raster_source_ref edges;
        return begin_stroke(shape, style, &area, &edges) ? draw(edges, area, fill_rule::non_zero, paint) : gfx_result::success;
    }
};
}  // namespace

gfx_result vector_image::draw_shapes(const helpers::shapes_draw& draw) const {
    helpers::shapes_draw d = draw;
    const unsigned doublings = m_decoder->doublings();
    if (doublings != 0) d.transform = matrix::from_raw(65536 >> doublings, 0, 0, 65536 >> doublings, 0, 0) * d.transform;
    void* const memory = m_alloc->allocate(m_alloc->state, sizeof(shape_renderer), alignof(shape_renderer));
    if (memory == nullptr) return gfx_result::out_of_memory;
    shape_renderer& r = *new (helpers::place{memory}) shape_renderer(d, *m_alloc);
    const gfx_result result = m_decoder->decode(r);
    r.~shape_renderer();
    m_alloc->deallocate(m_alloc->state, memory, sizeof(shape_renderer));
    return result;
}
}  // namespace gfx
