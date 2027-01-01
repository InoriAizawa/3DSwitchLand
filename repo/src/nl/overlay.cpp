// Copyright 2026 3DNewLand
// Licensed under GPLv2 or any later version
// Refer to the license.txt file included.

#include <algorithm>
#include <array>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <span>
#include <utility>
#ifndef NL_NATIVE
#include <QSettings>
#endif
#include <imgui.h>
#include <imgui_internal.h>
#include <backends/imgui_impl_vulkan.h>
#ifdef NL_OPENGL
#include <backends/imgui_impl_opengl3.h>
#endif
#include "common/logging/log.h"
#include "dump.h"   // (native/runtime: the game file's release)
#include "vk_compile.h"   // (native/runtime: Huawei's driver)
#include "nl/button_glyphs.h"
#include "nl/cheats.h"
#include "nl/frame_rate.h"
#include "nl/menu_look.h"
#include "nl/menu_rows.h"
#include "nl/overlay.h"
#include "nl/presentation.h"

extern "C" void nl_touchpad_draw(float w, float h);   // (#1) the touch controls (native/runtime/nl/touch_controls.cpp)
#ifdef NL_NATIVE
extern "C" int pica_vk_preload_progress(int* done, int* total);   // (#32) native/runtime/pica_vk.c
#endif

#ifdef NL_NATIVE
extern "C" int nl_title_prompt(void);     // runtime/nl/screen.cpp
extern "C" void nl_coop_want(int on);   // runtime/nl/coop.cpp
extern "C" void nl_coop_ways(int share, int bounce);
extern "C" int nl_coop_bubble(int p, const char** name);
extern "C" int nl_coop_holding(void);
#include "nl/coop_net.h"
#endif

