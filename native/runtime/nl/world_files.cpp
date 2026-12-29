// 3DNewLand: reads the player's copy of Super Mario 3D World (world_files.h): the extracted files of the Switch or the Wii U
// version, or the Wii U version as a .wua (Cemu's archive format: 64 KB blocks packed with zstd and a tree of names).
#include "world_files.h"

#include <algorithm>
#include <cstring>
#include <deque>
#include <fstream>
#include <map>
#include <memory>
#include <system_error>
#include <zstd.h>

namespace NlWorld {

namespace fs = std::filesystem;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

namespace {

u16 Be16(const u8* p) { return static_cast<u16>(p[0] << 8 | p[1]); }
u32 Be32(const u8* p) { return static_cast<u32>(p[0]) << 24 | static_cast<u32>(p[1]) << 16 | static_cast<u32>(p[2]) << 8 | p[3]; }
u64 Be64(const u8* p) { return static_cast<u64>(Be32(p)) << 32 | Be32(p + 4); }

std::string Utf8(const fs::path& p) {
    const auto s = p.u8string();
    return {s.begin(), s.end()};
}
std::string Lower(std::string s) {
    for (char& c : s) if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32);
    return s;
}

/// Where a game's files are read from: a folder, or an archive's folder
class Files {
public:
    virtual ~Files() = default;
    virtual bool Has(const std::string& path) = 0;
    virtual Bytes Read(const std::string& path) = 0;
};

class FolderFiles : public Files {
public:
    explicit FolderFiles(fs::path r) : root(std::move(r)) {}
    bool Has(const std::string& path) override {
        std::error_code e;
        return fs::is_regular_file(root / path, e);
    }
    Bytes Read(const std::string& path) override { return ReadFile(root / path); }

private:
    fs::path root;
};

/// A .wua. Its folders are titles (<title id>_v<version>): the game, and maybe an update, whose files go first.
class WuaFiles : public Files {
public:
    static constexpr std::size_t Block = 65536;

    bool Open(const fs::path& path) {
        f.open(path, std::ios::binary);
        if (!f) return false;
        f.seekg(0, std::ios::end);
        whole = static_cast<u64>(f.tellg());
        if (whole < 144) return false;
        u8 foot[144];
        if (!At(whole - 144, foot, sizeof foot) || Be32(foot + 140) != 0x169F52D6 || Be32(foot + 136) != 0x61BF3A01 || Be64(foot + 128) != whole) return false;
        const auto part = [&](int i, Bytes& out) {
            const u64 at = Be64(foot + 16 * i), n = Be64(foot + 16 * i + 8);
            if (at > whole || n > whole - at || n > (1u << 28)) return false;
            out.resize(static_cast<std::size_t>(n));
            return At(at, out.data(), out.size());
        };
        data = Be64(foot);
        Bytes tree;
        if (!part(1, records) || !part(2, names) || !part(3, tree)) return false;
        Walk(tree, 0, "", 0);
        // the titles with the game's HUD in them, the newest version first
        for (const auto& [name, place] : files) {
            const auto at = name.find("/content/");
            if (at == std::string::npos) continue;
            const std::string title = name.substr(0, at + 9);
            if (std::find(titles.begin(), titles.end(), title) == titles.end()) titles.push_back(title);
        }
        const auto version = [](const std::string& t) {
            const auto v = t.rfind("_v");
            return v == std::string::npos ? 0ul : std::strtoul(t.c_str() + v + 2, nullptr, 10);
        };
        std::stable_sort(titles.begin(), titles.end(), [&](const auto& a, const auto& b) { return version(a) > version(b); });
        return true;
    }
    bool Has(const std::string& path) override { return Find(path) != nullptr; }
    Bytes Read(const std::string& path) override {
        const auto* place = Find(path);
        if (!place || place->second > (1u << 28)) return {};
        Bytes out;
        out.reserve(static_cast<std::size_t>(place->second));
        u64 at = place->first;
        while (out.size() < place->second) {
            if (!Load(at / Block)) return {};
            const std::size_t from = static_cast<std::size_t>(at % Block);
            if (from >= block.size()) return {};
            const std::size_t n = std::min(block.size() - from, static_cast<std::size_t>(place->second) - out.size());
            out.insert(out.end(), block.begin() + static_cast<std::ptrdiff_t>(from), block.begin() + static_cast<std::ptrdiff_t>(from + n));
            at += n;
        }
        return out;
    }

private:
    bool At(u64 at, u8* out, std::size_t n) {
        f.clear();
        f.seekg(static_cast<std::streamoff>(at));
        return n == 0 || static_cast<bool>(f.read(reinterpret_cast<char*>(out), static_cast<std::streamsize>(n)));
    }
    std::string Name(std::size_t at) const {
        if (at >= names.size()) return {};
        std::size_t n = names[at++];
        if (n & 0x80 && at < names.size()) n = (n & 0x7F) | static_cast<std::size_t>(names[at++]) << 7;
        n = std::min(n, names.size() - at);
        return {reinterpret_cast<const char*>(names.data()) + at, n};
    }
    void Walk(const Bytes& tree, std::size_t node, const std::string& path, int deep) {
        if ((node + 1) * 16 > tree.size() || deep > 32) return;
        const u64 first = Be32(&tree[node * 16 + 4]), count = Be32(&tree[node * 16 + 8]);
        if ((first + count) * 16 > tree.size()) return;
        for (u64 i = first; i < first + count; ++i) {
            const u8* e = &tree[static_cast<std::size_t>(i) * 16];
            const u32 name = Be32(e), low = Be32(e + 4), size = Be32(e + 8), high = Be32(e + 12);
            const std::string here = path + Name(name & 0x7FFFFFFF);
            if (name >> 31) files[here] = {low | static_cast<u64>(high & 0xFFFF) << 32, size | static_cast<u64>(high >> 16) << 32};
            else Walk(tree, static_cast<std::size_t>(i), here + "/", deep + 1);
        }
    }
    const std::pair<u64, u64>* Find(const std::string& path) const {
        for (const auto& t : titles)
            if (const auto it = files.find(t + path); it != files.end()) return &it->second;
        return nullptr;
    }
    bool Load(u64 i) {
        if (i == loaded) return true;
        const std::size_t r = static_cast<std::size_t>(i / 16) * 40;
        if (r + 40 > records.size()) return false;
        u64 at = Be64(&records[r]);
        for (std::size_t k = 0; k < i % 16; ++k) at += Be16(&records[r + 8 + 2 * k]) + 1u;   // (each is one less than it is)
        const std::size_t size = Be16(&records[r + 8 + 2 * static_cast<std::size_t>(i % 16)]) + 1u;
        Bytes packed(size);
        if (!At(data + at, packed.data(), size)) return false;
        loaded = ~u64{0};
        if (size == Block) { block = std::move(packed); loaded = i; return true; }
        block.resize(Block);
        const std::size_t n = ZSTD_decompress(block.data(), Block, packed.data(), size);
        if (ZSTD_isError(n)) return false;
        block.resize(n);
        loaded = i;
        return true;
    }

