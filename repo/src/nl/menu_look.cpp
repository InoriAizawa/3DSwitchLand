// Copyright 2026 3DNewLand
// Licensed under GPLv2 or any later version
// Refer to the license.txt file included.

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>
#ifdef NL_HAVE_PNG
#include <png.h>
#endif
#include "nl/menu_look.h"

// (menu_files.S)
extern "C" {
extern const unsigned char nl_menu_icon[], nl_menu_icon_end[];
extern const unsigned char nl_menu_regular[], nl_menu_regular_end[];
extern const unsigned char nl_menu_semibold[], nl_menu_semibold_end[];
extern const unsigned char nl_menu_bold[], nl_menu_bold_end[];
}

namespace NL::Look {
namespace {

struct Made {
    Face face;
    float px;
    ImFont* font;
    bool game;   // the game's lettering, not Inter
};
std::vector<Made> made;   // by face, then size

// (never taken apart: a program that ends at once, --prepare, can still have the thread that reads the letters)
std::mutex& letters_lock = *new std::mutex;
std::shared_ptr<const Lettering>& letters_given = *new std::shared_ptr<const Lettering>;
int letters_version = 0, letters_made = 0;

/// A letter of the game's to be put into the letters' texture once that is made
struct Pending {
    int rect;
    int w, h;
    std::vector<std::uint8_t> ink;
};

/// `l` drawn `scale` times its size with its picture's corner at (x, y), on whole pixels (x0, y0 on): each the average of
/// what it covers, or between its neighbors where the letter is made larger
Pending Drawn(const Lettering::Letter& l, float scale, float x, float y, int* x0, int* y0) {
    *x0 = static_cast<int>(std::floor(x));
    *y0 = static_cast<int>(std::floor(y));
    Pending p{-1, static_cast<int>(std::ceil(x + static_cast<float>(l.w) * scale)) - *x0, static_cast<int>(std::ceil(y + static_cast<float>(l.h) * scale)) - *y0, {}};
    p.w = std::max(p.w, 1), p.h = std::max(p.h, 1);
    if (!l.w || !l.h) {
        p.ink.assign(static_cast<std::size_t>(p.w * p.h), 0);
        return p;
    }
    // (one axis at a time: the span of the letter's pixels that each new one covers, and their weights)
    const auto axis = [&](const std::vector<float>& in, int width, int lines, int out_width, float from) {   // (rows and columns change places)
        std::vector<float> out(static_cast<std::size_t>(out_width * lines), 0.f);
        const float half = std::max(.5f / scale, .5f);
        for (int i = 0; i < out_width; ++i) {
            const float c = (static_cast<float>(i) + .5f + from) / scale, a = c - half, b = c + half;
            float all = 0.f;
            for (int j = static_cast<int>(std::floor(a)); j < static_cast<int>(std::ceil(b)); ++j) {
                const float w = std::min(b, static_cast<float>(j + 1)) - std::max(a, static_cast<float>(j));
                if (w <= 0.f) continue;
                all += w;
                if (j < 0 || j >= width) continue;
                for (int k = 0; k < lines; ++k) out[static_cast<std::size_t>(i * lines + k)] += w * in[static_cast<std::size_t>(k * width + j)];
            }
            for (int k = 0; k < lines && all > 0.f; ++k) out[static_cast<std::size_t>(i * lines + k)] /= all;
        }
        return out;
    };
    std::vector<float> v(l.ink.begin(), l.ink.end());
    v = axis(v, l.w, l.h, p.w, static_cast<float>(*x0) - x);
    v = axis(v, l.h, p.w, p.h, static_cast<float>(*y0) - y);
    p.ink.resize(v.size());
    for (std::size_t i = 0; i < v.size(); ++i) p.ink[i] = static_cast<std::uint8_t>(std::clamp(v[i] + .5f, 0.f, 255.f));
    return p;
}

// Inter's measures, parts of its size (from the top of its tallest letters to the bottom of its lowest)
constexpr float InterCap = 1490.f / 2478.f, InterFeet = 1984.f / 2478.f;

/// A picture in the letters' texture
struct Picture {
    int rect = -1;
    int size = 0;
    ImVec2 uv0{}, uv1{};
};
Picture icons[2], glow;   // the icon large and small
ImFontAtlas* made_in = nullptr;

constexpr float IconEdge = .02f;   // (what the icon's picture leaves free around it)

/// The icon's picture, 512 x 512 RGBA (empty without libpng)
const std::vector<std::uint8_t>& IconPixels(int* side) {
    static std::vector<std::uint8_t> pixels;
    static int size = 0;
#ifdef NL_HAVE_PNG
    static bool read = false;
    if (!read) {
        read = true;
        png_image image{};
        image.version = PNG_IMAGE_VERSION;
        if (png_image_begin_read_from_memory(&image, nl_menu_icon, static_cast<std::size_t>(nl_menu_icon_end - nl_menu_icon))) {
            image.format = PNG_FORMAT_RGBA;
            pixels.resize(PNG_IMAGE_SIZE(image));
            if (image.width == image.height && png_image_finish_read(&image, nullptr, pixels.data(), 0, nullptr)) {
                size = static_cast<int>(image.width);
            } else {
                pixels.clear();
            }
        }
        png_image_free(&image);
    }
#endif
    *side = size;
    return pixels;
}

/// `to` x `to` pixels made of a square picture's, each the average of what it covers
void Shrunk(const std::vector<std::uint8_t>& from, int side, int to, std::uint32_t* out, int pitch) {
    const float step = static_cast<float>(side) / static_cast<float>(to);
    for (int y = 0; y < to; ++y) {
        for (int x = 0; x < to; ++x) {
            const float x0 = static_cast<float>(x) * step, x1 = x0 + std::max(step, 1.f);
            const float y0 = static_cast<float>(y) * step, y1 = y0 + std::max(step, 1.f);
            float sum[4]{}, all = 0.f;
            for (int j = static_cast<int>(y0); j < std::min(side, static_cast<int>(std::ceil(y1))); ++j) {
                const float h = std::min(y1, static_cast<float>(j + 1)) - std::max(y0, static_cast<float>(j));
                for (int i = static_cast<int>(x0); i < std::min(side, static_cast<int>(std::ceil(x1))); ++i) {
                    const float w = h * (std::min(x1, static_cast<float>(i + 1)) - std::max(x0, static_cast<float>(i)));
                    const std::uint8_t* p = &from[static_cast<std::size_t>(j * side + i) * 4];
                    for (int c = 0; c < 3; ++c) sum[c] += w * static_cast<float>(p[c]) * static_cast<float>(p[3]);
                    sum[3] += w * static_cast<float>(p[3]);
                    all += w;
                }
            }
            const float a = sum[3];
            const auto byte = [](float v) { return static_cast<std::uint32_t>(std::clamp(v + .5f, 0.f, 255.f)); };
            out[y * pitch + x] = a > 0.f ? IM_COL32(byte(sum[0] / a), byte(sum[1] / a), byte(sum[2] / a), byte(a / all)) : 0;
        }
    }
}

} // namespace

void UseLettering(std::shared_ptr<const Lettering> letters) {
    std::scoped_lock lock{letters_lock};
    if (!letters && !letters_given) return;
    letters_given = std::move(letters);
    ++letters_version;
}
bool HasLettering() {
    std::scoped_lock lock{letters_lock};
    return letters_given != nullptr;
}
bool LetteringChanged() {
    std::scoped_lock lock{letters_lock};
    return letters_version != letters_made;
}

void LoadFonts(ImFontAtlas* atlas, float scale, float start) {
    std::shared_ptr<const Lettering> game;
    {
        std::scoped_lock lock{letters_lock};
        game = letters_given;
        letters_made = letters_version;
    }
    std::vector<Pending> pending;
    std::vector<std::pair<ImFont*, float>> lines;   // (the game's fonts and how high a line of theirs is, set once they are made)
    atlas->Clear();
    made.clear();
    made_in = atlas;
    struct Size { Face face; float px; bool start; };
    static constexpr Size sizes[] = {
        {SemiBold, 20.f, false},   // the first: ImGui's own (text fields)
        {Bold, 28.f, false},  {Bold, 25.f, false},     {Bold, 23.f, false},     {Bold, 20.f, false},
        {SemiBold, 17.f, false}, {SemiBold, 14.f, false},
        {Bold, 32.f, true},   {Bold, 27.f, true},      {Bold, 19.f, true},
        {SemiBold, 18.f, true}, {SemiBold, 16.f, true}, {SemiBold, 14.f, true},
        {Regular, 15.f, true},
    };
    // (letters, accents, the punctuation the menu's words use)
    static constexpr ImWchar ranges[] = {0x20, 0xFF, 0x2013, 0x2014, 0x2018, 0x201E, 0x2022, 0x2022, 0x2026, 0x2026, 0};
    const std::pair<const unsigned char*, const unsigned char*> files[] = {
        {nl_menu_regular, nl_menu_regular_end}, {nl_menu_semibold, nl_menu_semibold_end}, {nl_menu_bold, nl_menu_bold_end}};
    for (const Size& z : sizes) {
        if (z.start && start <= 0.f) continue;
        const float px = std::clamp(std::round(z.px * (z.start ? start : scale)), 8.f, 128.f);
        const bool lettered = game && !z.start;
        if (std::any_of(made.begin(), made.end(), [&](const Made& m) { return m.face == z.face && m.game == lettered && std::fabs(m.px - px) < 1.5f; })) continue;
        ImFontConfig config;
        config.FontDataOwnedByAtlas = false;
        config.PixelSnapH = false;
        const auto& [file, end] = files[z.face];
        // (the game's: Inter for every character first, its capitals as high and on the same line; the game's go over them)
        const float cap = px * (z.face == Bold ? .64f : InterCap), feet = std::round(px * .5f + cap * .5f), own = lettered ? cap / InterCap : px;
        if (lettered) config.GlyphOffset.y = feet - std::ceil(own * InterFeet);
        ImFont* const font = atlas->AddFontFromMemoryTTF(const_cast<unsigned char*>(file), static_cast<int>(end - file), own, &config, ranges);
        if (!font) continue;
        made.push_back({z.face, px, font, lettered});
        if (!lettered) continue;
        lines.emplace_back(font, px);
        const auto put = [&](const Lettering::Letters& from, auto&& wanted) {
            if (from.cap <= 0.f) return;
            const float s = cap / from.cap;
            for (const auto& l : from.all) {
                if (!wanted(l.code)) continue;
                int x = 0, y = 0;
                Pending p = Drawn(l, s, l.left * s, feet - from.feet * s, &x, &y);
                // (whole pixels from letter to letter: each stays as sharp as it was made)
                p.rect = atlas->AddCustomRectFontGlyph(font, static_cast<ImWchar>(l.code), p.w, p.h, std::round(l.advance * s),
                                                       {static_cast<float>(x), static_cast<float>(y)});
                pending.push_back(std::move(p));
            }
        };
        if (z.face == Bold) {
            put(game->figures, [](std::uint32_t) { return true; });
            put(game->title, [](std::uint32_t) { return true; });
        } else {
            put(game->words, [](std::uint32_t) { return true; });
        }
    }
    if (made.empty()) atlas->AddFontDefault();
    std::sort(made.begin(), made.end(), [](const Made& a, const Made& b) { return a.face != b.face ? a.face < b.face : a.px < b.px; });

    int side = 0;
    const auto& icon = IconPixels(&side);
    icons[0] = icons[1] = glow = {};
    if (start > 0.f) {
        const auto place = [&](Picture& p, float size, int most) {
            p.size = std::clamp(static_cast<int>(std::lround(size)), 8, most);
            p.rect = atlas->AddCustomRectRegular(p.size, p.size);
        };
        if (side) {
            place(icons[0], 168.f * start, side);
            place(icons[1], 30.f * start, side);
        }
        place(glow, 256.f, 256);
    }
    unsigned char* pixels = nullptr;
    int width = 0, height = 0;
    atlas->GetTexDataAsRGBA32(&pixels, &width, &height);   // (built here; the renderer takes these same pixels)
    auto* const out = reinterpret_cast<std::uint32_t*>(pixels);
    for (const Pending& p : pending) {
        const ImFontAtlasCustomRect* r = atlas->GetCustomRectByIndex(p.rect);
        if (!r->IsPacked()) continue;
        for (int y = 0; y < p.h; ++y)
            for (int x = 0; x < p.w; ++x) out[(r->Y + y) * width + r->X + x] = IM_COL32(255, 255, 255, p.ink[static_cast<std::size_t>(y * p.w + x)]);
    }
    for (const auto& [font, line] : lines) font->FontSize = line;
    for (Picture* p : {&icons[0], &icons[1], &glow}) {
        if (p->rect < 0) continue;
        const ImFontAtlasCustomRect* r = atlas->GetCustomRectByIndex(p->rect);
        if (!r->IsPacked()) { p->rect = -1; continue; }
        atlas->CalcCustomRectUV(r, &p->uv0, &p->uv1);
        std::uint32_t* const at = out + r->Y * width + r->X;
        if (p != &glow) {
            Shrunk(icon, side, p->size, at, width);
            continue;
        }
        std::uint32_t seed = 1;   // (a little noise: such a soft light shows its steps otherwise)
        for (int y = 0; y < p->size; ++y) {
            for (int x = 0; x < p->size; ++x) {
                const float half = static_cast<float>(p->size) * .5f;
                const float dx = (static_cast<float>(x) + .5f) / half - 1.f, dy = (static_cast<float>(y) + .5f) / half - 1.f;
                const float d = std::sqrt(dx * dx + dy * dy);
                seed = seed * 1664525u + 1013904223u;
                const float grain = static_cast<float>(seed >> 16 & 1023) / 1023.f - .5f;
                const float a = d < 1.f ? std::pow(1.f - d, 2.4f) * .13f * 255.f + grain : 0.f;
                at[y * width + x] = IM_COL32(0x6F, 0xC3, 0xFF, static_cast<int>(std::clamp(a + .5f, 0.f, 255.f)));   // (its sky)
            }
        }
    }
}

ImFont* Font(Face face, float px) {
    ImFont* largest = nullptr;
    const bool game = !plain && std::any_of(made.begin(), made.end(), [&](const Made& m) { return m.face == face && m.game; });
    for (const Made& m : made) {
        if (m.face != face || m.game != game) continue;
        largest = m.font;
        if (px <= m.px * 1.04f) return m.font;
    }
    return largest ? largest : ImGui::GetFont();
}

void DrawIcon(ImDrawList* draw, ImVec2 at, float size) {
    const Picture& p = std::fabs(static_cast<float>(icons[0].size) - size) < std::fabs(static_cast<float>(icons[1].size) - size) ? icons[0] : icons[1];
    if (p.rect < 0) return;
    at = {std::floor(at.x), std::floor(at.y)};
    draw->AddImage(made_in->TexID, at, {at.x + size, at.y + size}, p.uv0, p.uv1, Color(White));
}

void DrawGlow(ImDrawList* draw, ImVec2 c, float radius) {
    if (glow.rect < 0) return;
    draw->AddImage(made_in->TexID, {c.x - radius, c.y - radius}, {c.x + radius, c.y + radius}, glow.uv0, glow.uv1, Color(White));
}

std::string Fit(Face face, float px, const std::string& text, float width, bool middle) {
    if (Measure(face, px, text.c_str()).x <= width) return text;
    const auto whole = [&](std::size_t n) {   // (not within a letter of several bytes)
        while (n > 0 && n < text.size() && (static_cast<unsigned char>(text[n]) & 0xC0) == 0x80) --n;
        return n;
    };
    for (std::size_t keep = text.size(); keep-- > 1;) {
        const std::size_t head = whole(middle ? keep / 3 : keep);
        std::size_t tail = middle ? text.size() - (keep - keep / 3) : text.size();
        while (tail < text.size() && (static_cast<unsigned char>(text[tail]) & 0xC0) == 0x80) ++tail;
        const std::string cut = text.substr(0, head) + "..." + text.substr(tail);
        if (Measure(face, px, cut.c_str()).x <= width) return cut;
    }
    return "...";
}

std::string Shrink(Face face, float* px, float least, const std::string& text, float width) {
    const float w = Measure(face, *px, text.c_str()).x;
    if (w > width) *px = std::max(std::min(least, *px), std::floor(*px * width / w));
    return Fit(face, *px, text, width);
}

float ButtonCap(ImDrawList* draw, ImVec2 at, float h, const std::string& name, bool shown) {
    const float px = h * .72f;
    static constexpr const char* arrows[] = {"up", "right", "down", "left"};
    const auto arrow = std::find(std::begin(arrows), std::end(arrows), name) - std::begin(arrows);
    const int shape = name == "Cross" ? 1 : name == "Circle" ? 2 : name == "Square" ? 3 : name == "Triangle" ? 4 : 0;
    const bool square = arrow < 4 || shape;
    const float w = square ? h : std::max(h, Measure(Bold, px, name.c_str()).x + h * .5f);
    if (!shown) return w;
    draw->AddRectFilled(at, {at.x + w, at.y + h}, Color(Cap), h * .22f);
    const ImVec2 c{at.x + w * .5f, at.y + h * .5f};
    const ImU32 ink = Color(Ink);
    const float line = std::max(1.5f, h * .09f);
    if (arrow < 4) {
        static constexpr float dx[] = {0, 1, 0, -1}, dy[] = {-1, 0, 1, 0};
        const float s = h * .26f, fx = dx[arrow], fy = dy[arrow];   // (the tip that way, the base across)
        ImVec2 p[3] = {{c.x + fx * s, c.y + fy * s},
                       {c.x - fx * s * .7f - fy * s, c.y - fy * s * .7f + fx * s},
                       {c.x - fx * s * .7f + fy * s, c.y - fy * s * .7f - fx * s}};
        draw->AddTriangleFilled(p[0], p[1], p[2], ink);
    } else if (shape == 1) {
        const float s = h * .24f;
        draw->AddLine({c.x - s, c.y - s}, {c.x + s, c.y + s}, ink, line);
        draw->AddLine({c.x + s, c.y - s}, {c.x - s, c.y + s}, ink, line);
    } else if (shape == 2) {
        draw->AddCircle(c, h * .28f, ink, 24, line);
    } else if (shape == 3) {
        const float s = h * .24f;
        draw->AddRect({c.x - s, c.y - s}, {c.x + s, c.y + s}, ink, 0.f, 0, line);
    } else if (shape == 4) {
        const float s = h * .3f;
        draw->AddTriangle({c.x, c.y - s}, {c.x + s, c.y + s * .75f}, {c.x - s, c.y + s * .75f}, ink, line);
    } else {
        const ImVec2 z = Measure(Bold, px, name.c_str());
        Text(draw, Bold, px, {c.x - z.x * .5f, c.y - z.y * .5f}, ink, name.c_str());
    }
    return w;
}

void Apply(ImGuiStyle& style, float scale) {
    auto* c = style.Colors;
    c[ImGuiCol_Text] = White;
    c[ImGuiCol_TextDisabled] = Dim;
    c[ImGuiCol_WindowBg] = c[ImGuiCol_ChildBg] = {0.f, 0.f, 0.f, 0.f};
    c[ImGuiCol_PopupBg] = Card;
    c[ImGuiCol_Border] = Line;
    c[ImGuiCol_FrameBg] = c[ImGuiCol_FrameBgHovered] = c[ImGuiCol_FrameBgActive] = RowValue;
    c[ImGuiCol_Button] = Row;
    c[ImGuiCol_ButtonHovered] = RowHot;
    c[ImGuiCol_ButtonActive] = Red;
    c[ImGuiCol_Header] = c[ImGuiCol_HeaderHovered] = RowHot;
    c[ImGuiCol_HeaderActive] = Red;
    c[ImGuiCol_ScrollbarBg] = {0.f, 0.f, 0.f, 0.f};
    c[ImGuiCol_ScrollbarGrab] = Yellow;
    c[ImGuiCol_ScrollbarGrabHovered] = c[ImGuiCol_ScrollbarGrabActive] = YellowLow;
    c[ImGuiCol_NavCursor] = Yellow;
    c[ImGuiCol_TextSelectedBg] = Rgb(0xE5241C, .55f);
    style.WindowRounding = style.ChildRounding = 0.f;
    style.PopupRounding = 10.f * scale;
    style.FrameRounding = style.GrabRounding = 6.f * scale;
    style.WindowBorderSize = style.FrameBorderSize = 0.f;
    style.PopupBorderSize = 1.5f;
    style.WindowPadding = {0.f, 0.f};
    style.FramePadding = {10.f * scale, 5.f * scale};
    style.ItemSpacing = {10.f * scale, 7.f * scale};
    style.ItemInnerSpacing = {8.f * scale, 6.f * scale};
    style.ScrollbarSize = 6.f * scale;
    style.ScrollbarRounding = 3.f * scale;
    style.DisabledAlpha = .45f;
}

std::string Wrapped(Face face, float px, const char* text, float width) {
    ImFont* const font = Font(face, px);
    const float scale = px / font->FontSize;
    std::string out;
    float x = 0.f, after = 0.f;   // the line's width, and up to its last space
    std::size_t space = std::string::npos;
    for (const char* p = text; *p;) {
        unsigned int c = 0;
        const int bytes = std::max(1, ImTextCharFromUtf8(&c, p, nullptr));
        const float w = font->GetCharAdvance(static_cast<ImWchar>(c)) * scale;
        if (c == '\n' || (c == ' ' && x > 0.f && x + w > width)) {
            out += '\n';
            x = 0.f, space = std::string::npos;
            p += bytes;
            continue;
        }
        if (x > 0.f && x + w > width) {
            if (space != std::string::npos) out[space] = '\n', x -= after;
            else out += '\n', x = 0.f;   // (one word wider than all of the line: a path)
            space = std::string::npos;
        }
        out.append(p, static_cast<std::size_t>(bytes));
        x += w;
        if (c == ' ') space = out.size() - 1, after = x;
        p += bytes;
    }
    return out;
}

} // namespace NL::Look