namespace NL {
namespace {

double Now() {
    using namespace std::chrono;
    return duration<double>(steady_clock::now().time_since_epoch()).count();
}

struct LoaderData {
    VkInstance instance;
    PFN_vkGetInstanceProcAddr get_instance_proc_addr;
};

PFN_vkVoidFunction LoadVulkanFunction(const char* name, void* user_data) {
    const auto* data = static_cast<const LoaderData*>(user_data);
    return data->get_instance_proc_addr(data->instance, name);
}

void CheckResult(VkResult result) {
    if (result != VK_SUCCESS) {
        LOG_ERROR(Frontend, "Settings overlay Vulkan error {}", static_cast<int>(result));
    }
}

/// A control reminder: the game's buttons and the port's controls as tokens ({A}, {Touch}...),
/// named for the device in use (nl/button_glyphs.h Keys: the pad's labels or the keyboard's keys;
/// in the emulator-based build the 3DS names as the game's icons show them, and both devices').
struct ControlHint {
    const char* keys;
    const char* action;
};

// The game offers the map tools, file copy and delete only by touch (its buttons do nothing
// there); touch mode reaches them. (3dnewland shows no help text beside its menus, 2026-11-17, the user: "we no longer
// need but I do want them to be re-worked": its D-pad works their touch buttons, and the pause map shows its buttons'
// icons on it, compositor.cpp PauseExtras; only touch mode's own controls are named.)
constexpr ControlHint PauseMapHints[] = {
    {"{R}", "Samus page"},
    {"{B}", "Back to the game"},
    {"{Touch}", "Touch mode: scan, map pins, info, settings"},
};
constexpr ControlHint PauseSamusHints[] = {
    {"{Stick}", "Choose an item"},
    {"{A}", "Read more"},
    {"{L}", "Map"},
    {"{B}", "Back to the game"},
};
constexpr ControlHint MapPinsHints[] = {
    {"{Touch}", "Touch mode: move the pins"},
    {"{B}", "Back to the map"},
};
constexpr ControlHint FileListHints[] = {
    {"{A}", "Open a file"},
    {"{Touch}", "Touch mode: copy or delete an open file"},
};
constexpr ControlHint FileOpenHints[] = {
    {"{Touch}", "Touch mode: copy or delete"},
    {"{B}", "Back to the files"},
};
constexpr ControlHint TouchHints[] = {
    {"{Move}", "Move"},
    {"{Tap}", "Tap; hold to drag"},
    {"{Leave}", "Leave touch mode"},
};
constexpr ControlHint MapPinsTouchHints[] = {
    {"{Move}", "Move"},
    {"Up", "The pins on the map (down: the buttons again)"},
    {"Hold {Tap} on a pin", "Drag it to the map, or to the bin to remove it"},
    {"{Leave}", "Leave touch mode"},
};
constexpr std::span<const ControlHint> HintSets[] = {
    PauseMapHints, PauseSamusHints, MapPinsHints, FileListHints,
    FileOpenHints, TouchHints,      MapPinsTouchHints,
};
enum HintSet { PauseMap, PauseSamus, MapPins, FileList, FileOpen, Touch, MapPinsTouch };

} // namespace

#ifndef NL_NATIVE
void PlayerSettings::Load(const QString& path) {
    QSettings file(path, QSettings::IniFormat);
    widescreen = file.value(QStringLiteral("widescreen"), widescreen).toBool();
    ultrawide = file.value(QStringLiteral("ultrawide"), ultrawide).toBool() && widescreen;   // never on without 16:9
    camera_lock = file.value(QStringLiteral("camera_lock"), camera_lock).toBool();
    camera_zoom = std::clamp(file.value(QStringLiteral("camera_zoom"), camera_zoom).toFloat(),
                             CameraZoomMin, CameraZoomMax);
    hud_scale = file.value(QStringLiteral("hud_scale"), hud_scale).toFloat();
    hud_opacity = file.value(QStringLiteral("hud_opacity"), hud_opacity).toFloat();
    show_minimap = file.value(QStringLiteral("show_minimap"), show_minimap).toBool();
    minimap_size = file.value(QStringLiteral("minimap_size"), minimap_size).toFloat();
    minimap_opacity = file.value(QStringLiteral("minimap_opacity"), minimap_opacity).toFloat();
    minimap_brightness = file.value(QStringLiteral("minimap_brightness"), minimap_brightness).toFloat();
    show_counters = file.value(QStringLiteral("show_counters"), show_counters).toBool();
    show_abilities = file.value(QStringLiteral("show_abilities"), show_abilities).toBool();
    hud_within_16_9 = file.value(QStringLiteral("hud_within_16_9"), hud_within_16_9).toBool();
    show_hud = file.value(QStringLiteral("show_hud"), show_hud).toBool();
    for (std::size_t i = 0; i < hud_place.size(); i++) {
        const int v = file.value(QString::fromLatin1(HudKeys[i]), hud_place[i]).toInt();
        if (v >= Presentation::HudHidden && v < Presentation::HudPlaces) hud_place[i] = v;
    }
    for (std::size_t i = 0; i < hud_from.size(); i++) hud_from[i] = std::clamp(file.value(QString::fromLatin1(HudFromKeys[i]), hud_from[i]).toInt(), 0, 2);
    hud_size = file.value(QStringLiteral("hud_size"), hud_size).toFloat();
    panel_scale = file.value(QStringLiteral("panel_scale"), panel_scale).toFloat();
    fit_pause = file.value(QStringLiteral("fit_pause"), fit_pause).toBool();
    menu_backdrop = file.value(QStringLiteral("menu_backdrop"), menu_backdrop).toFloat();
    control_hints = file.value(QStringLiteral("control_hints"), control_hints).toBool();
    menu_scale = file.value(QStringLiteral("menu_scale"), menu_scale).toFloat();
    show_fps = file.value(QStringLiteral("show_fps"), show_fps).toBool();
    frame_rate = file.value(QStringLiteral("frame_rate"), frame_rate).toInt();
    bloom = std::clamp(file.value(QStringLiteral("bloom"), bloom).toFloat(), 0.f, 1.f);
    hdr = file.value(QStringLiteral("hdr"), hdr).toBool();
    hdr_peak = file.value(QStringLiteral("hdr_peak"), hdr_peak).toFloat();
    hdr_paper = file.value(QStringLiteral("hdr_paper"), hdr_paper).toFloat();
    fxaa = file.value(QStringLiteral("fxaa"), fxaa).toBool();
    smooth_packs = file.value(QStringLiteral("smooth_packs"), smooth_packs).toBool();
    brightness = std::clamp(file.value(QStringLiteral("brightness"), brightness).toFloat(), .5f, 1.5f);
    contrast = std::clamp(file.value(QStringLiteral("contrast"), contrast).toFloat(), .5f, 1.5f);
    saturation = std::clamp(file.value(QStringLiteral("saturation"), saturation).toFloat(), .5f, 1.5f);
    stereo = std::clamp(file.value(QStringLiteral("stereo"), stereo).toInt(), 0, static_cast<int>(StereoNames.size()) - 1);
    stereo_depth = std::clamp(file.value(QStringLiteral("stereo_depth"), stereo_depth).toFloat(), StereoDepthMin, 1.f);
    stereo_swap = file.value(QStringLiteral("stereo_swap"), stereo_swap).toBool();
    fog = file.value(QStringLiteral("fog"), fog).toBool();
    touch_controls = file.value(QStringLiteral("touch_controls"), touch_controls).toBool();
    rumble = file.value(QStringLiteral("rumble"), rumble).toBool();
    rumble_strength = std::clamp(file.value(QStringLiteral("rumble_strength"), rumble_strength).toFloat(), RumbleStrengthMin,
                                 RumbleStrengthMax);
    if (std::find(FrameRate::Choices.begin(), FrameRate::Choices.end(), frame_rate) ==
        FrameRate::Choices.end()) {
        frame_rate = 60;
    }
    unlock_galleries = file.value(QStringLiteral("unlock_galleries"), unlock_galleries).toBool();
    unlock_fusion_mode =
        file.value(QStringLiteral("unlock_fusion_mode"), unlock_fusion_mode).toBool();
    unlock_hard_mode = file.value(QStringLiteral("unlock_hard_mode"), unlock_hard_mode).toBool();
    fusion_suit = file.value(QStringLiteral("fusion_suit"), fusion_suit).toBool();
    infinite_energy = file.value(QStringLiteral("infinite_energy"), infinite_energy).toBool();
    stop_timer = file.value(QStringLiteral("stop_timer"), stop_timer).toBool();
    infinite_lives = file.value(QStringLiteral("infinite_lives"), infinite_lives).toBool();
    invincible = file.value(QStringLiteral("invincible"), invincible).toBool();
    infinite_missiles = file.value(QStringLiteral("infinite_missiles"), infinite_missiles).toBool();
    infinite_aeion = file.value(QStringLiteral("infinite_aeion"), infinite_aeion).toBool();
}

void PlayerSettings::Save(const QString& path) const {
    QSettings file(path, QSettings::IniFormat);
    file.setValue(QStringLiteral("widescreen"), widescreen);
    file.setValue(QStringLiteral("ultrawide"), ultrawide);
    file.setValue(QStringLiteral("camera_lock"), camera_lock);
    file.setValue(QStringLiteral("camera_zoom"), camera_zoom);
    file.setValue(QStringLiteral("hud_scale"), hud_scale);
    file.setValue(QStringLiteral("hud_opacity"), hud_opacity);
    file.setValue(QStringLiteral("show_minimap"), show_minimap);
    file.setValue(QStringLiteral("minimap_size"), minimap_size);
    file.setValue(QStringLiteral("minimap_opacity"), minimap_opacity);
    file.setValue(QStringLiteral("minimap_brightness"), minimap_brightness);
    file.setValue(QStringLiteral("show_counters"), show_counters);
    file.setValue(QStringLiteral("show_abilities"), show_abilities);
    file.setValue(QStringLiteral("hud_within_16_9"), hud_within_16_9);
    file.setValue(QStringLiteral("show_hud"), show_hud);
    for (std::size_t i = 0; i < hud_place.size(); i++) file.setValue(QString::fromLatin1(HudKeys[i]), hud_place[i]);
    for (std::size_t i = 0; i < hud_from.size(); i++) file.setValue(QString::fromLatin1(HudFromKeys[i]), hud_from[i]);
    file.setValue(QStringLiteral("hud_size"), hud_size);
    file.setValue(QStringLiteral("panel_scale"), panel_scale);
    file.setValue(QStringLiteral("fit_pause"), fit_pause);
    file.setValue(QStringLiteral("menu_backdrop"), menu_backdrop);
    file.setValue(QStringLiteral("control_hints"), control_hints);
    file.setValue(QStringLiteral("menu_scale"), menu_scale);
    file.setValue(QStringLiteral("show_fps"), show_fps);
    file.setValue(QStringLiteral("frame_rate"), frame_rate);
    file.setValue(QStringLiteral("bloom"), bloom);
    file.setValue(QStringLiteral("hdr"), hdr);
    file.setValue(QStringLiteral("hdr_peak"), hdr_peak);
    file.setValue(QStringLiteral("hdr_paper"), hdr_paper);
    file.setValue(QStringLiteral("fxaa"), fxaa);
    file.setValue(QStringLiteral("smooth_packs"), smooth_packs);
    file.setValue(QStringLiteral("brightness"), brightness);
    file.setValue(QStringLiteral("contrast"), contrast);
    file.setValue(QStringLiteral("saturation"), saturation);
    file.setValue(QStringLiteral("stereo"), stereo);
    file.setValue(QStringLiteral("stereo_depth"), stereo_depth);
    file.setValue(QStringLiteral("stereo_swap"), stereo_swap);
    file.setValue(QStringLiteral("fog"), fog);
    file.setValue(QStringLiteral("touch_controls"), touch_controls);
    file.setValue(QStringLiteral("rumble"), rumble);
    file.setValue(QStringLiteral("rumble_strength"), rumble_strength);
    file.setValue(QStringLiteral("unlock_galleries"), unlock_galleries);
    file.setValue(QStringLiteral("unlock_fusion_mode"), unlock_fusion_mode);
    file.setValue(QStringLiteral("unlock_hard_mode"), unlock_hard_mode);
    file.setValue(QStringLiteral("fusion_suit"), fusion_suit);
    file.setValue(QStringLiteral("infinite_energy"), infinite_energy);
    file.setValue(QStringLiteral("stop_timer"), stop_timer);
    file.setValue(QStringLiteral("infinite_lives"), infinite_lives);
    file.setValue(QStringLiteral("invincible"), invincible);
    file.setValue(QStringLiteral("infinite_missiles"), infinite_missiles);
    file.setValue(QStringLiteral("infinite_aeion"), infinite_aeion);
}
#endif

PlayerSettings PlayerSettings::AsPlayed() const {
    PlayerSettings s = *this;
    if (s.aspect_4_3) {   // 4:3 mode: the 3DS's width (the player's widescreen settings kept for when it is off)
        s.widescreen = s.ultrawide = s.fill_16_10 = false;
    }
    if (!Presentation::original.load(std::memory_order_relaxed)) return s;
    // 3DS mode: the 3DS's 5:3 view at the game's own camera (the screens are video.c's, set by main.c at the start). The
    // two-screen layouts neither squeeze nor zoom the world's draws (nl_single), so a wider view or a zoom would only
    // widen the camera there. The video and texture settings stay the player's.
    s.widescreen = s.ultrawide = s.fill_16_10 = s.aspect_4_3 = false;
    s.camera_zoom = 1.f;
    return s;
}

void PlayerSettings::Publish() const {
    namespace P = Presentation;
    const PlayerSettings s = AsPlayed();
    P::widescreen = s.widescreen;
    P::ultrawide = s.ultrawide;
#ifdef NL_NATIVE
    nl_coop_want(s.two_players);
    coop_net_set_direct(s.online_direct);
    coop_net_set_room(s.online_name.c_str(), s.online_public);
#endif
    P::fill_16_10 = s.fill_16_10;
    P::aspect_4_3 = s.aspect_4_3;
#ifdef NL_NATIVE
    // (online: what changes the game is the host's for both, held each frame, nl_coop_rules_hold; the menu closing
    // applied the player's own in between, and a frame of the game could take it)
    const bool held = nl_coop_holding();
#else
    const bool held = false;
#endif
#ifdef NL_NATIVE
    if (!held) nl_coop_ways(s.share_items, s.coop_bounce);
#endif
    if (!held) {
        P::zoom = s.camera_zoom;
        P::camera_lock = s.camera_lock;
        P::wide_culling = s.wide_culling;
    }
    P::hud_scale = s.hud_scale;
    P::hud_opacity = s.hud_opacity;
    P::show_minimap = s.show_minimap;
    P::minimap_size = s.minimap_size;
    P::minimap_opacity = s.minimap_opacity;
    P::minimap_brightness = s.minimap_brightness;
    P::show_counters = s.show_counters;
    P::show_abilities = s.show_abilities;
    P::hud_within_16_9 = s.hud_within_16_9;
    P::show_hud = s.show_hud;
    for (std::size_t i = 0; i < s.hud_place.size(); i++) P::hud_place[i] = s.hud_place[i];
    for (std::size_t i = 0; i < s.hud_from.size(); i++) P::hud_from[i] = s.hud_from[i];
    P::hud_size = s.hud_size;
    P::panel_scale = s.panel_scale;
    P::fit_pause = s.fit_pause;
    P::menu_backdrop = s.menu_backdrop;
    P::bloom = s.bloom;
    P::hdr = s.hdr;
    P::hdr_peak = s.hdr_peak;
    P::hdr_paper = s.hdr_paper;
    P::fxaa = s.fxaa;
    P::smooth_packs = s.smooth_packs;
    P::brightness = s.brightness;
    P::contrast = s.contrast;
    P::saturation = s.saturation;
    P::stereo = s.stereo;
    P::stereo_depth = s.stereo_depth;
    P::stereo_swap = s.stereo_swap;
    P::fog = s.fog;
    P::touch_controls = s.touch_controls;
    P::touch_white = s.touch_white;
    P::rumble = s.rumble;
    P::rumble_strength = s.rumble_strength;
    FrameRate::target = s.frame_rate;
    if (held) return;
    Cheats::enabled = (s.unlock_galleries ? Cheats::Galleries : 0u) |
                      (s.unlock_fusion_mode ? Cheats::FusionMode : 0u) |
                      (s.unlock_hard_mode ? Cheats::HardMode : 0u) |
                      (s.fusion_suit ? Cheats::FusionSuit : 0u) |
                      (s.infinite_energy ? Cheats::InfiniteEnergy : 0u) |
                      (s.infinite_missiles ? Cheats::InfiniteMissiles : 0u) |
                      (s.infinite_aeion ? Cheats::InfiniteAeion : 0u) |
                      (s.stop_timer ? Cheats::StopTimer : 0u) |
                      (s.infinite_lives ? Cheats::InfiniteLives : 0u) |
                      (s.invincible ? Cheats::Invincible : 0u);
    Cheats::damage_taken = Cheats::DamageChoice(Cheats::DamageTakenChoices, s.damage_taken);
    Cheats::damage_dealt = Cheats::DamageChoice(Cheats::DamageDealtChoices, s.damage_dealt);
}

Overlay::Overlay() {
    context = ImGui::CreateContext();
    ImGui::SetCurrentContext(context);
    auto& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.LogFilename = nullptr;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
    io.BackendFlags |= ImGuiBackendFlags_HasGamepad;
    // The game's layout, Nintendo's: its A is the right face button (Xbox B) and chooses, its B
    // the bottom one (Xbox A) and goes back. 3dnewland gives the pad's choosing button as the
    // right one (overlay_host.cpp PadKeyOf: an Xbox or PlayStation pad chooses with the bottom one).
    io.ConfigNavSwapGamepadButtons = true;
    io.ConfigNavCursorVisibleAuto = true;
    LoadFonts();
}

extern "C" void video_menu_queue(int take);   // video.c: the graphics queue, shared with the game's renderer

/// The letters and the icon at the scales in use
void Overlay::LoadFonts() {
    Look::LoadFonts(ImGui::GetIO().Fonts, font_k, font_s);
}

/// The fonts made again when the text's size changed (the window's or the menu's size), once it has stayed the same for a
/// moment: letters made at another size and stretched are soft (32 pixels shown at 64 on a 4K display). Between two frames.
/// `start`: the start screen's scale, 0 while a game runs (its letters and the icon are left out).
void Overlay::FitFonts(float settings, float start) {
    if (settings != wanted_k || start != wanted_s) {
        wanted_k = settings;
        wanted_s = start;
        font_steady = 0;
    } else if (font_steady < 15) {
        ++font_steady;
    }
    if (!Look::LetteringChanged() && ((settings == font_k && start == font_s) || (fonts_fitted && font_steady < 15))) return;
    fonts_fitted = true;
    font_k = settings;
    font_s = start;
#ifdef NL_OPENGL
    if (opengl) {
        ImGui_ImplOpenGL3_DestroyFontsTexture();   // (its NewFrame makes the new one)
        LoadFonts();
        return;
    }
#endif
    LoadFonts();
    video_menu_queue(1);
    ImGui_ImplVulkan_CreateFontsTexture();   // (waits for the frames drawn with the old one)
    video_menu_queue(0);
}

Overlay::~Overlay() {
    if (context) {
        ImGui::DestroyContext(context);
    }
}

void Overlay::SetVisible(bool show) {
    if (!show && launcher_active.load()) {
        return;   // the launcher is this menu: it stays open
    }
    visible = show;
    // Input goes back to the game only once the closing button is released (InputBridge).
    if (show) {
        Presentation::block_game_input = true;
        std::scoped_lock lock{mutex};
        player.menu_found = true;   // (kept with the settings when it closes)
    }
    if (!show) {
        // Persist anything changed while the menu was open.
        Act(OverlayAction::Kind::Player);
    }
}

void Overlay::ShowStartupHint() {
    hint_started = Now();
}

void Overlay::SetEmulatorSettings(const EmulatorSettings& settings) {
    std::scoped_lock lock{mutex};
    emulator = settings;
}

void Overlay::SetPlayerSettings(const PlayerSettings& settings) {
    std::scoped_lock lock{mutex};
    player = settings;
    player.Publish();
}

PlayerSettings Overlay::GetPlayerSettings() {
    std::scoped_lock lock{mutex};
    return player;
}

void Overlay::Push(const Event& event) {
    std::scoped_lock lock{mutex};
    events.push_back(event);
}

void Overlay::Key(int key, bool down) {
    Push({Event::Type::Key, key, down, 0.f, 0.f});
}

void Overlay::Analog(int key, bool down, float value) {
    Push({Event::Type::Analog, key, down, value, 0.f});
}

void Overlay::MousePosition(float x, float y) {
    Push({Event::Type::Position, 0, false, x, y});
}

void Overlay::MouseButton(int button, bool down) {
    Push({Event::Type::Button, button, down, 0.f, 0.f});
}

void Overlay::MouseWheel(float delta) {
    Push({Event::Type::Wheel, 0, false, 0.f, delta});
}

bool Overlay::OnPage(float x, float y) const {
    return x >= page_rect[0].load(std::memory_order_relaxed) && y >= page_rect[1].load(std::memory_order_relaxed) &&
           x < page_rect[2].load(std::memory_order_relaxed) && y < page_rect[3].load(std::memory_order_relaxed);
}

void Overlay::TouchScroll(float dy) {
    Push({Event::Type::Scroll, 0, false, 0.f, dy});
}

void Overlay::Text(const char* utf8) {
    std::scoped_lock lock{mutex};
    while (utf8 && *utf8) {
        unsigned int c = 0;
        const int n = ImTextCharFromUtf8(&c, utf8, nullptr);
        if (n <= 0) break;
        utf8 += n;
        events.push_back({Event::Type::Text, static_cast<int>(c), false, 0.f, 0.f});
    }
}

std::vector<OverlayAction> Overlay::TakeActions() {
    std::scoped_lock lock{mutex};
    return std::exchange(actions, {});
}

void Overlay::Act(OverlayAction::Kind kind, int value, std::string text) {
    std::scoped_lock lock{mutex};
    actions.push_back({kind, emulator, value, std::move(text)});
}

void Overlay::SetLauncher(const LauncherSnapshot& snapshot) {
    {
        std::scoped_lock lock{mutex};
        launcher = snapshot;
    }
    launcher_active = snapshot.active;
    if (snapshot.active) {
        visible = true;
    }
}

void Overlay::SetControls(const ControlsSnapshot& snapshot) {
    std::scoped_lock lock{mutex};
    controls = snapshot;
}

void Overlay::SetMods(const ModsSnapshot& snapshot) {
    std::scoped_lock lock{mutex};
    mods = snapshot;
}

void Overlay::SetFps60(int state, const std::string& note, bool installed) {
    std::scoped_lock lock{mutex};
    mods.fps60_state = state;
    mods.fps60_note = note;
    mods.fps60_installed = installed;
}

void Overlay::PlayerChanged(bool layout) {
    std::scoped_lock lock{mutex};
    player.Publish();
    if (layout) {
        actions.push_back({OverlayAction::Kind::Layout, emulator});
    }
}

void Overlay::EmulatorChanged() {
    std::scoped_lock lock{mutex};
    actions.push_back({OverlayAction::Kind::Emulator, emulator});
}

void Overlay::Init(const OverlayHook::VulkanContext& vulkan) {
    ImGui::SetCurrentContext(context);
    LoaderData loader{vulkan.instance, vulkan.get_instance_proc_addr};
    if (!ImGui_ImplVulkan_LoadFunctions(vulkan.api_version, LoadVulkanFunction, &loader)) {
        LOG_ERROR(Frontend, "Settings overlay: Vulkan functions unavailable");
        return;
    }
    ImGui_ImplVulkan_InitInfo info{};
    info.ApiVersion = vulkan.api_version;
    info.Instance = vulkan.instance;
    info.PhysicalDevice = vulkan.physical_device;
    info.Device = vulkan.device;
    info.QueueFamily = vulkan.queue_family;
    info.Queue = vulkan.queue;
    info.RenderPass = vulkan.render_pass;
    if (!vulkan.render_pass) {
        // 3dnewland draws its presentation with dynamic rendering
        info.UseDynamicRendering = true;
        info.PipelineRenderingCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO_KHR;
        info.PipelineRenderingCreateInfo.colorAttachmentCount = 1;
        info.PipelineRenderingCreateInfo.pColorAttachmentFormats = &vulkan.color_format;
    }
    info.MinImageCount = 2;
    // One spare vertex buffer set beyond the frames the presenter keeps in flight.
    info.ImageCount = std::max(3u, vulkan.image_count + 1);
    info.DescriptorPoolSize = 8;
    info.CheckVkResultFn = CheckResult;
    vk_compile_lock();   // its pipeline: with Huawei's driver, not while the game's compile (vk_compile.h, #14)
    const bool initialized = ImGui_ImplVulkan_Init(&info);
    vk_compile_unlock();
    if (!initialized) {
        LOG_ERROR(Frontend, "Settings overlay: initialization failed");
        return;
    }
    {
        // Upload the font now; NewFrame would otherwise submit from inside command recording.
        std::scoped_lock lock{*vulkan.queue_mutex};
        ImGui_ImplVulkan_CreateFontsTexture();
    }
    backend_ready = true;
    previous_time = Now();
}

void Overlay::InitOpenGL() {
#ifdef NL_OPENGL
    ImGui::SetCurrentContext(context);
    if (!ImGui_ImplOpenGL3_Init("#version 330 core")) {
        LOG_ERROR(Frontend, "Settings overlay: OpenGL initialization failed");
        return;
    }
    opengl = true;
    backend_ready = true;
    previous_time = Now();
#endif
}

void Overlay::Shutdown() {
    if (!backend_ready) {
        return;
    }
    ImGui::SetCurrentContext(context);
#ifdef NL_OPENGL
    if (opengl) {
        ImGui_ImplOpenGL3_Shutdown();
        opengl = backend_ready = false;
        return;
    }
#endif
    ImGui_ImplVulkan_Shutdown();
    backend_ready = false;
}

void Overlay::Draw(VkCommandBuffer command, std::uint32_t width, std::uint32_t height) {
    if (!backend_ready || opengl) {
        return;
    }
    BuildFrame(width, height, ImGui_ImplVulkan_NewFrame);
    ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), command);
}