    std::ifstream f;
    u64 whole = 0, data = 0, loaded = ~u64{0};
    Bytes records, names, block;
    std::map<std::string, std::pair<u64, u64>> files;   // path -> where in the unpacked data, size
    std::vector<std::string> titles;
};

// What is copied: the counters' layouts (their colors), and the fonts of each language that has its own
constexpr const char* Coins = "LayoutData/CounterCoinParts.szs";
constexpr const char* Layouts[] = {"CounterCoinParts", "CounterTimerParts", "CounterGreenStarParts"};
constexpr const char* Languages[] = {"UsEn", "EuEn", "EuRu", "JpJa", "KRko", "TWzh", "CNzh"};
std::string FontPath(const std::string& language) { return "LocalizedData/" + language + "/LayoutData/FontData.szs"; }

/// The folder with the game's files in it: the one chosen, or one up to five further down (a port's own folder, one with
/// romfs or content in it); not found: empty
fs::path FindIn(const fs::path& chosen, const std::atomic<bool>& cancel) {
    std::deque<std::pair<fs::path, int>> todo{{chosen, 0}};
    std::size_t looked = 0;
    while (!todo.empty() && looked++ < 20000 && !cancel) {
        const auto [here, deep] = todo.front();
        todo.pop_front();
        std::error_code e;
        if (fs::is_regular_file(here / Coins, e)) return here;
        if (deep >= 5) continue;
        for (auto it = fs::directory_iterator(here, fs::directory_options::skip_permission_denied, e); !e && it != fs::directory_iterator(); it.increment(e)) {
            std::error_code x;
            if (it->is_directory(x) && !it->is_symlink(x)) todo.emplace_back(it->path(), deep + 1);
        }
    }
    return {};
}

bool Write(const fs::path& path, const Bytes& bytes) {
    std::ofstream out(path, std::ios::binary);
    out.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
    out.close();
    return !out.fail();
}

Result Copy(Files& from, const fs::path& user_nl, const std::atomic<bool>& cancel) {
    std::vector<std::pair<std::string, Bytes>> take;
    for (const char* name : Layouts) {
        Bytes b = from.Read(std::string("LayoutData/") + name + ".szs");
        if (Archive(Yaz0(b)).empty()) return {Land, "Those files of Super Mario 3D World are damaged or not complete."};
        take.emplace_back(std::string(name) + ".szs", std::move(b));
    }
    int source = Land;
    std::size_t fonts = 0;
    for (const char* language : Languages) {
        if (cancel) return {};
        if (!from.Has(FontPath(language))) continue;
        Bytes b = from.Read(FontPath(language));
        if (std::any_of(take.begin(), take.end(), [&](const auto& t) { return t.second == b; })) continue;   // (the same for several)
        const Bytes open = Yaz0(b);
        if (Archive(open).empty()) return {Land, "Those files of Super Mario 3D World are damaged or not complete."};
        source = open[6] == 0xFE ? WiiU : Switch;   // (the archive's byte order)
        take.emplace_back(std::string("font-") + language + ".szs", std::move(b));
        ++fonts;
    }
    if (!fonts) return {Land, "Its fonts are missing there (the LocalizedData folder)."};

    const fs::path to = Folder(user_nl, source);
    fs::path part = to;
    part += ".part";
    std::error_code e;
    fs::remove_all(part, e);
    fs::create_directories(part, e);
    for (const auto& [name, bytes] : take) {
        if (!Write(part / name, bytes)) {
            fs::remove_all(part, e);
            return {Land, "Its files could not be copied to " + Utf8(to) + "."};
        }
    }
    fs::remove_all(to, e);
    fs::rename(part, to, e);
    if (e) return {Land, "Its files could not be copied to " + Utf8(to) + "."};
    return {source, {}};
}

Result ImportWua(const fs::path& path, const fs::path& user_nl, const std::atomic<bool>& cancel) {
    WuaFiles wua;
    if (!wua.Open(path)) return {Land, "That .wua file is damaged or not complete."};
    if (!wua.Has(Coins)) return {Land, "That .wua file is another game, not Super Mario 3D World."};
    return Copy(wua, user_nl, cancel);
}

}  // namespace

