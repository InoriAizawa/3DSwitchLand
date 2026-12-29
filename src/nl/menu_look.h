// Copyright 2026 3DNewLand
// Licensed under GPLv2 or any later version
// Refer to the license.txt file included.

// How the menu looks (2026-12-29, the user: "redesign the menu to look like replumbed and 3d new world"): the design the
// Mario ports share. The settings (Look): a bar of tabs with polka dots along the top, rows with the name on the left
// and the value on the right, the chosen one red with its value on a yellow plate, its explanation on a card at the
// right, the buttons along the bottom; in Super Mario 3D Land's colors, its red and yellow over the brown of a Super
// Leaf. The start screen (Clean): a dark window, flat cards, one red button for what comes next. Everything is drawn
// here. The settings' words are in the Mario games' own lettering, as 3D New World's and Reluxe's menus are, when the
// player has added Super Mario 3D World's Switch version (Lettering; none of it is in the program: 3D Land's own font has
// only the letters its HUD uses). Without it, for what its fonts lack and on the start screen: Inter (externals/inter, OFL).

#pragma once

#include <cmath>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include <imgui.h>
#include <imgui_internal.h>

namespace NL::Look {

enum Face { Regular, SemiBold, Bold };

/// A game's letters, read from the player's own copy (native/runtime/nl/world_hud.cpp): how much of each pixel is covered
struct Lettering {
    struct Letter {
        std::uint32_t code = 0;
        int w = 0, h = 0;                 ///< Its picture; nothing for a space
        float left = 0.f, advance = 0.f;
        std::vector<std::uint8_t> ink;
    };
    struct Letters {
        float cap = 0.f, feet = 0.f;      ///< A capital's height, and where it stands from the picture's top
        std::vector<Letter> all;
    };
    Letters title, figures;   ///< The Mario font: its plain letters; the digits and what those lack
    Letters words;            ///< The font of that game's menus: the explanations
};
/// The settings' lettering from now on; null: Inter. From any thread: the letters are made anew before the next frame.
void UseLettering(std::shared_ptr<const Lettering> letters);
bool HasLettering();
/// Other letters were given since LoadFonts last made them
bool LetteringChanged();
/// The start screen is being drawn: Inter's letters
inline bool plain = false;

/// The letters at the sizes the menu uses, and the icon, into `atlas`: `k` the settings' scale, `s` the start screen's
/// (0: not the start screen's letters and icon). Between two frames; the renderer's texture is made from it after.
void LoadFonts(ImFontAtlas* atlas, float k, float s);
/// The letters made nearest above `px`: drawn down a little rather than up.
ImFont* Font(Face face, float px);
/// The program's icon, `size` pixels high (the size LoadFonts made nearest), and the soft light behind the large one.
void DrawIcon(ImDrawList* draw, ImVec2 at, float size);
void DrawGlow(ImDrawList* draw, ImVec2 center, float radius);

inline ImVec4 Rgb(int rgb, float alpha = 1.f) {
    return {static_cast<float>(rgb >> 16 & 255) / 255.f, static_cast<float>(rgb >> 8 & 255) / 255.f,
            static_cast<float>(rgb & 255) / 255.f, alpha};
}
/// A color as the draw lists take it, `alpha` times as strong (and as strong as the page: it fades in)
inline ImU32 Color(const ImVec4& c, float alpha = 1.f) {
    return ImGui::ColorConvertFloat4ToU32({c.x, c.y, c.z, c.w * alpha * ImGui::GetStyle().Alpha});
}
inline ImVec4 Mix(const ImVec4& a, const ImVec4& b, float t) {
    return {a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t};
}

inline const ImVec4 Red = Rgb(0xE5241C);          // the chosen row, the card's top
inline const ImVec4 RedBar = Rgb(0xD4140E);       // the bar of tabs
inline const ImVec4 RedDot = Rgb(0xF0483A);       // ... its polka dots
inline const ImVec4 RedDark = Rgb(0xA8120E);      // a switch's chosen side
inline const ImVec4 Yellow = Rgb(0xFFD62B);       // the chosen value's plate, headings: the game's buttons
inline const ImVec4 YellowLow = Rgb(0xF7B011);    // ... its lower edge
inline const ImVec4 Backdrop = Rgb(0x140A04, .86f);   // over the game
inline const ImVec4 Row = Rgb(0x442818);
inline const ImVec4 RowHot = Rgb(0x573522);       // ... under the mouse
inline const ImVec4 RowValue = Rgb(0x2D190E);     // its value's side
inline const ImVec4 Line = Rgb(0x8C5E36);         // edges
inline const ImVec4 Card = Rgb(0x23130A, .97f);   // the explanation's
inline const ImVec4 Ink = Rgb(0x3B1D08);          // words on yellow
inline const ImVec4 White = Rgb(0xFFFFFF);
inline const ImVec4 Dim = Rgb(0xDCC3A0);          // a switch's other side, notes
inline const ImVec4 Cap = Rgb(0xFFF3DC);          // the buttons' caps along the bottom
inline const ImVec4 Good = Rgb(0x7BE07F), Bad = Rgb(0xFF8A70), Warn = Rgb(0xFFC04A);

/// The settings' scale this frame: 1 on a screen 720 lines high
inline float k = 1.f;

/// `text` with its lines broken at spaces to be no wider than `width` (ImGui's own breaks after any period: "Vulkan 1." "3")
std::string Wrapped(Face face, float px, const char* text, float width);
inline ImVec2 Measure(Face face, float px, const char* text, float wrap = 0.f, const char* end = nullptr) {
    if (wrap > 0.f) return Font(face, px)->CalcTextSizeA(px, FLT_MAX, 0.f, Wrapped(face, px, text, wrap).c_str());
    return Font(face, px)->CalcTextSizeA(px, FLT_MAX, 0.f, text, end);
}
inline void Text(ImDrawList* draw, Face face, float px, ImVec2 at, ImU32 color, const char* text, float wrap = 0.f) {
    const std::string lines = wrap > 0.f ? Wrapped(face, px, text, wrap) : std::string();
    draw->AddText(Font(face, px), px, {std::floor(at.x), std::floor(at.y)}, color, wrap > 0.f ? lines.c_str() : text);
}
/// `text` cut to `width`, "..." at its end; `middle`: a path, cut in its middle
std::string Fit(Face face, float px, const std::string& text, float width, bool middle = false);
/// `text` at `px`, or smaller (down to `least`) so that it fits `width`; what is still too long is cut
std::string Shrink(Face face, float* px, float least, const std::string& text, float width);
/// How far a quick ease goes this frame: about 90% of the way in a tenth of a second
inline float Ease() { return 1.f - std::exp(-ImGui::GetIO().DeltaTime * 24.f); }

/// A button of the device in use on a light cap, by its name ("LB", "Esc"); "up", "down", "left" and "right" are arrows,
/// PlayStation's "Cross", "Circle", "Square" and "Triangle" their shapes. Its width; `shown` false: only that.
float ButtonCap(ImDrawList* draw, ImVec2 at, float height, const std::string& name, bool shown = true);
/// ImGui's own widgets (text fields) in the settings' colors
void Apply(ImGuiStyle& style, float scale);

} // namespace NL::Look