void Overlay::DrawOpenGL(std::uint32_t width, std::uint32_t height) {
#ifdef NL_OPENGL
    if (!backend_ready || !opengl) {
        return;
    }
    BuildFrame(width, height, ImGui_ImplOpenGL3_NewFrame);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
#else
    (void)width;
    (void)height;
#endif
}

void Overlay::BuildFrame(std::uint32_t width, std::uint32_t height, void (*new_frame)()) {
    ImGui::SetCurrentContext(context);
    auto& io = ImGui::GetIO();
    io.DisplaySize = {static_cast<float>(width), static_cast<float>(height)};
    const double now = Now();
    io.DeltaTime = static_cast<float>(std::clamp(now - previous_time, 1e-5, .25));
    previous_time = now;

    // The game's own frames: the display refreshes at least twice per frame at 30 FPS.
    const std::uint64_t frames = FrameRate::game_frames.load(std::memory_order_relaxed);
    const bool still = visible.load() && SimpleMenu();   // (the game stands still under it: no rate to tell, the last one kept)
    if (still) {
        fps_frames = frames;
        fps_started = now;
    } else if (now - fps_started >= 1.0) {
        fps = static_cast<float>(static_cast<double>(frames - fps_frames) / (now - fps_started));
        fps_frames = frames;
        fps_started = now;
    }

    const bool show = visible.load();
    bool pad_pressed = false;   // a controller's button down since the last frame
    {
        std::scoped_lock lock{mutex};
        for (const auto& event : events) {
            switch (event.type) {
            case Event::Type::Key:
                io.AddKeyEvent(static_cast<ImGuiKey>(event.code), event.down);
                pad_pressed |= event.down && event.code >= ImGuiKey_GamepadStart && event.code <= ImGuiKey_GamepadR3;
                break;
            case Event::Type::Analog:
                io.AddKeyAnalogEvent(static_cast<ImGuiKey>(event.code), event.down, event.x);
                break;
            case Event::Type::Position:
                io.AddMousePosEvent(event.x, event.y);
                break;
            case Event::Type::Button:
                io.AddMouseButtonEvent(event.code, event.down);
                break;
            case Event::Type::Wheel:
                io.AddMouseWheelEvent(0.f, event.y);
                break;
            case Event::Type::Scroll:   // as many of the wheel's notches as move the page with the finger
                io.AddMouseWheelEvent(0.f, event.y / scroll_step);
                break;
            case Event::Type::Text:
                io.AddInputCharacter(static_cast<unsigned int>(event.code));
                break;
            }
        }
        events.clear();
    }
    if (!show) {
        io.ClearInputKeys();
        io.AddMouseButtonEvent(0, false);
    }

    // Sizes follow the view: the settings are laid out for 1280 x 720, the start screen for 960 x 720. The menu's size
    // setting is taken once its row is let go: the row would move away under the mouse.
    const bool launching = launcher_active.load();   // the launcher: no game behind the menu
    const float w = static_cast<float>(width), h = static_cast<float>(height);
    if (!(show && Rows::Holding())) menu_size = std::clamp(GetPlayerSettings().menu_scale, .7f, 1.3f);
    Look::k = std::max(.3f, std::min(h / 720.f, w / 1280.f) * menu_size);
    Clean::s = std::max(.3f, std::min(h / 720.f, w / 960.f));
    FitFonts(Look::k, launching ? Clean::s : 0.f);
    static const ImGuiStyle base_style = ImGui::GetStyle();
    ImGui::GetStyle() = base_style;
    Look::plain = launching && screen != Screen::Settings;
    // whole pixels, the size the fonts are made at: each letter is shown as it was drawn
    io.FontDefault = Look::Font(Look::SemiBold, 20.f * Look::k);
    io.FontGlobalScale = 20.f * Look::k / io.FontDefault->FontSize;

    // A controller's press shows the focus and acts at once: after the mouse moved over the menu, ImGui hid the focus
    // and took the next press only to show it again (the launcher's Play wanted A twice, 2026-12-05)
    if (pad_pressed) {
        ImGui::GetCurrentContext()->NavCursorVisible = true;
        static const bool trace = std::getenv("PWR_INPUT_TRACE") != nullptr;
        if (trace) std::fprintf(stderr, "overlay: pad press: nav id %08x, window %s, visible %d\n", ImGui::GetCurrentContext()->NavId,
                                ImGui::GetCurrentContext()->NavWindow ? ImGui::GetCurrentContext()->NavWindow->Name : "none", show);
    }
    new_frame();
    ImGui::NewFrame();
    if (!launching) {
        DrawPreload(w, h);
        if (SimpleMenu()) DrawMenuTip(w, h);
        else DrawHint(h);
    }
    if (!show) {
        DrawControlHints(w, h);
    }
    if (!launching) DrawCoopState(w, show);
    if (GetPlayerSettings().show_fps && !launching && !still) {
        DrawFps(w, h, show);
    }
    if (!show && !launching) {   // (#1) phones and tablets: the touch controls (nl/touch_controls.cpp), under the menu
        nl_touchpad_draw(w, h);
    }
    if (show) {
        if (!was_visible) {
            ImGui::SetNextWindowFocus();
        }
        DrawMenu(!was_visible);
    }
    was_visible = show;
    typing.store(show && ImGui::GetIO().WantTextInput);
    ImGui::Render();
}