fs::path Folder(const fs::path& user_nl, int source) { return user_nl / "3d-world" / (source == WiiU ? "wiiu" : "switch"); }

bool Have(const fs::path& user_nl, int source) {
    std::error_code e;
    return (source == Switch || source == WiiU) && fs::is_regular_file(Folder(user_nl, source) / "CounterCoinParts.szs", e);
}

void Remove(const fs::path& user_nl, int source) {
    std::error_code e;
    if (source == Switch || source == WiiU) fs::remove_all(Folder(user_nl, source), e);
}

Result Import(const fs::path& chosen, const fs::path& user_nl, const Unpack& unpack, const std::atomic<bool>& cancel) {
    std::error_code e;
    if (fs::is_directory(chosen, e)) {
        const fs::path root = FindIn(chosen, cancel);
        if (cancel) return {};
        if (!root.empty()) {
            FolderFiles files(root);
            return Copy(files, user_nl, cancel);
        }
        // (the folder a .wua is in)
        for (auto it = fs::directory_iterator(chosen, e); !e && it != fs::directory_iterator(); it.increment(e))
            if (Lower(Utf8(it->path().extension())) == ".wua") {
                WuaFiles wua;
                if (wua.Open(it->path()) && wua.Has(Coins)) return Copy(wua, user_nl, cancel);
            }
        return {Land, "Super Mario 3D World's files aren't in that folder. Its LayoutData folder has to be in it."};
    }
    if (!fs::is_regular_file(chosen, e)) return {Land, "That file isn't there."};
    const std::string kind = Lower(Utf8(chosen.extension()));
    if (kind == ".wua") return ImportWua(chosen, user_nl, cancel);
    if (kind == ".7z" || kind == ".zip") {
        const fs::path temporary = user_nl / "3d-world" / "unpacked";
        fs::remove_all(temporary, e);
        fs::create_directories(temporary, e);
        const bool ok = unpack && unpack(chosen, temporary);
        Result r;
        if (!cancel) {
            fs::path wua;
            for (auto it = fs::recursive_directory_iterator(temporary, e); !e && it != fs::recursive_directory_iterator(); it.increment(e))
                if (Lower(Utf8(it->path().extension())) == ".wua") { wua = it->path(); break; }
            const fs::path root = wua.empty() ? FindIn(temporary, cancel) : fs::path();
            if (!wua.empty()) {
                r = ImportWua(wua, user_nl, cancel);
            } else if (!root.empty()) {
                FolderFiles files(root);
                r = Copy(files, user_nl, cancel);
            } else {
                r.error = ok ? "Super Mario 3D World's files aren't in that archive."
                             : "That archive could not be unpacked here. Unpack it yourself, then choose the .wua file or the folder.";
            }
        }
        fs::remove_all(temporary, e);
        return r;
    }
    return {Land, "Choose a decrypted copy: a .wua file, or the folder with the game's extracted files."};
}