namespace NL::Clean {
using Look::Color;
using Look::Mix;

void DrawIcon(ImDrawList* draw, Icon icon, ImVec2 c, float z, ImU32 col) {
    const float t = std::max(1.2f, z * .11f);
    const auto line = [&](float x0, float y0, float x1, float y1, float w = 1.f) {
        draw->AddLine({c.x + x0 * z, c.y + y0 * z}, {c.x + x1 * z, c.y + y1 * z}, col, t * w);
    };
    const auto path = [&](std::initializer_list<ImVec2> points, bool closed) {
        draw->PathClear();
        for (const ImVec2& p : points) draw->PathLineTo({c.x + p.x * z, c.y + p.y * z});
        draw->PathStroke(col, closed ? ImDrawFlags_Closed : 0, t);
    };
    switch (icon) {
    case Icon::Play:
        draw->AddTriangleFilled({c.x - z * .31f, c.y - z * .42f}, {c.x + z * .42f, c.y}, {c.x - z * .31f, c.y + z * .42f}, col);
        break;
    case Icon::Gear: {
        constexpr int teeth = 8;
        draw->PathClear();
        for (int i = 0; i < teeth * 4; ++i) {   // (a tooth: two points out, two in)
            const float a = (static_cast<float>(i) / (teeth * 4)) * 6.2831853f - 3.14159265f / teeth * .5f;
            const float r = z * (i % 4 == 1 || i % 4 == 2 ? .46f : .34f);
            draw->PathLineTo({c.x + std::cos(a) * r, c.y + std::sin(a) * r});
        }
        draw->PathStroke(col, ImDrawFlags_Closed, t);
        draw->AddCircle(c, z * .15f, col, 20, t);
        break;
    }
    case Icon::Close:
        line(-.3f, -.3f, .3f, .3f, 1.1f);
        line(.3f, -.3f, -.3f, .3f, 1.1f);
        break;
    case Icon::Folder:
        path({{-.43f, .37f}, {-.43f, -.36f}, {-.12f, -.36f}, {-.03f, -.25f}, {.43f, -.25f}, {.43f, .37f}}, true);
        break;
    case Icon::Box:   // a game card
        path({{-.33f, .42f}, {-.33f, -.42f}, {.18f, -.42f}, {.33f, -.27f}, {.33f, .42f}}, true);
        draw->AddRect({c.x - z * .17f, c.y - z * .16f}, {c.x + z * .17f, c.y + z * .2f}, col, z * .05f, 0, t * .85f);
        break;
    case Icon::Download:
        line(0.f, -.38f, 0.f, .17f);
        line(-.21f, -.02f, 0.f, .19f);
        line(.21f, -.02f, 0.f, .19f);
        line(-.38f, .38f, .38f, .38f);
        break;
    case Icon::Check:
        path({{-.34f, 0.f}, {-.1f, .24f}, {.34f, -.21f}}, false);
        break;
    case Icon::Heart: {
        const float r = z * .2f;
        draw->PathClear();
        draw->PathArcTo({c.x - r * .98f, c.y - r * .55f}, r, 2.6f, 6.2831853f, 16);
        draw->PathArcTo({c.x + r * .98f, c.y - r * .55f}, r, 3.14159265f, 6.8f, 16);
        draw->PathLineTo({c.x, c.y + r * 1.8f});
        draw->PathFillConcave(col);
        break;
    }
    case Icon::Back:
        line(.32f, 0.f, -.32f, 0.f);
        line(-.32f, 0.f, -.06f, -.26f);
        line(-.32f, 0.f, -.06f, .26f);
        break;
    case Icon::Star: {
        draw->PathClear();
        for (int i = 0; i < 10; ++i) {
            const float turn = -1.5707963f + static_cast<float>(i) * .6283185f, r = z * (i % 2 ? .24f : .45f);
            draw->PathLineTo({c.x + std::cos(turn) * r, c.y + z * .03f + std::sin(turn) * r});
        }
        draw->PathStroke(col, ImDrawFlags_Closed, t);
        break;
    }
    case Icon::Leaf: {   // a Super Leaf: the mods
        const auto at = [&](float x, float y) { return ImVec2{c.x + x * z, c.y + y * z}; };
        draw->PathClear();
        draw->PathLineTo(at(-.22f, .24f));
        draw->PathBezierCubicCurveTo(at(-.36f, -.16f), at(.02f, -.42f), at(.42f, -.4f), 14);
        draw->PathBezierCubicCurveTo(at(.42f, .02f), at(.18f, .38f), at(-.22f, .24f), 14);
        draw->PathStroke(col, ImDrawFlags_Closed, t);
        line(-.42f, .44f, .16f, -.14f, .9f);
        break;
    }
    case Icon::Discord: {
        // (its right half, from the middle of the top round to the middle of the mouth)
        static constexpr float half[][2] = {{0.f, -.29f}, {.13f, -.30f}, {.16f, -.36f}, {.33f, -.30f}, {.41f, -.15f}, {.46f, .06f},
                                            {.47f, .23f}, {.38f, .30f}, {.27f, .35f}, {.21f, .25f}, {.11f, .275f}, {0.f, .285f}};
        constexpr int n = static_cast<int>(std::size(half));
        draw->PathClear();
        for (int i = 0; i < n; ++i) draw->PathLineTo({c.x + half[i][0] * z, c.y + half[i][1] * z});
        for (int i = n - 2; i > 0; --i) draw->PathLineTo({c.x - half[i][0] * z, c.y + half[i][1] * z});
        draw->PathStroke(col, ImDrawFlags_Closed, t);
        for (const float side : {-.165f, .165f}) draw->AddEllipseFilled({c.x + side * z, c.y + z * .02f}, {z * .08f, z * .095f}, col, 0.f, 16);
        break;
    }
    case Icon::Wrench:   // the game's code: brackets
        path({{-.2f, -.3f}, {-.44f, 0.f}, {-.2f, .3f}}, false);
        path({{.2f, -.3f}, {.44f, 0.f}, {.2f, .3f}}, false);
        line(.08f, -.36f, -.08f, .36f, .9f);
        break;
    case Icon::Phone:
        draw->AddRect({c.x - z * .24f, c.y - z * .44f}, {c.x + z * .24f, c.y + z * .44f}, col, z * .08f, 0, t);
        line(-.07f, .3f, .07f, .3f);
        break;
    case Icon::Save:
        path({{-.38f, .38f}, {-.38f, -.38f}, {.24f, -.38f}, {.38f, -.24f}, {.38f, .38f}}, true);
        draw->AddRect({c.x - z * .2f, c.y + z * .04f}, {c.x + z * .2f, c.y + z * .38f}, col, 0.f, 0, t * .85f);
        line(-.14f, -.2f, .12f, -.2f);
        break;
    case Icon::Chip:
        draw->AddRect({c.x - z * .27f, c.y - z * .27f}, {c.x + z * .27f, c.y + z * .27f}, col, z * .05f, 0, t);
        for (const float o : {-.14f, .14f}) {
            line(o, -.44f, o, -.27f, .85f);
            line(o, .27f, o, .44f, .85f);
            line(-.44f, o, -.27f, o, .85f);
            line(.27f, o, .44f, o, .85f);
        }
        break;
    case Icon::Cloud:
        draw->PathClear();
        draw->PathArcTo({c.x - z * .24f, c.y + z * .1f}, z * .19f, 1.5707963f, 4.5f, 12);
        draw->PathArcTo({c.x + z * .02f, c.y - z * .08f}, z * .25f, 3.7f, 5.9f, 12);
        draw->PathArcTo({c.x + z * .28f, c.y + z * .12f}, z * .17f, -1.3f, 1.5707963f, 12);
        draw->PathStroke(col, ImDrawFlags_Closed, t);
        break;
    default:
        break;
    }
}

namespace {
/// The controller's (or the keyboard's) cursor is on the item just made
bool OnItem() {
    return ImGui::IsItemFocused() && ImGui::GetCurrentContext()->NavCursorVisible;
}
/// An invisible button whose cursor is drawn here
bool Pressed(const char* id, ImVec2 at, ImVec2 size, bool enabled, bool* hot, bool* held, bool* cursor) {
    ImGui::SetCursorScreenPos(at);
    ImGui::BeginDisabled(!enabled);
    ImGui::PushStyleColor(ImGuiCol_NavCursor, ImVec4{});
    const bool hit = ImGui::InvisibleButton(id, size, ImGuiButtonFlags_EnableNav);
    ImGui::PopStyleColor();
    *cursor = enabled && OnItem();
    *hot = enabled && (ImGui::IsItemHovered() || *cursor);
    *held = enabled && ImGui::IsItemActive();
    ImGui::EndDisabled();
    return hit && enabled;
}
} // namespace

bool Button(const char* id, const char* label, ImVec2 a, ImVec2 size, Kind kind, Icon icon, bool enabled, float px) {
    bool hot, held, cursor;
    const bool hit = Pressed(id, a, size, enabled, &hot, &held, &cursor);
    ImDrawList* draw = ImGui::GetWindowDrawList();
    const ImVec2 b{a.x + size.x, a.y + size.y};
    const float round = std::min(10.f * s, size.y * .5f), alpha = enabled ? 1.f : .4f;
    ImVec4 text = Text;
    if (kind == Kind::Primary) {
        draw->AddRectFilled(a, b, Color(held ? AccentHeld : hot ? AccentHot : Accent, alpha), round);
        text = Rgb(0xFFFFFF);
    } else if (kind == Kind::Secondary) {
        draw->AddRectFilled(a, b, Color(hot && !held ? SurfaceHot : Surface, alpha), round);
        draw->AddRect(a, b, Color(hot ? Mix(Border, TextFaint, .6f) : Border, alpha), round, 0, std::max(1.f, s));
    } else {
        if (hot) draw->AddRectFilled(a, b, Color(SurfaceHot, alpha), round);
        else text = TextDim;
    }
    if (cursor) {
        const float g = 3.f * s;
        draw->AddRect({a.x - g, a.y - g}, {b.x + g, b.y + g}, Color(Gold), round + g, 0, std::max(1.5f, 2.f * s));
    }
    if (px <= 0.f) px = 16.f * s;
    const float room = size.x - 12.f * s;
    const float iw = icon == Icon::None ? 0.f : px * 1.05f, gap = icon == Icon::None || !*label ? 0.f : px * .5f;
    const std::string words = Look::Shrink(Look::SemiBold, &px, 11.f * s, label, room - iw - gap);
    const ImVec2 z = Look::Measure(Look::SemiBold, px, words.c_str());
    const float x = (a.x + b.x - z.x - iw - gap) * .5f, y = (a.y + b.y) * .5f;
    DrawIcon(draw, icon, {x + iw * .5f, y}, iw, Color(text, alpha));
    Look::Text(draw, Look::SemiBold, px, {x + iw + gap, y - z.y * .5f}, Color(text, alpha), words.c_str());
    return hit;
}

bool RoundButton(const char* id, Icon icon, ImVec2 at, float size, const char* name) {
    bool hot, held, cursor;
    const bool hit = Pressed(id, at, {size, size}, true, &hot, &held, &cursor);
    ImDrawList* draw = ImGui::GetWindowDrawList();
    const ImVec2 c{at.x + size * .5f, at.y + size * .5f};
    draw->AddCircleFilled(c, size * .5f, Color(hot ? SurfaceHot : Surface), 48);
    if (cursor) draw->AddCircle(c, size * .5f + 3.f * s, Color(Gold), 48, std::max(1.5f, 2.f * s));
    DrawIcon(draw, icon, c, size * .46f, Color(hot ? Text : TextDim));
    if (hot) {
        const float px = 14.f * s;
        const ImVec2 z = Look::Measure(Look::SemiBold, px, name);
        const float w = z.x + 16.f * s, right = ImGui::GetIO().DisplaySize.x - 8.f * s;
        const ImVec2 a{std::min(c.x - w * .5f, right - w), at.y + size + 8.f * s}, b{a.x + w, a.y + z.y + 8.f * s};
        ImDrawList* front = ImGui::GetForegroundDrawList();
        front->AddRectFilled(a, b, Color(SurfaceHot), 6.f * s);
        front->AddRect(a, b, Color(Border), 6.f * s, 0, std::max(1.f, s));
        Look::Text(front, Look::SemiBold, px, {a.x + 8.f * s, a.y + 4.f * s}, Color(Text), name);
    }
    return hit;
}

void Card(ImDrawList* draw, ImVec2 a, ImVec2 b) {
    draw->AddRectFilled(a, b, Color(Surface), 10.f * s);
    draw->AddRect(a, b, Color(Border), 10.f * s, 0, std::max(1.f, s));
}

void Bar(ImDrawList* draw, ImVec2 at, float width, float part) {
    const float h = 5.f * s;
    draw->AddRectFilled(at, {at.x + width, at.y + h}, Color(SurfaceHot), h * .5f);
    float x = 0.f, w = 0.f;
    if (part >= 0.f) {
        w = part > 0.f ? std::max(h, width * std::min(part, 1.f)) : 0.f;
    } else {
        w = width * .25f;
        const float t = std::fmod(static_cast<float>(ImGui::GetTime()) * .7f, 2.f);
        x = (width - w) * (t < 1.f ? t : 2.f - t);
    }
    if (w > 0.f) draw->AddRectFilled({at.x + x, at.y}, {at.x + x + w, at.y + h}, Color(Gold), h * .5f);
}

float Centered(ImDrawList* draw, Look::Face face, float px, float x, float y, ImU32 color, const char* text, float wrap) {
    const float start = y;
    std::istringstream lines(Look::Wrapped(face, px, text, wrap));
    for (std::string line; std::getline(lines, line);) {
        Look::Text(draw, face, px, {x - Look::Measure(face, px, line.c_str()).x * .5f, y}, color, line.c_str());
        y += px * 1.3f;
    }
    return y - start;
}

void Apply(ImGuiStyle& style, float scale) {
    auto* c = style.Colors;
    c[ImGuiCol_Text] = Text;
    c[ImGuiCol_TextDisabled] = TextFaint;
    c[ImGuiCol_WindowBg] = c[ImGuiCol_ChildBg] = {0.f, 0.f, 0.f, 0.f};
    c[ImGuiCol_PopupBg] = Surface;
    c[ImGuiCol_Border] = Border;
    c[ImGuiCol_FrameBg] = Rgb(0x14161B);
    c[ImGuiCol_FrameBgHovered] = c[ImGuiCol_FrameBgActive] = Rgb(0x181A1F);
    c[ImGuiCol_Button] = SurfaceHot;
    c[ImGuiCol_ButtonHovered] = c[ImGuiCol_ButtonActive] = Mix(SurfaceHot, TextFaint, .35f);
    c[ImGuiCol_Header] = c[ImGuiCol_HeaderHovered] = c[ImGuiCol_HeaderActive] = SurfaceHot;
    c[ImGuiCol_ScrollbarBg] = {0.f, 0.f, 0.f, 0.f};
    c[ImGuiCol_ScrollbarGrab] = Border;
    c[ImGuiCol_ScrollbarGrabHovered] = c[ImGuiCol_ScrollbarGrabActive] = TextFaint;
    c[ImGuiCol_NavCursor] = Gold;
    c[ImGuiCol_TextSelectedBg] = Rgb(0xE24141, .35f);
    style.WindowRounding = style.ChildRounding = 0.f;
    style.PopupRounding = 10.f * scale;
    style.FrameRounding = 7.f * scale;
    style.WindowBorderSize = 0.f;
    style.FrameBorderSize = style.PopupBorderSize = std::max(1.f, scale);
    style.WindowPadding = {0.f, 0.f};
    style.FramePadding = {9.f * scale, 5.f * scale};
    style.ItemSpacing = {8.f * scale, 8.f * scale};
    style.ScrollbarSize = 5.f * scale;
    style.ScrollbarRounding = 3.f * scale;
    style.DisabledAlpha = .4f;
}

} // namespace NL::Clean