// 3DNewLand (#32): the pipelines of earlier sessions being built at the start, with a bar. A build whose shaders changed
// builds them all again once (17 s on a GTX 650, over a minute on a Mali-G52 phone), and the screen stayed black
// meanwhile: it looked like a hang. Shown once it has taken a second (it is a tenth of one with the driver's cache).
void Overlay::DrawPreload(float width, float height) {
    using namespace Look;
    static double seen = -1.0;
    int done = 0, total = 0;
    if (!pica_vk_preload_progress(&done, &total) || total <= 0) {
        seen = -1.0;
        return;
    }
    if (seen < 0.0) seen = Now();
    if (Now() - seen < 1.0) return;
    char line[96];
    std::snprintf(line, sizeof line, "Preparing the graphics: %d of %d", std::min(done, total), total);
    const char* note = "Once after an update or a new graphics driver";
    const float size = 20.f * k, small = 14.f * k, pad = 16.f * k;
    const ImVec2 a = Measure(Bold, size, line), b = Measure(SemiBold, small, note);
    const float box_w = std::max(a.x, b.x) + 2.f * pad, bar_h = 6.f * k, bar_w = box_w - 2.f * pad;
    const float box_h = a.y + b.y + bar_h + 2.f * pad + 16.f * k;
    const float x = (width - box_w) * .5f, y = height - box_h - 34.f * k;
    auto* draw = ImGui::GetForegroundDrawList();
    draw->AddRectFilled({x, y}, {x + box_w, y + box_h}, Color(Card, .92f), 9.f * k);
    draw->AddRect({x, y}, {x + box_w, y + box_h}, Color(Line), 9.f * k, 0, std::max(1.f, 1.3f * k));
    Look::Text(draw, Bold, size, {x + pad, y + pad}, Color(White), line);
    const float bar_y = y + pad + a.y + 9.f * k;
    draw->AddRectFilled({x + pad, bar_y}, {x + pad + bar_w, bar_y + bar_h}, Color(Row), bar_h * .5f);
    draw->AddRectFilled({x + pad, bar_y}, {x + pad + bar_w * std::min(1.f, static_cast<float>(done) / static_cast<float>(total)), bar_y + bar_h},
                        Color(Yellow), bar_h * .5f);
    Look::Text(draw, SemiBold, small, {x + pad, bar_y + bar_h + 7.f * k}, Color(Dim), note);
}