Bytes ReadFile(const fs::path& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return {};
    f.seekg(0, std::ios::end);
    const auto n = f.tellg();
    if (n <= 0 || n > (1 << 28)) return {};
    Bytes b(static_cast<std::size_t>(n));
    f.seekg(0);
    if (!f.read(reinterpret_cast<char*>(b.data()), n)) return {};
    return b;
}

Bytes Yaz0(const Bytes& in) {
    if (in.size() < 16 || std::memcmp(in.data(), "Yaz0", 4)) return in;
    const std::size_t n = Be32(&in[4]);
    if (n > (1u << 28)) return {};
    Bytes out(n);
    std::size_t p = 16, o = 0;
    while (o < n) {
        if (p >= in.size()) return {};
        const u8 bits = in[p++];
        for (int i = 0; i < 8 && o < n; ++i) {
            if (bits & (0x80 >> i)) {
                if (p >= in.size()) return {};
                out[o++] = in[p++];
                continue;
            }
            if (p + 2 > in.size()) return {};
            const u32 v = Be16(&in[p]);
            p += 2;
            std::size_t length = v >> 12;
            const std::size_t back = (v & 0xFFF) + 1;
            if (length) length += 2;
            else {
                if (p >= in.size()) return {};
                length = in[p++] + 18u;
            }
            if (back > o) return {};
            for (; length && o < n; --length, ++o) out[o] = out[o - back];
        }
    }
    return out;
}

std::vector<Entry> Archive(const Bytes& in) {
    std::vector<Entry> out;
    if (in.size() < 0x20) return out;
    const bool big = in[6] == 0xFE && !std::memcmp(in.data(), "SARC", 4);
    const auto r16 = [&](std::size_t p) -> u32 { return p + 2 > in.size() ? 0 : big ? Be16(&in[p]) : static_cast<u32>(in[p] | in[p + 1] << 8); };
    const auto r32 = [&](std::size_t p) -> u32 {
        return p + 4 > in.size() ? 0 : big ? Be32(&in[p]) : static_cast<u32>(in[p]) | static_cast<u32>(in[p + 1]) << 8 | static_cast<u32>(in[p + 2]) << 16 | static_cast<u32>(in[p + 3]) << 24;
    };
    const auto add = [&](std::string name, std::size_t begin, std::size_t end) {
        if (begin <= end && end <= in.size()) out.push_back({std::move(name), begin, end - begin});
    };
    if (!std::memcmp(in.data(), "SARC", 4)) {
        const std::size_t head = r16(4), data = r32(0xC), count = r16(head + 6), names = head + 12 + 16 * count + 8;
        for (std::size_t i = 0; i < count; ++i) {
            const std::size_t e = head + 12 + 16 * i;
            std::string name;
            for (std::size_t p = names + (r32(e + 4) & 0xFFFFFF) * 4; p < in.size() && in[p]; ++p) name += static_cast<char>(in[p]);
            add(std::move(name), data + r32(e + 8), data + r32(e + 12));
        }
    } else if (!std::memcmp(in.data(), "NARC", 4)) {
        const std::size_t head = r16(0xC), table = r32(head + 4), count = r16(head + 8), tree = head + table, base = tree + r32(tree + 4) + 8;
        std::vector<std::string> names(count);
        const std::function<void(u32, const std::string&, int)> walk = [&](u32 folder, const std::string& path, int deep) {
            if (deep > 16) return;
            const std::size_t at = tree + 8 + 8 * (folder & 0xFFF);
            std::size_t file = r16(at + 4), p = tree + 8 + r32(at);
            while (p < in.size() && in[p]) {
                const std::size_t n = in[p] & 127;
                const bool sub = in[p] & 128;
                if (p + 1 + n > in.size()) return;
                const std::string name(reinterpret_cast<const char*>(&in[p + 1]), n);
                p += 1 + n;
                if (sub) { walk(r16(p), path + name + "/", deep + 1); p += 2; }
                else if (file < count) names[file++] = path + name;
            }
        };
        walk(0xF000, "", 0);
        for (std::size_t i = 0; i < count; ++i) add(names[i], base + r32(head + 12 + 8 * i), base + r32(head + 16 + 8 * i));
    }
    return out;
}

}  // namespace NlWorld
