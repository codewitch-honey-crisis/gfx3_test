// Windows and Linux: a window that the screens are in, to try them on a PC
import { GENERATED } from './ui';

const UIX = "2.0.0";
const header = `${GENERATED}//
// The display: a window. It's Win32 on Windows, and X11 on anything else.
#ifndef UI_DISPLAY_HPP
#define UI_DISPLAY_HPP
#include "ui_types.hpp"

/// The display
extern ui::display_type lcd;
/// Opens the window, and gets the display ready to use
/// @return false if it couldn't
bool ui_display_initialize();
/// Draws what has to be drawn, and reads the mouse and the keyboard. Call it over and over
/// @return false once the window's been closed
bool ui_display_update();
#endif
`;
const source = (scale, title) => `${GENERATED}#include "ui_display.hpp"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>
#else
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <time.h>
#endif
#include <stdint.h>

// how many of the PC's pixels each of the display's is, across and down
static constexpr int scale = ${scale};
static constexpr int window_width = ui::width * scale, window_height = ui::height * scale;

ui::display_type lcd({ui::width, ui::height}, ui::display_palette());

// the display's pixels, as the panel would get them, and the window's: blue, green, red and a spare byte
alignas(16) static uint8_t frame[(size_t(ui::width) * ui::height * ui::pixel_type::bit_depth + 7) / 8];
static uint32_t window_pixels[size_t(window_width) * window_height];
static gfx::font_glyph_cache glyphs;
static gfx::static_draw_cache<16384> scratch;

static struct {
    int x, y;
    bool down, over;
} mouse = {};
static uix::key_data keys = {};
static bool closed = false;

// what's changed in the window, for whichever kind of window it is
static void show(int x, int y, int width, int height);

template <typename PixelType, typename PaletteType>
static uint32_t window_color(PixelType px, const PaletteType* palette) {
    gfx::rgb_pixel<24> color;
    if constexpr (PixelType::is_indexed) (void)palette->map(px, &color);
    else color = gfx::convert<gfx::rgb_pixel<24>>(px);
    (void)palette;
    return uint32_t(color.template channel<gfx::channel_name::R>()) << 16 | uint32_t(color.template channel<gfx::channel_name::G>()) << 8 | uint32_t(color.template channel<gfx::channel_name::B>());
}
static void flush(const uix::flush_info& info, void*) {
    const gfx::const_bitmap<ui::pixel_type, ui::palette_type> from({ui::width, ui::height}, frame, ui::display_palette());
    const uix::rect16& r = info.bounds;
    for (int y = r.y1; y <= r.y2; ++y) {
        for (int x = r.x1; x <= r.x2; ++x) {
            ui::pixel_type px;
            (void)from.point(gfx::point16(uint16_t(x), uint16_t(y)), &px);
            const uint32_t color = window_color(px, ui::display_palette());
            for (int j = 0; j < scale; ++j)
                for (int i = 0; i < scale; ++i) window_pixels[size_t(y * scale + j) * window_width + x * scale + i] = color;
        }
    }
    show(r.x1 * scale, r.y1 * scale, r.width() * scale, r.height() * scale);
    lcd.flush_complete();
}
static uix::pointer_input pointer([](uix::pointer_data& data, void*) {
    if (mouse.down) data.add(mouse.x / scale, mouse.y / scale);
    else if (mouse.over) data.hover(mouse.x / scale, mouse.y / scale);
});
static uix::key_input keyboard([](uix::key_data& data, void*) {
    data = keys;
    keys = uix::key_data{};
});
static void key_changed(uix::key_code key, uint32_t character, uint8_t modifiers, bool down) {
    if (!down) (void)keys.release(key, character, modifiers);
    else if (character != 0) (void)keys.type(character, modifiers);
    else (void)keys.press(key, modifiers);
}

#ifdef _WIN32
static HWND window = nullptr;

static void show(int x, int y, int width, int height) {
    const RECT r = {x, y, x + width, y + height};
    InvalidateRect(window, &r, FALSE);
}
static uix::key_code key_of(WPARAM key) {
    if (key >= VK_F1 && key <= VK_F12) return uix::key_code(int(uix::key_code::f1) + int(key - VK_F1));
    switch (key) {
        case VK_RETURN: return uix::key_code::enter;
        case VK_ESCAPE: return uix::key_code::escape;
        case VK_TAB: return uix::key_code::tab;
        case VK_BACK: return uix::key_code::backspace;
        case VK_DELETE: return uix::key_code::del;
        case VK_LEFT: return uix::key_code::left;
        case VK_RIGHT: return uix::key_code::right;
        case VK_UP: return uix::key_code::up;
        case VK_DOWN: return uix::key_code::down;
        case VK_HOME: return uix::key_code::home;
        case VK_END: return uix::key_code::end;
        case VK_PRIOR: return uix::key_code::page_up;
        case VK_NEXT: return uix::key_code::page_down;
        case VK_INSERT: return uix::key_code::insert;
        default: return uix::key_code::none;
    }
}
static uint8_t modifiers_now() {
    return uint8_t((GetKeyState(VK_SHIFT) < 0 ? uix::modifier_shift : 0) | (GetKeyState(VK_CONTROL) < 0 ? uix::modifier_control : 0) | (GetKeyState(VK_MENU) < 0 ? uix::modifier_alt : 0));
}
static LRESULT CALLBACK window_proc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            const HDC dc = BeginPaint(hwnd, &ps);
            BITMAPINFO info = {};
            info.bmiHeader.biSize = sizeof(info.bmiHeader);
            info.bmiHeader.biWidth = window_width;
            info.bmiHeader.biHeight = -window_height;  // (from the top down)
            info.bmiHeader.biPlanes = 1;
            info.bmiHeader.biBitCount = 32;
            info.bmiHeader.biCompression = BI_RGB;
            SetDIBitsToDevice(dc, 0, 0, window_width, window_height, 0, 0, 0, window_height, window_pixels, &info, DIB_RGB_COLORS);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_MOUSEMOVE: {
            mouse.x = GET_X_LPARAM(lparam);
            mouse.y = GET_Y_LPARAM(lparam);
            mouse.over = true;
            if (message == WM_LBUTTONDOWN) {
                mouse.down = true;
                SetCapture(hwnd);
            } else if (message == WM_LBUTTONUP) {
                mouse.down = false;
                ReleaseCapture();
            }
            TRACKMOUSEEVENT track = {sizeof(track), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&track);
            return 0;
        }
        case WM_MOUSELEAVE: mouse.over = false; return 0;
        case WM_CAPTURECHANGED: mouse.down = false; return 0;
        case WM_KEYDOWN:
            // (uix repeats keys itself)
            if ((lparam & 0x40000000) == 0 && key_of(wparam) != uix::key_code::none) key_changed(key_of(wparam), 0, modifiers_now(), true);
            return 0;
        case WM_CHAR:
            if ((lparam & 0x40000000) == 0 && wparam >= 32 && wparam != 127) key_changed(uix::key_code::character, uint32_t(wparam), modifiers_now(), true);
            return 0;
        case WM_KEYUP: {
            const uix::key_code key = key_of(wparam);
            key_changed(key != uix::key_code::none ? key : uix::key_code::character, 0, modifiers_now(), false);
            return 0;
        }
        case WM_DESTROY: closed = true; return 0;
        default: return DefWindowProcW(hwnd, message, wparam, lparam);
    }
}
static bool open_window() {
    SetProcessDPIAware();
    WNDCLASSW kind = {};
    kind.lpfnWndProc = window_proc;
    kind.hInstance = GetModuleHandleW(nullptr);
    kind.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));  // (IDC_ARROW)
    kind.lpszClassName = L"uix_window";
    if (RegisterClassW(&kind) == 0) return false;
    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT r = {0, 0, window_width, window_height};
    AdjustWindowRect(&r, style, FALSE);
    window = CreateWindowW(kind.lpszClassName, L${title}, style, CW_USEDEFAULT, CW_USEDEFAULT, r.right - r.left, r.bottom - r.top, nullptr, nullptr, kind.hInstance, nullptr);
    if (window == nullptr) return false;
    ShowWindow(window, SW_SHOWDEFAULT);
    return true;
}
static void read_window() {
    MSG message;
    while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
        // (a click that's down and up again in one go has to be seen as both)
        if (message.message == WM_LBUTTONDOWN || message.message == WM_LBUTTONUP) break;
    }
}
static void rest() { Sleep(5); }
#else
static Display* server = nullptr;
static Window window;
static XImage* image = nullptr;
static Atom delete_window;

static void show(int x, int y, int width, int height) {
    XPutImage(server, window, DefaultGC(server, DefaultScreen(server)), image, x, y, x, y, unsigned(width), unsigned(height));
}
static uix::key_code key_of(KeySym key) {
    if (key >= XK_F1 && key <= XK_F12) return uix::key_code(int(uix::key_code::f1) + int(key - XK_F1));
    switch (key) {
        case XK_Return:
        case XK_KP_Enter: return uix::key_code::enter;
        case XK_Escape: return uix::key_code::escape;
        case XK_Tab:
        case XK_ISO_Left_Tab: return uix::key_code::tab;
        case XK_BackSpace: return uix::key_code::backspace;
        case XK_Delete: return uix::key_code::del;
        case XK_Left: return uix::key_code::left;
        case XK_Right: return uix::key_code::right;
        case XK_Up: return uix::key_code::up;
        case XK_Down: return uix::key_code::down;
        case XK_Home: return uix::key_code::home;
        case XK_End: return uix::key_code::end;
        case XK_Page_Up: return uix::key_code::page_up;
        case XK_Page_Down: return uix::key_code::page_down;
        case XK_Insert: return uix::key_code::insert;
        default: return uix::key_code::none;
    }
}
static bool open_window() {
    server = XOpenDisplay(nullptr);
    if (server == nullptr) return false;
    const int screen = DefaultScreen(server);
    window = XCreateSimpleWindow(server, RootWindow(server, screen), 0, 0, unsigned(window_width), unsigned(window_height), 0, 0, 0);
    XStoreName(server, window, ${title});
    XSizeHints* const hints = XAllocSizeHints();
    hints->flags = PMinSize | PMaxSize;
    hints->min_width = hints->max_width = window_width;
    hints->min_height = hints->max_height = window_height;
    XSetWMNormalHints(server, window, hints);
    XFree(hints);
    delete_window = XInternAtom(server, "WM_DELETE_WINDOW", False);
    XSetWMProtocols(server, window, &delete_window, 1);
    XSelectInput(server, window, ExposureMask | ButtonPressMask | ButtonReleaseMask | PointerMotionMask | LeaveWindowMask | KeyPressMask | KeyReleaseMask);
    // (it takes 24-bit color, which any PC has had for a long time)
    image = XCreateImage(server, DefaultVisual(server, screen), unsigned(DefaultDepth(server, screen)), ZPixmap, 0, (char*)window_pixels, unsigned(window_width), unsigned(window_height), 32, 0);
    if (image == nullptr || image->bits_per_pixel != 32) return false;
    XMapWindow(server, window);
    return true;
}
static void read_window() {
    while (XPending(server) != 0) {
        XEvent e;
        XNextEvent(server, &e);
        switch (e.type) {
            case Expose: show(e.xexpose.x, e.xexpose.y, e.xexpose.width, e.xexpose.height); break;
            case MotionNotify:
                mouse.x = e.xmotion.x;
                mouse.y = e.xmotion.y;
                mouse.over = true;
                break;
            case LeaveNotify: mouse.over = false; break;
            case ButtonPress:
            case ButtonRelease:
                if (e.xbutton.button != Button1) break;
                mouse.x = e.xbutton.x;
                mouse.y = e.xbutton.y;
                mouse.down = e.type == ButtonPress;
                return;  // (a click that's down and up again in one go has to be seen as both)
            case KeyPress:
            case KeyRelease: {
                // X repeats a key by letting go of it and pressing it again at once. uix repeats keys itself
                if (e.type == KeyRelease && XPending(server) != 0) {
                    XEvent next;
                    XPeekEvent(server, &next);
                    if (next.type == KeyPress && next.xkey.time == e.xkey.time && next.xkey.keycode == e.xkey.keycode) {
                        XNextEvent(server, &next);
                        break;
                    }
                }
                char text[8];
                KeySym symbol;
                const int count = XLookupString(&e.xkey, text, sizeof(text), &symbol, nullptr);
                const uint8_t modifiers = uint8_t(((e.xkey.state & ShiftMask) != 0 ? uix::modifier_shift : 0) | ((e.xkey.state & ControlMask) != 0 ? uix::modifier_control : 0) | ((e.xkey.state & Mod1Mask) != 0 ? uix::modifier_alt : 0));
                const uix::key_code key = key_of(symbol);
                if (key != uix::key_code::none) key_changed(key, 0, modifiers, e.type == KeyPress);
                else if (count == 1 && uint8_t(text[0]) >= 32 && text[0] != 127) key_changed(uix::key_code::character, uint8_t(text[0]), modifiers, e.type == KeyPress);
                break;
            }
            case ClientMessage:
                if (Atom(e.xclient.data.l[0]) == delete_window) closed = true;
                break;
            default: break;
        }
    }
}
static void rest() {
    XFlush(server);
    const timespec t = {0, 5000000};
    nanosleep(&t, nullptr);
}
#endif

bool ui_display_initialize() {
    if (!open_window()) return false;
    lcd.on_flush_callback(flush);
    lcd.glyph_cache(&glyphs);
    lcd.draw_cache(&scratch);
    lcd.add(pointer);
    lcd.add(keyboard);
    return lcd.buffers(uix::update_mode::direct, sizeof(frame), frame) == uix::uix_result::success;
}
bool ui_display_update() {
    read_window();
    if (closed) return false;
    (void)lcd.update();
    if (lcd.state() != uix::update_state::busy) rest();
    return true;
}
`;
const main = `// This file is yours. The designer makes it to begin with, and you keep your own when you generate again.
#include <stdio.h>

#include "ui.hpp"
#include "ui_display.hpp"

int main() {
    if (!ui_display_initialize()) {
        fprintf(stderr, "The window couldn't be opened\\n");
        return 1;
    }
    const uix::uix_result result = ui::initialize(lcd);
    if (result != uix::uix_result::success) {
        fprintf(stderr, "A font or picture couldn't be read: %d\\n", int(result));
        return 1;
    }
    while (ui_display_update()) {
        // whatever else has to be done goes here, as long as it doesn't take long
    }
    return 0;
}
`;
const cmake = (name) => `# This file is yours. The designer makes it to begin with, and you keep your own when you generate again.
cmake_minimum_required(VERSION 3.24)
project(${name} LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# To use a copy of uix that you have, add -DUIX_DIR=<its folder>
set(UIX_DIR "" CACHE PATH "A copy of uix. Without one, it's got from GitHub")
if(UIX_DIR)
    add_subdirectory("\${UIX_DIR}" "\${CMAKE_CURRENT_BINARY_DIR}/uix")
else()
    include(FetchContent)
    FetchContent_Declare(htcw_uix
        GIT_REPOSITORY https://github.com/codewitch-honey-crisis/uix.git
        GIT_TAG ${UIX}
        GIT_SHALLOW ON
        FIND_PACKAGE_ARGS ${UIX}
    )
    FetchContent_MakeAvailable(htcw_uix)
endif()

file(GLOB SOURCES CONFIGURE_DEPENDS "src/*.cpp" "src/*.hpp" "src/assets/*.cpp" "src/assets/*.hpp")
add_executable(${name} \${SOURCES})
target_link_libraries(${name} PRIVATE htcw_uix)
if(WIN32)
    target_link_libraries(${name} PRIVATE user32 gdi32)
    target_compile_definitions(${name} PRIVATE UNICODE _UNICODE)
else()
    find_package(X11 REQUIRED)
    target_link_libraries(${name} PRIVATE X11::X11)
endif()
`;
export const desktop = {
    id: "desktop", label: "Windows and Linux", folder: "src",
    generate: (project, name) => [
        { path: "src/ui_display.hpp", text: header },
        { path: "src/ui_display.cpp", text: source(project.target.options.scale ?? 1, `"${name}"`) },
        { path: "src/main.cpp", text: main, yours: true },
        { path: "CMakeLists.txt", text: cmake(name), yours: true },
    ],
    readme: (name) => `It needs CMake 3.24 or later, git, and a C++17 compiler: Visual Studio, GCC or Clang. On Linux it needs X11's headers too (\`libx11-dev\`).

\`\`\`
cmake -S . -B build
cmake --build build --config Release
\`\`\`

The program is \`build/Release/${name}.exe\` with Visual Studio, and \`build/${name}\` elsewhere.
`,
};