/// Words over the game on a dark plate, centered on `x`; its height
static float Plate(ImDrawList* draw, float x, float y, Look::Face face, float px, const char* text, float strength) {
    using namespace Look;
    const ImVec2 z = Measure(face, px, text), pad{px * .7f, px * .32f};
    draw->AddRectFilled({x - z.x * .5f - pad.x, y}, {x + z.x * .5f + pad.x, y + z.y + pad.y * 2.f}, Color(Backdrop, strength), z.y * .5f + pad.y);
    Look::Text(draw, face, px, {x - z.x * .5f, y + pad.y}, Color(White), text);
    return z.y + pad.y * 2.f;
}

void Overlay::DrawHint(float height) {
    using namespace Look;
    const double started = hint_started.load();
    if (started < 0.0) {
        return;
    }
    // Hold while the title comes up, then fade out over two seconds, as in DekUI.
    const float t = static_cast<float>(previous_time - started);
    const float fade = std::clamp((t - 7.f) / 2.f, 0.f, 1.f);
    const float alpha = 1.f - fade * fade * (3.f - 2.f * fade);
    if (alpha <= 0.f) {
        hint_started = -1.0;
        return;
    }
    // 3DNewLand: with the buttons of the device in use (ButtonGlyphs::Keys: Enter on the keyboard). Where the title's own
    // "Press A to Start!" shows (screen.cpp nl_title_prompt), at the bottom left, the hint is at the top.
    const std::string choose = ButtonGlyphs::Keys("{Choose}"), settings = ButtonGlyphs::Keys("{Close}");
    const float px = 17.f * k, cap = 21.f * k, gap = 7.f * k, pad = 11.f * k;
    auto* draw = ImGui::GetForegroundDrawList();
    const float y = nl_title_prompt() ? 18.f * k + pad : height - 18.f * k - cap - pad;
    const auto row = [&](bool shown) {   // (measured, then drawn)
        float x = 18.f * k + pad;
        const auto words = [&](const char* text) {
            const ImVec2 z = Measure(SemiBold, px, text);
            if (shown) Look::Text(draw, SemiBold, px, {x, y + (cap - z.y) * .5f}, Color(White, alpha), text);
            x += z.x + gap;
        };
        const auto button = [&](const std::string& name) { x += ButtonCap(draw, {x, y}, cap, name, shown) + gap; };
        words("Press");
        button(choose);
        words("to start");
        x += 16.f * k;
        // "Create + Options or F1": each button on a cap of its own
        for (std::size_t from = 0; from < settings.size();) {
            const std::size_t plus = settings.find(" + ", from), either = settings.find(" or ", from), to = std::min({plus, either, settings.size()});
            button(settings.substr(from, to - from));
            if (to == settings.size()) break;
            words(to == plus ? "+" : "or");
            from = to + (to == plus ? 3 : 4);
        }
        words("Settings");
        return x - gap;
    };
    const float right = row(false);
    draw->AddRectFilled({18.f * k, y - pad}, {right + pad, y + cap + pad}, Color(Backdrop, alpha), 9.f * k);
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, ImGui::GetStyle().Alpha * alpha);   // (the caps')
    row(true);
    ImGui::PopStyleVar();
}

