// 3DNewLand: the HUD of Super Mario 3D World, from the player's own copy of that game. world_files.cpp copies the few files
// it needs (the fonts, which hold the HUD's faces, coins and stars too, and the counters' layouts with their colors) into the
// user folder; world_hud.cpp draws with them. None of that game's files are in 3DNewLand.
#pragma once
#include <atomic>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace NlWorld {

using Bytes = std::vector<std::uint8_t>;

/// Whose picture a part of the HUD has. The two versions of the game have the same HUD; the Switch's pictures are larger.
enum Source : int { Land = 0, Switch = 1, WiiU = 2, Sources = 3 };

/// The folder in the user folder with a version's files (user/nl/3d-world/switch, .../wiiu)
std::filesystem::path Folder(const std::filesystem::path& user_nl, int source);
/// Whether that version's files are there
bool Have(const std::filesystem::path& user_nl, int source);
/// Takes them away again
void Remove(const std::filesystem::path& user_nl, int source);

struct Result {
    int source = Land;      ///< The version the files are from; Land when it failed
    std::string error;      ///< Why it failed, for the player; empty when canceled
};
/// Unpacks an archive (.7z, .zip) into a folder, only what matches the patterns; false when the system can't. Its files are
/// looked at whatever it answers.
using Unpack = std::function<bool(const std::filesystem::path& archive, const std::filesystem::path& to)>;
/// Copies the files from the player's copy: a folder with the game's files anywhere in it (the Switch's romfs, the Wii U's
/// content), a .wua, or a .7z or .zip with either in it.
Result Import(const std::filesystem::path& chosen, const std::filesystem::path& user_nl, const Unpack& unpack,
              const std::atomic<bool>& cancel);

/// A Yaz0 file unpacked (the bytes as they are when it isn't one); empty when damaged
Bytes Yaz0(const Bytes& in);
/// The files of a SARC or NARC archive: name and where they are in it (begin, size)
struct Entry { std::string name; std::size_t at, size; };
std::vector<Entry> Archive(const Bytes& in);
/// A whole file; empty when it can't be read
Bytes ReadFile(const std::filesystem::path& path);

}  // namespace NlWorld
