// Where the player is, for the log: "[state] place: World 1-3" on each change, from the game's own data in its memory (so
// right after a save state too). The bug reports say where a session was last (launcher.cpp Summarize).
// (3DNewLand's discord.cpp, without its Discord Rich Presence: 3DSwitchLand has no Discord code.)
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <string>
#include <utility>
#include "dump.h"
#include "nl.h"
#include "cpu.h"
extern "C" {
#include "kernel.h"
}

namespace {

// The worlds' courses in the game's order (its ObjectData/GameSystemDataTable.szs, CourseList.byml): eight a world, each by
// its kind there: a number (the "Normal" ones, counted as the game counts them), C a castle, A an airship, B Bowser's
// castle, k the last special course, m a Mystery Box, t a Toad House, p the warp pipe, - none. The ninth is World 8's
// second part (World 8-6 and its castle), the rest are Special 1 to 8.
constexpr const char* Worlds[] = {
    "p12m34tC", "p12m34tA", "p12t345A", "p1m2345A", "p1234t5C", "p123m45A", "p12t345A", "p12345-B", "p--6---B",
    "p12t34mC", "p123t45A", "p123m45A", "p123t45A", "p123m45C", "p123t45A", "p123m45C", "k123t45B",
};
constexpr int WorldCount = static_cast<int>(std::size(Worlds));

std::string WorldName(int world) {
    return world < 9 ? "World " + std::to_string(std::min(world, 7) + 1) : "Special " + std::to_string(world - 8);
}

std::string CourseName(int world, int course) {
    const std::string name = WorldName(world);
    switch (const char kind = Worlds[world][course]) {
    case 'C': return name + "-Castle";
    case 'A': return name + "-Airship";
    case 'B': return name + "-Bowser";
    case 'k': return name + "-Crown";
    case 'm': return name + " Mystery Box";
    case 't': return name + " Toad House";
    case 'p': case '-': return "the " + name + " map";
    default: return name + "-" + kind;
    }
}

// ---- where the player is, from the game's memory (the North American game's addresses, the running release's: release.h) ----
// The game's data (its getter: 0x25BB58's first two calls): +0x8 -> +0x148 the place chosen (+0x4 the world, +0x8 the
// course on its map, from 0), +0x24 the course (+0x20 its stage's name, +0x24 its number: world x 8 + course; -1 on a
// world map). The two objects' virtual tables say that they are what they should be.
bool Valid(uint32_t address) { return address >= 0x00100000 && !(address & 3) && k_region_state(address) != 0; }
uint32_t At(uint32_t object, uint32_t offset) { return Valid(object) && Valid(object + offset) ? rd32(object + offset) : 0; }

// "World 1-3", "the World 1 map", "the title screen"; "" not known (the game still starting)
std::string ReadPlace() {
    static GameAddrOnce System{0x3E23C4}, DataVtable{0x3C47A8}, ChosenVtable{0x3D059C};
    const uint32_t data = At(At(At(At(At(System, 0), 0x14), 0x1C), 0x90), 0x1B0);
    if (At(data, 0) != DataVtable) return {};
    // (the Korean and Taiwanese games' object is a word longer before it)
    const uint32_t chosen = At(At(data, 8), g_release == NL_KOREA || g_release == NL_TAIWAN ? 0x14C : 0x148), course = At(data, 0x24);
    if (At(chosen, 0) != ChosenVtable || !Valid(course + 0x24)) return {};

    char scene[64];   // the stage read last: the opening and the ending play with the map's or the last course's data
    nl_scene_name(scene, sizeof scene);
    const auto is = [](const char* text, const char* start) { return !std::strncmp(text, start, std::strlen(start)); };
    if (is(scene, "DemoOpening")) return "the opening";
    if (is(scene, "DemoBeforeEnding") || is(scene, "DemoEndRoll") || is(scene, "DemoLastLetter")) return "the ending";

    const uint32_t stage = At(course, 0x20);
    char name[16]{};
    if (stage >= 0x00100000 && k_region_state(stage) && k_region_state(stage + sizeof name))
        for (std::size_t i = 0; i + 1 < sizeof name && (name[i] = static_cast<char>(rd8(stage + i))); ++i) {}
    if (is(name, "Title")) return "the title screen";

    const int number = static_cast<int>(At(course, 0x24)), world = static_cast<int>(At(chosen, 4));
    if (number >= 0 && number < WorldCount * 8) return CourseName(number / 8, number % 8);
    if (number == -1 && world >= 0 && world < WorldCount) return "the " + WorldName(world) + " map";
    return {};
}

} // namespace

extern "C" void nl_place_tick(void) {
    static std::string told;
    std::string place = ReadPlace();
    if (place.empty() || place == told) return;
    told = std::move(place);
    std::fprintf(stderr, "[state] place: %s\n", told.c_str());
}