void Overlay::DrawControlHints(float width, float height) {
    namespace P = Presentation;
    // (not a menu that no Start press opened: the game's own screen over play, whose buttons are not the pause menu's)
    const bool menu = static_cast<P::Bottom>(P::bottom.load()) == P::Bottom::Menu &&
                      P::panel_visible.load() && !P::menu_unasked.load();
    const auto page = static_cast<P::Page>(P::page.load());
    // The menu's "Menu help text" option turns off every set, touch mode's too. (3dnewland has no such option: touch
    // mode's, the only set it shows, is always on.)
#ifdef NL_NATIVE
    const bool enabled = true;
#else
    const bool enabled = GetPlayerSettings().control_hints;
#endif
    int set = -1;
    if (enabled && P::touch_mode.load()) {
        set = menu && page == P::Page::MapPins && !P::world_map.load() ? MapPinsTouch : Touch;
    } else if (enabled && menu) {
#ifdef NL_NATIVE
        (void)page;   // (3dnewland: its menus' buttons are on them; touch mode's alone are named)
#else
        switch (page) {
        case P::Page::PauseMap:
            set = PauseMap;
            break;
        case P::Page::PauseSamus:
            set = PauseSamus;
            break;
        case P::Page::MapPins:
            set = MapPins;
            break;
        case P::Page::FileList:
            set = FileList;
            break;
        case P::Page::FileOpen:
            set = FileOpen;
            break;
        default:
            break;
        }
#endif
    }
    // Fade in and out with the panel, keeping the last set while fading out.
    const float step = ImGui::GetIO().DeltaTime * 6.f;
    hint_alpha = std::clamp(hint_alpha + (set >= 0 ? step : -step), 0.f, 1.f);
    if (set >= 0) {
        hint_set = set;
    }
    const float x1 = static_cast<float>(P::panel_x1.load());
    const float y1 = static_cast<float>(P::panel_y1.load());
    if (hint_alpha <= 0.f || hint_set < 0 || x1 <= 0.f) {
        return;
    }

    // A column beside the panel, sized by the view so it fits in the room the 4:3 panel leaves
    // in a 16:9 view; over the view's corner when the window has no room beside it.
    using namespace Look;
    const float size = std::clamp(height * .026f, 14.f, 72.f);
    const float pad = size * .6f;
    const float gap = size * .5f;
    const float room = width - x1 - 2.f * gap;
    const bool beside = room >= size * 6.f;
    const float box_w = beside ? std::min(room, size * 13.f) : std::min(width - 2.f * gap, size * 15.f);
    const float text_w = box_w - 2.f * pad;
    ImFont* const font = Font(SemiBold, size);
    const auto hints = HintSets[hint_set];
    std::vector<std::string> keys;
    for (const auto& hint : hints) {
        keys.push_back(ButtonGlyphs::Keys(hint.keys));
    }
    float box_h = pad * 2.f;
    for (std::size_t i = 0; i < hints.size(); ++i) {
        box_h += font->CalcTextSizeA(size, FLT_MAX, text_w, keys[i].c_str()).y +
                 font->CalcTextSizeA(size, FLT_MAX, text_w, hints[i].action).y + size * .5f;
    }
    box_h -= size * .5f;
    const float x = beside ? x1 + gap : width - gap - box_w;
    float y = std::min(y1, height) - gap - box_h;
    // over the panel (fitted to the window, or a narrow window): above its bottom bar (the touch screen's last
    // 30 of its 240 lines), so the box is not over the buttons there
    const float y0 = static_cast<float>(P::panel_y0.load());
    if (!beside && x < x1 && y1 > y0) {
        y = std::min(y, y0 + (y1 - y0) * (210.f / 240.f) - gap - box_h);
    }

    auto* draw = ImGui::GetForegroundDrawList();
    draw->AddRectFilled({x, y}, {x + box_w, y + box_h}, Color(Backdrop, hint_alpha),
                        size * .3f);
    draw->AddRectFilled({x, y + size * .4f}, {x + size * .12f, y + box_h - size * .4f},
                        Color(Red, hint_alpha));
    float line_y = y + pad;
    for (std::size_t i = 0; i < hints.size(); ++i) {
        draw->AddText(font, size, {x + pad, line_y}, Color(Yellow, hint_alpha),
                      keys[i].c_str(), nullptr, text_w);
        line_y += font->CalcTextSizeA(size, FLT_MAX, text_w, keys[i].c_str()).y;
        draw->AddText(font, size, {x + pad, line_y}, Color(White, hint_alpha),
                      hints[i].action, nullptr, text_w);
        line_y += font->CalcTextSizeA(size, FLT_MAX, text_w, hints[i].action).y + size * .5f;
    }
}