namespace NL::Clean {   // the start screen

using Look::Rgb;
inline const ImVec4 Back = Rgb(0x101216);          // the window
inline const ImVec4 Surface = Rgb(0x1A1D23);       // cards, secondary buttons
inline const ImVec4 SurfaceHot = Rgb(0x23272F);    // ... under the cursor
inline const ImVec4 Border = Rgb(0x2D323B);
inline const ImVec4 Text = Rgb(0xEDEFF2);
inline const ImVec4 TextDim = Rgb(0x9CA4B0);
inline const ImVec4 TextFaint = Rgb(0x6E7582);
inline const ImVec4 Accent = Rgb(0xE24141);        // the one button to press
inline const ImVec4 AccentHot = Rgb(0xEF5757);
inline const ImVec4 AccentHeld = Rgb(0xC43435);
inline const ImVec4 Gold = Rgb(0xF9BC1B);          // the cursor's ring
inline const ImVec4 Good = Rgb(0x4CC366), Bad = Rgb(0xF96158), Warn = Rgb(0xE7A836);

enum class Icon { None, Play, Gear, Close, Folder, Box, Download, Check, Heart, Back, Leaf, Discord, Wrench, Phone, Save, Chip, Cloud, Star };
void DrawIcon(ImDrawList* draw, Icon icon, ImVec2 center, float size, ImU32 color);

/// The start screen's scale this frame
inline float s = 1.f;

enum class Kind { Primary, Secondary, Ghost };
/// A button with a label and perhaps an icon, `size` large at `at`. A disabled one stays, faded.
bool Button(const char* id, const char* label, ImVec2 at, ImVec2 size, Kind kind, Icon icon = Icon::None,
            bool enabled = true, float px = 0.f);
/// A round one with an icon; its name comes under it with the cursor
bool RoundButton(const char* id, Icon icon, ImVec2 at, float size, const char* name);
/// A card's back
void Card(ImDrawList* draw, ImVec2 a, ImVec2 b);
/// How far something is, 0 to 1 (below 0: unknown, a part that moves)
void Bar(ImDrawList* draw, ImVec2 at, float width, float part);
/// Each line of `text` centered on `x`, no wider than `wrap`; how high it is
float Centered(ImDrawList* draw, Look::Face face, float px, float x, float y, ImU32 color, const char* text, float wrap);
/// ImGui's own widgets (text fields, lists) in the start screen's colors
void Apply(ImGuiStyle& style, float scale);

} // namespace NL::Clean
