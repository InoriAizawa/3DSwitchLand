// 3DNewLand: parts of the HUD drawn as in Super Mario 3D World, from the player's own copy of it (world_files.h).
//
// All of Super Mario 3D Land's HUD and menus is written with a few fonts, whose characters are its letters and digits, and also
// the coin, the clock, the Star Medals and Mario's and Luigi's faces. 3D World has the same fonts, larger, with its own
// pictures. For each sheet of 3D Land's fonts (found by what is in it, as a texture pack's textures are) a larger one is made
// here with 3D World's characters in the places of 3D Land's, at their size, so everything stays where the game puts it. What
// 3D World lacks (the 3DS's buttons) stays the game's own, or a texture pack's.
#pragma once
#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>
#include <vector>

#include "world_files.h"

namespace NlHud {

enum Part : int { Text, Counters, Medals, Faces, Parts };

/// Reads a file of the running game (its path in the RomFS); empty when there is none
using GameFile = std::function<NlWorld::Bytes(const std::string& path)>;

/// Reads the fonts of both games, on a thread of its own; nothing without 3D World's files. Once, before the game draws.
void Start(const std::filesystem::path& user_nl, GameFile game);
/// The menu's words in that game's lettering (nl/menu_look.h), read on a thread of its own when the Switch version's files
/// are there (the Wii U version's Mario font lacks a third of the letters); without them, Inter's again
void LoadMenuLetters(const std::filesystem::path& user_nl);
/// 3D World's files are there (Find is worth asking)
bool Active();
bool Have(int source);

/// Whose picture a part has (NlWorld::Source): Presentation::hud_from, or for a version that isn't there the other, else the
/// game's own
int Chosen(int part);
/// Another number with each change of a choice, and once the fonts are read: the textures are to be looked up again
unsigned Version();

/// A texture the game draws with: the key of what stands in for it, or 0. pending: the fonts are still being read.
std::uint64_t Find(const std::uint8_t* level0, std::uint32_t w, std::uint32_t h, int format, std::uint64_t content, bool* pending);
bool Ours(std::uint64_t key);

struct Picture {
    std::uint32_t w = 0, h = 0;
    std::vector<std::uint8_t> rgba;   ///< Rows in the order of the texture's data
};
/// The game's own texture a key stands in for (to look for a texture pack's); false when unknown
bool Original(std::uint64_t key, std::uint32_t* w, std::uint32_t* h, int* format, NlWorld::Bytes* level0);
/// Makes a key's picture. pack: a texture pack's for the same texture, which what isn't 3D World's is taken from (or null).
bool Make(std::uint64_t key, const Picture* pack, Picture* out);

}  // namespace NlHud