// What the online session is doing, over the game: the room's code while a friend is awaited, the game on its way, the
// other player late, why it ended (for some seconds); else a player in a bubble, and how he comes back (the bubble itself
// is not drawn). Not under the menu, whose page says it.
void Overlay::DrawCoopState(float width, bool menu) {
    static int last = NET_OFF;
    static double ended = -100.0;
    static std::string why;
    CoopNetStatus net;
    coop_net_status(&net);
    if (net.phase == NET_OFF && last != NET_OFF) {
        ended = Now();
        why = net.text;
    }
    last = net.phase;
    if (menu) return;
    std::string text;
    if (net.phase == NET_WAITING && net.code[0]) text = std::string("Room code  ") + net.code;
    else if (net.phase == NET_SENDING && net.progress > 0.f && net.progress < 1.f)
        text = (net.host ? "Sending the game  " : "Receiving the game  ") + std::to_string(static_cast<int>(net.progress * 100.f)) + "%";
    else if (net.phase != NET_OFF && net.phase != NET_PLAYING) text = net.text;
    else if (net.phase == NET_PLAYING && net.stalled > .6f) text = "Waiting for the other player...";
    else if (net.phase == NET_OFF && !why.empty() && Now() - ended < 7.0) text = why;
    for (int p = 0; p < 2 && text.empty(); ++p) {
        const char* name = "";
        const int bubble = nl_coop_bubble(p, &name);
        if (bubble == 2) text = std::string(name) + ": press jump to come back";
        else if (bubble == 1) text = std::string(name) + " is in a bubble";
    }
    if (text.empty()) return;
    Plate(ImGui::GetForegroundDrawList(), width * .5f, (GetPlayerSettings().show_fps ? 38.f : 10.f) * Look::k, Look::Bold, 20.f * Look::k, text.c_str(), .85f);
}

