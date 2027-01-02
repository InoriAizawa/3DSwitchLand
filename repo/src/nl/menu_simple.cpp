// Copyright 2027 3DSwitchLand
// Licensed under GPLv2 or any later version
// Refer to the license.txt file included.

// The Switch's menu (overlay.h SimpleMenu; 2027-01-01, the user: "merge everything into two menus": the language, 3DS
// mode, two video presets and the HUD, what else there is behind rows that open, and the credits). Its pages are made of
// the full menu's parts (menu_settings.cpp DisplayRows, HudRows), so that what upstream changes there is changed here.

#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <imgui.h>
#include "nl/frame_rate.h"
#include "nl/menu_look.h"
#include "nl/menu_rows.h"
#include "nl/overlay.h"
#include "nl/presentation.h"

extern "C" int nl_settings_language(void);   // native/runtime/nl/settings.cpp

namespace NL {
namespace {

/// The presets: every value they stand for. Recommended is what the original Switch plays best with, measured on one
/// (2026-12-29: 1-1 at a steady 30 in the hand); a faster console gets values of its own under the same name.
struct Preset {
    const char* name;
    int resolution;
    bool power_saving;
    bool whole;   ///< V-Sync and anti-aliasing too (Minimum leaves them, as it does in the full menu)
    const char* explained;
};
#ifdef __SWITCH2__   // (chosen by the console's figures, not measured on one yet)
constexpr std::array<Preset, 2> Presets{{
    {"Minimum", 3, true, false,
     "The lightest: 3x internal resolution (720p), 30 FPS, and waits that save power. For a longer battery, or a cooler console."},
    {"Recommended", 5, false, true,
     "What this console plays best with: 5x internal resolution (1200 lines, for the screen's 1080) and a steady 30 FPS."},
}};
#else
constexpr std::array<Preset, 2> Presets{{
    {"Minimum", 2, true, false,
     "The lightest: 2x internal resolution (480p), 30 FPS, and waits that save power. For a longer battery, or a cooler console."},
    {"Recommended", 3, false, true,
     "What this console plays best with: 3x internal resolution (720p, the handheld screen's own) and a steady 30 FPS."},
}};
#endif
constexpr int Recommended = 1;

bool Makes(const Preset& preset, const PlayerSettings& p, const EmulatorSettings& e) {
    return e.resolution == preset.resolution && e.aniso == 1 && !e.fsr && p.frame_rate == 30 && p.wide_culling &&
           e.power_saving == preset.power_saving && (!preset.whole || (e.vsync && !p.fxaa));
}
void Apply(const Preset& preset, PlayerSettings& p, EmulatorSettings& e) {
    e.resolution = preset.resolution;
    e.aniso = 1;
    e.fsr = false;
    p.frame_rate = 30;
    p.wide_culling = true;
    e.power_saving = preset.power_saving;
    if (preset.whole) {
        e.vsync = true;
        p.fxaa = false;
    }
}

/// A row that opens, closed again each time its page comes up. Whether it is open.
struct Drawer {
    bool open = false;
    int drawn = -1;
    bool Draw(const char* label, const char* explained) {
        const int frame = ImGui::GetFrameCount();
        if (drawn != frame - 1) open = false;
        drawn = frame;
        Rows::Fold(label, &open, explained);
        return open;
    }
};

/// What is in the Switch's program or was used to make it (the build's own list of what it links, CMakeLists.txt and
/// devkitPro's packages; externals/; tools/nl/recomp), by what it did for the port
struct Credit {
    const char *name, *license, *explained;
};
constexpr Credit Port[] = {
    {"3DNewLand", "GPL", "By gminustwo and contributors. The native port of Super Mario 3D Land this one is a fork of: its recompiler, its 3DS runtime, its "
                         "renderer and this menu.\n\ngithub.com/gminustwo/3DNewLand"},
    {"msr2ds", "GPL", "By gminustwo. The native port of Metroid: Samus Returns that 3DNewLand is built on.\n\ngithub.com/gminustwo/msr2ds"},
    {"RedPepper", "GPL 3.0", "By 3dsdecomp and contributors. The decompilation of Super Mario 3D Land: the real names of the game's functions and classes "
                             "come from it.\n\ngithub.com/3dsdecomp/redpepper"},
};
#ifdef __SWITCH2__
constexpr Credit Switch[] = {
    {"libounce", "ISC", "By the libounce contributors. What homebrew uses to talk to the Switch 2's system."},
    {"kaiHEN", "ISC", "By the kaiHEN contributors. Runs homebrew on the Switch 2: it starts the game, and takes you back to the Homebrew Menu."},
    {"OunceVK", "MIT", "By the OunceVK and Mesa authors. Vulkan on the Switch 2, made from Mesa's NVK driver.\n\nmesa3d.org"},
    {"devkitPro", "GPL", "By the devkitPro team. devkitA64, the compiler, and the libraries built for it.\n\ndevkitpro.org"},
    {"SDL 2", "zlib", "By Sam Lantinga and contributors. The controllers, the touch screen and the sound.\n\nlibsdl.org"},
};
#else
constexpr Credit Switch[] = {
    {"libnx", "ISC", "By the switchbrew authors. What homebrew uses to talk to the Switch's system.\n\ngithub.com/switchbrew/libnx"},
    {"devkitPro", "GPL", "By the devkitPro team. devkitA64, the compiler for the Switch, and the libraries built for it.\n\ndevkitpro.org"},
    {"Mesa", "MIT", "By the Mesa authors, with the nouveau driver and libdrm_nouveau. OpenGL on the Switch.\n\nmesa3d.org"},
    {"SwitchWaker", "MIT", "By Pulpparty, depende3000 and contributors. Its changes to Mesa keep the finished shaders on the SD card, so that they are not "
                           "made again at each start.\n\ngithub.com/centollOS/SwitchWaker"},
    {"nx-hbloader", "ISC", "By the switchbrew authors. Starts the game, and takes you back to the Homebrew Menu.\n\ngithub.com/switchbrew/nx-hbloader"},
    {"SDL 2", "zlib", "By Sam Lantinga and contributors. The window, the controllers and the sound.\n\nlibsdl.org"},
};
#endif
constexpr Credit Libraries[] = {
    {"Dear ImGui", "MIT", "By Omar Cornut and contributors. What this menu is drawn with.\n\ngithub.com/ocornut/imgui"},
    {"AMD FidelityFX FSR 1", "MIT", "By Advanced Micro Devices. The sharper upscaling.\n\ngithub.com/GPUOpen-Effects/FidelityFX-FSR"},
    {"Citra and Azahar", "GPL 2.0", "By the Citra and Azahar contributors. Game patches, mods' files and texture packs are read as these 3DS emulators read "
                                    "them, and the free Mii data is theirs.\n\nazahar-emu.org"},
    {"citra_system_archives", "GPL 2.0", "By B3n30. The free stand-ins for the 3DS's own system files, among them its font.\n\n"
                                         "github.com/B3n30/citra_system_archives"},
    {"zstd", "BSD", "By Meta and contributors. Unpacks compressed game files.\n\nfacebook.github.io/zstd"},
    {"zlib", "zlib", "By Jean-loup Gailly and Mark Adler. Packs the quick saves.\n\nzlib.net"},
    {"libpng", "libpng", "By the PNG Reference Library authors. Reads and writes the textures' pictures.\n\nlibpng.org"},
    {"dr_libs", "MIT-0", "By David Reid. Reads music mods: FLAC, MP3 and WAV.\n\ngithub.com/mackron/dr_libs"},
    {"stb", "MIT", "By Sean Barrett and contributors. Reads music mods in Ogg Vorbis, and makes this menu's letters.\n\ngithub.com/nothings/stb"},
    {"CityHash", "MIT", "By Google: Geoff Pike and Jyrki Alakuijala. Tells the game's textures apart.\n\ngithub.com/google/cityhash"},
#ifndef __SWITCH2__   // (there Vulkan is part of the program)
    {"volk", "MIT", "By Arseny Kapoulkine. Loads Vulkan, which the other versions of the port draw with.\n\ngithub.com/zeux/volk"},
#endif
    {"Vulkan headers", "Apache 2.0", "By the Khronos Group.\n\ngithub.com/KhronosGroup/Vulkan-Headers"},
};
constexpr Credit Fonts[] = {
    {"Inter", "OFL 1.1", "By Rasmus Andersson and the Inter project authors. This menu's letters.\n\ngithub.com/rsms/inter"},
    {"Montserrat", "OFL 1.1", "By the Montserrat project authors. The letters of the free 3DS system font.\n\ngithub.com/JulietaUla/Montserrat"},
    {"GNU Unifont", "GPL 2.0", "By Roman Czyborra, Paul Hardy and contributors. The other characters of the free 3DS system font.\n\nunifoundry.com/unifont"},
};
constexpr Credit Tools[] = {
    {"Capstone", "BSD", "By Nguyen Anh Quynh and contributors. Reads the game's ARM code for the recompiler.\n\ncapstone-engine.org"},
    {"Zig", "MIT", "By Andrew Kelley and contributors, with LLVM's Clang. Compiles the recompiled code.\n\nziglang.org"},
#ifdef __SWITCH2__
    {"shaderc and SPIRV-Tools", "Apache 2.0", "By Google, the Khronos Group and contributors. Prepare the shaders.\n\ngithub.com/google/shaderc"},
#else
    {"Ryujinx", "MIT", "By the Ryujinx team and contributors. The Switch emulator this port is tested in before it goes on a console."},
#endif
};

} // namespace

void Overlay::SimpleGame(Edit& m) {
    PlayerSettings& p = m.player;
    const LauncherSnapshot& l = m.launcher;
    {
        // The game reads the language as it starts: the one it started with is what was set when this page first came up
        const auto languages = LanguagesOf(g_release);
        static const int started = nl_settings_language();
        std::array<const char*, 16> names{};
        int language = 0;
        const int count = static_cast<int>(std::min(languages.size(), names.size())), playing = LanguageFor(g_release, p.language);
        for (int i = 0; i < count; ++i) {
            names[static_cast<std::size_t>(i)] = languages[static_cast<std::size_t>(i)].name;
            if (languages[static_cast<std::size_t>(i)].value == playing) language = i;
        }
        if (Rows::Choice("Language", &language, names.data(), count, language,
                         count > 1 ? "The language of the game's text. It changes the next time the game starts."
                                   : "The language of the game's text: this release of the game has no other.")) {
            p.language = languages[static_cast<std::size_t>(language)].value;
            m.player_changed = true;
        }
        if (!l.active && LanguageFor(g_release, p.language) != started) RestartRow("The language changes when the game starts again.");
    }
    m.player_changed |= Rows::Switch("3DS mode", &p.original_3ds, false,
                                     "The game as the 3DS shows it: both screens, the top one above the touch screen, with the game's own HUD and menus "
                                     "on the lower one. It changes the next time the game starts.");
    if (!l.active && p.original_3ds != Presentation::original.load(std::memory_order_relaxed)) {
        RestartRow(p.original_3ds ? "3DS mode comes on when the game starts again." : "3DS mode goes off when the game starts again.");
    }
    if (Rows::Action("Credits", {}, "The open source projects this port is made with. Thank you!")) {
        credits = true;
        page_fresh = true;
    }
    if (!l.active) LeaveRow("");
}

void Overlay::SimpleDisplay(Edit& m) {
    PlayerSettings& p = m.player;
    EmulatorSettings& e = m.emulator;
    {   // (Custom: neither of them. It can be left, not chosen)
        static constexpr const char* names[] = {"Minimum", "Recommended", "Custom"};
        constexpr int custom = static_cast<int>(Presets.size());
        int now = custom;
        for (int i = 0; i < custom; ++i) {
            if (Makes(Presets[static_cast<std::size_t>(i)], p, e)) now = i;
        }
        int preset = now;
        if (Rows::Choice("Video preset", &preset, names, now == custom ? custom + 1 : custom, Recommended,
                         now == custom ? "Your own choices, from the options below. Recommended brings back what this console plays best with."
                                       : Presets[static_cast<std::size_t>(now)].explained)) {
            Apply(Presets[static_cast<std::size_t>(std::min(preset, custom - 1))], p, e);
            m.player_changed = m.emulator_changed = true;
        }
    }
    static Drawer video, hud;
    if (video.Draw("More video options", "The resolution, the frame rate, the colors and the rest, one by one.")) {
        Rows::Indent(1);
        DisplayRows(m);
        Rows::Indent(-1);
    }
    const bool original = m.launcher.active ? p.original_3ds : Presentation::original.load(std::memory_order_relaxed);
    Rows::BeginDisabled(original);
    HudShowRow(m);
    Rows::EndDisabled();
    if (hud.Draw("More HUD options", "Where each part of the HUD goes, how large it is, and the game's own menus.")) {
        Rows::Indent(1);
        HudRows(m);
        Rows::Indent(-1);
    }
}

void Overlay::SimpleCredits() {
    const auto list = [](const char* title, const auto& credits) {
        Rows::Section(title);
        for (const Credit& c : credits) Rows::Info(c.name, c.license, c.explained);
    };
    list("The port", Port);
    list("On the Switch", Switch);
    list("In the program", Libraries);
    list("Letters", Fonts);
    list("Tools", Tools);
}

/// Over the game as it starts, at every start until the menu has been opened once: how it opens (2027-01-01, the user:
/// "like WondersBeyond recomp, I want to have a pop-up that says that in order to open the menu, hit Plus and Minus").
/// At the bottom right, with a bar that runs down.
void Overlay::DrawMenuTip(float width, float height) {
    using namespace Look;
    constexpr double kWait = 1.0, kShow = 15.0, kFade = .35;
    static double up = -1.0;   // since when the game's pictures are there
    if (hint_started.load() < 0.0) return;
    if (GetPlayerSettings().menu_found || visible.load()) {
        hint_started = -1.0;
        return;
    }
    if (up < 0.0) {
        if (FrameRate::game_frames.load(std::memory_order_relaxed) < 30) return;
        up = previous_time;
    }
    const double age = previous_time - up - kWait;
    if (age < 0.0) return;
    if (age >= kShow) {
        hint_started = -1.0;
        return;
    }
    const float alpha = static_cast<float>(std::clamp(std::min(age, kShow - age) / kFade, 0.0, 1.0));
    const float px = 24.f * k, cap = 30.f * k, gap = 9.f * k, pad = 16.f * k, bar = 5.f * k, margin = 26.f * k;
    auto* draw = ImGui::GetForegroundDrawList();
    const auto row = [&](float x, float y, bool shown) {   // (measured, then drawn)
        const auto words = [&](const char* text) {
            const ImVec2 z = Measure(Bold, px, text);
            if (shown) Look::Text(draw, Bold, px, {x, y + (cap - z.y) * .5f}, Color(White), text);
            x += z.x + gap;
        };
        const auto button = [&](const char* name) { x += ButtonCap(draw, {x, y}, cap, name, shown) + gap; };
        words("Press");
        button("+");
        words("and");
        button("-");
        words("together for the settings");
        return x - gap;
    };
    const float w = row(0.f, 0.f, false) + pad * 2.f, h = pad * 2.f + cap + 11.f * k + bar;
    const float rise = (1.f - alpha) * 14.f * k;
    const ImVec2 a{width - margin - w, height - margin - h + rise}, b{a.x + w, a.y + h};
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, ImGui::GetStyle().Alpha * alpha);
    draw->AddRectFilled(a, b, Color(Card), 10.f * k);
    draw->AddRect(a, b, Color(Line), 10.f * k, 0, std::max(1.f, 1.3f * k));
    row(a.x + pad, a.y + pad, true);
    const ImVec2 from{a.x + pad, b.y - pad - bar}, to{b.x - pad, b.y - pad};
    draw->AddRectFilled(from, to, Color(Row), bar * .5f);
    const float left = (to.x - from.x) * static_cast<float>(1.0 - age / kShow);
    if (left > bar) draw->AddRectFilled(from, {from.x + left, to.y}, Color(Yellow), bar * .5f);
    ImGui::PopStyleVar();
}

} // namespace NL