/// At the top; while the menu shows, at the bottom left, where nothing is under it (the top is the tabs')
void Overlay::DrawFps(float width, float height, bool menu) {
    char label[32];
    std::snprintf(label, sizeof(label), "%.0f FPS", fps);
    Plate(ImGui::GetForegroundDrawList(), menu ? 72.f * Look::k : width * .5f, menu ? height - 36.f * Look::k : 8.f * Look::k,
          Look::SemiBold, 14.f * Look::k, label, .7f);
}

/// The page's rows as they are now, for a finger on them (OnPage, TouchScroll; the step is ImGui's own, UpdateMouseWheel)
void Overlay::TouchPage() {
    const ImRect& r = ImGui::GetCurrentWindow()->InnerRect;
    const float at[4] = {r.Min.x, r.Min.y, r.Max.x, r.Max.y};
    for (int i = 0; i < 4; ++i) page_rect[i].store(at[i], std::memory_order_relaxed);
    touch_slop.store(ImGui::GetFontSize() * .45f, std::memory_order_relaxed);
    scroll_step = std::max(1.f, std::trunc(std::min(5.f * ImGui::GetFontSize(), r.GetHeight() * .67f)));
}

/// The menu: the settings over the game (menu_settings.cpp), or the launcher's start screen (menu_start.cpp), from which
/// they open too.
void Overlay::DrawMenu(bool appearing) {
    // Snapshots edited by the pages; changes are published or queued below.
    Edit m;
    {
        std::scoped_lock lock{mutex};
        m.player = player;
        m.emulator = emulator;
        m.controls = controls;
        m.launcher = launcher;
    }
    const PlayerSettings before = m.player;
    for (auto& edge : page_rect) edge.store(0.f, std::memory_order_relaxed);   // (until a page says where it is: TouchPage)

    static Screen shown = Screen::Settings;
    if (!m.launcher.active) screen = Screen::Settings;
    else if (appearing) screen = Screen::Start;
    const bool fresh = appearing || shown != screen;
    shown = screen;
    bool close = false;
    if (screen == Screen::Settings) close = !DrawSettings(m, fresh);
    else DrawStart(m, fresh);

    {
        std::scoped_lock lock{mutex};
        player = m.player;
        emulator = m.emulator;
    }
    if (m.player_changed) {
        const PlayerSettings& p = m.player;
        PlayerChanged(p.widescreen != before.widescreen || p.ultrawide != before.ultrawide || p.fill_16_10 != before.fill_16_10 ||
                      p.aspect_4_3 != before.aspect_4_3 ||
                      p.panel_scale != before.panel_scale || p.fit_pause != before.fit_pause);
        if (p.frame_rate != before.frame_rate) {
            Act(OverlayAction::Kind::FrameRate);
        }
    }
    if (m.emulator_changed) {
        EmulatorChanged();
    }

    // The focus shown from the start, so Enter, Space or the pad's button works on the focused button at once
    // (ImGui hides it until a direction is pressed, and ignores activation while it is hidden).
    if (fresh) {
        ImGui::SetNavCursorVisible(true);
    }
    if (close && m.launcher.active) {   // back to the start screen; what was changed is kept (SetVisible does it in the game)
        screen = Screen::Start;
        Act(OverlayAction::Kind::Player);
    } else if (close) {
        SetVisible(false);
    }
}

Overlay& GetOverlay() {
    static Overlay overlay;
    return overlay;
}

} // namespace NL
