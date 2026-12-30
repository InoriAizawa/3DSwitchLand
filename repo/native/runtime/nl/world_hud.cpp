// 3DNewLand: Super Mario 3D World's letters, digits, coin, clock, stars and faces in the places of Super Mario 3D Land's
// (world_hud.h). Formats: CFNT (the 3DS's fonts), FFNT (the Wii U's, big-endian, sheets in GX2's tile order; the Switch's,
// little-endian, sheets in a BNTX), and the few fields of the counters' layouts (BFLYT) that hold their colors.
#include "world_hud.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <memory>
#include <mutex>
#include <thread>
#include <unordered_map>

#include "common/cityhash.h"
#include "nl/menu_look.h"
#include "nl/presentation.h"

namespace NlHud {

namespace {

using NlWorld::Bytes;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

constexpr int Scale = 8;   // the new sheets' size: a character of the HUD is about 30 pixels high of the 3DS's 240

struct Reader {
    const u8* d = nullptr;
    std::size_t n = 0;
    bool big = false;
    u32 r8(std::size_t p) const { return p < n ? d[p] : 0; }
    u32 r16(std::size_t p) const { return p + 2 > n ? 0 : big ? static_cast<u32>(d[p] << 8 | d[p + 1]) : static_cast<u32>(d[p] | d[p + 1] << 8); }
    u32 r32(std::size_t p) const { return big ? r16(p) << 16 | r16(p + 2) : r16(p) | r16(p + 2) << 16; }
    u64 r64(std::size_t p) const { return big ? static_cast<u64>(r32(p)) << 32 | r32(p + 4) : r32(p) | static_cast<u64>(r32(p + 4)) << 32; }
    bool is(std::size_t p, const char* magic) const { return p + 4 <= n && !std::memcmp(d + p, magic, 4); }
};

// ---- a character's picture ----
// Two tones (a letter with its outline): how much of a pixel is covered, and how much of that is the letter and not the
// outline. Or colors.
struct Glyph {
    int w = 0, h = 0;
    bool colors = false;
    bool outline = false;          // two tones; else it is the letter alone
    std::vector<float> a, l, rgb;  // rgb: with colors, multiplied by a
};
struct Box { float x0 = 0, y0 = 0, x1 = 0, y1 = 0; bool any = false; float w() const { return x1 - x0; } float h() const { return y1 - y0; } };

// The part of a picture that something is in, to a fraction of a pixel (the edge pixels' coverage)
Box Bounds(const std::vector<float>& a, int w, int h) {
    Box b;
    std::vector<float> col(static_cast<std::size_t>(w), 0.f), row(static_cast<std::size_t>(h), 0.f);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const float v = a[static_cast<std::size_t>(y * w + x)];
            col[static_cast<std::size_t>(x)] = std::max(col[static_cast<std::size_t>(x)], v);
            row[static_cast<std::size_t>(y)] = std::max(row[static_cast<std::size_t>(y)], v);
        }
    const auto edges = [](const std::vector<float>& v, float& from, float& to) {
        int i = 0, j = static_cast<int>(v.size()) - 1;
        while (i <= j && v[static_cast<std::size_t>(i)] < .08f) ++i;
        while (j >= i && v[static_cast<std::size_t>(j)] < .08f) --j;
        if (i > j) return false;
        from = static_cast<float>(i) + 1.f - std::min(1.f, v[static_cast<std::size_t>(i)]);
        to = static_cast<float>(j) + std::min(1.f, v[static_cast<std::size_t>(j)]);
        if (to <= from) { from = static_cast<float>(i); to = static_cast<float>(j) + 1.f; }
        return true;
    };
    b.any = w > 0 && h > 0 && edges(col, b.x0, b.x1) && edges(row, b.y0, b.y1);
    return b;
}

// ---- colors ----
float Unit(float v) { return std::clamp(v, 0.f, 1.f); }
u8 Byte(float v) { return static_cast<u8>(std::lround(Unit(v) * 255.f)); }
// 3D World works in linear light: its layouts' colors, and the Wii U's pictures, are made sRGB as the screen is written
float Shown(float v) { return v <= .0031308f ? v * 12.92f : 1.055f * std::pow(v, 1.f / 2.4f) - .055f; }

// ---- the sheets' pixels ----
// One BC4 block: 16 values
void Bc4(const u8* p, u8* out) {
    int v[8] = {p[0], p[1]};
    if (v[0] > v[1]) for (int i = 1; i < 7; ++i) v[i + 1] = ((7 - i) * v[0] + i * v[1]) / 7;
    else { for (int i = 1; i < 5; ++i) v[i + 1] = ((5 - i) * v[0] + i * v[1]) / 5; v[6] = 0; v[7] = 255; }
    u64 bits = 0;
    for (int i = 0; i < 6; ++i) bits |= static_cast<u64>(p[2 + i]) << (8 * i);
    for (int i = 0; i < 16; ++i) out[i] = static_cast<u8>(v[bits >> (3 * i) & 7]);
}

// The Wii U's order (GX2, 2D tiles, thin, no swizzle; the sheets are an array's slices, whose banks turn with each):
// where a block of `size` bytes is
std::size_t Gx2Place(u32 x, u32 y, u32 size, u32 pitch, u32 slice) {
    static constexpr u8 order32[] = {0, 1, 3, 2, 4, 5}, order64[] = {0, 3, 1, 2, 4, 5};
    const u8* order = size == 8 ? order64 : order32;
    std::size_t n = 0;
    for (int i = 0; i < 6; ++i) n |= static_cast<std::size_t>((order[i] < 3 ? x >> order[i] : y >> (order[i] - 3)) & 1) << i;
    n *= size;
    const std::size_t pipe = (x >> 3 ^ y >> 3) & 1, bank = (((x >> 3 ^ y >> 5) & 1) | ((x >> 4 ^ y >> 4) & 1) << 1) ^ (slice & 3);
    n += static_cast<std::size_t>(x / 32 + pitch / 32 * (y / 16)) * (32 * 16 * size) >> 3;
    return bank << 9 | pipe << 8 | (n & 255) | (n & ~std::size_t{255}) << 3;
}
// The Switch's (block-linear)
std::size_t NxPlace(u32 x, u32 y, u32 size, u32 pitch, u32 block) {   // pitch: 64-byte columns; block: rows of 8 lines
    const u32 xb = x * size;
    return std::size_t{y / (8 * block)} * pitch * 512 * block + std::size_t{xb / 64} * 512 * block + std::size_t{y % (8 * block) / 8} * 512 +
           (xb % 64 / 32) * 256 + (y % 8 / 2) * 64 + (xb % 32 / 16) * 32 + (y % 2) * 16 + xb % 16;
}

// ---- a font ----
class Font {
public:
    bool land = false;         // 3D Land's (CFNT)
    bool outline = false;
    int cw = 0, ch = 0, cols = 0, rows = 0, sw = 0, sh = 0, format = 0;
    u32 sheets = 0, sheet_size = 0;
    std::map<u32, u32> glyphs;   // character -> its place in the sheets

    bool Open(Bytes bytes) {
        d = std::move(bytes);
        r = {d.data(), d.size(), d.size() > 6 && d[4] == 0xFE};
        land = r.is(0, "CFNT");
        if (!land && !r.is(0, "FFNT")) return false;
        std::size_t finf = 0;
        for (std::size_t p = 0x10; p < 0x40 && !finf; p += 4) if (r.is(p, "FINF")) finf = p;
        if (!finf) return false;
        const std::size_t links = finf + (land ? 0x10 : 0x14), t = r.r32(links) - 8;
        if (!r.is(t, "TGLP")) return false;
        cw = static_cast<int>(r.r8(t + 8));
        ch = static_cast<int>(r.r8(t + 9));
        sheet_size = r.r32(t + 12);
        sheets = land ? r.r16(t + 16) : r.r8(t + 10);
        format = static_cast<int>(r.r16(t + 18));
        cols = static_cast<int>(r.r16(t + 20));
        rows = static_cast<int>(r.r16(t + 22));
        sw = static_cast<int>(r.r16(t + 24));
        sh = static_cast<int>(r.r16(t + 26));
        data = r.r32(t + 28);
        if (!cw || !ch || !cols || !rows || !sw || !sh || !sheets || sw > 4096 || sh > 4096 || sw % 8 || sh % 8) return false;
        if (cols * (cw + 1) + 1 > sw + 1 || rows * (ch + 1) + 1 > sh + 1) return false;
        if (land) {
            const int bits = format == 11 ? 4 : format == 4 ? 16 : format == 8 || format == 9 ? 8 : 0;
            if (!bits || sheet_size < static_cast<u32>(sw * sh * bits / 8) || data + std::size_t{sheet_size} * sheets > d.size()) return false;
            sheet_size = static_cast<u32>(sw * sh * bits / 8);
            outline = format == 9;
        } else {
            outline = r.r8(finf + 8) == 2;
            size = format == 12 ? 8 : format == 0 || format == 14 ? 4 : 0;   // (BC4; RGBA8, 14 on the Switch)
            if (!size) return false;
            edge = size == 8 ? 4 : 1;
            if (!r.big) {
                const std::size_t x = data;
                std::size_t brti = 0;
                for (std::size_t p = x; p + 4 <= d.size() && p < x + 0x1000 && !brti; p += 4) if (r.is(p, "BRTI")) brti = p;
                if (!r.is(x, "BNTX") || !brti) return false;
                block = 1u << (r.r32(brti + 0x34) & 7);
                sheet_size = r.r32(brti + 0x50) / sheets;
                data = x + static_cast<std::size_t>(r.r64(x + static_cast<std::size_t>(r.r64(brti + 0x70))));
            }
        }
        widths = r.r32(links + 4);
        ReadMap(r.r32(links + 8));
        decoded.resize(sheets);
        return !glyphs.empty();
    }

    /// How much of a character's cell is drawn, from its left (3D Land's)
    int Width(u32 index) const {
        for (std::size_t next = widths, guard = 0; next && guard < 256; ++guard) {
            const std::size_t c = next - 8;
            if (!r.is(c, "CWDH")) break;
            const u32 lo = r.r16(c + 8), hi = r.r16(c + 10);
            if (index >= lo && index <= hi) return std::clamp(static_cast<int>(r.r8(c + 16 + 3 * std::size_t{index - lo} + 1)), 1, cw);
            next = r.r32(c + 12);
        }
        return cw;
    }

    /// How far in a character is drawn, how much of its cell is, and how far on the next one starts
    void Spacing(u32 index, int& left, int& width, int& advance) const {
        left = 0, width = cw, advance = cw;
        for (std::size_t next = widths, guard = 0; next && guard < 256; ++guard) {
            const std::size_t c = next - 8;
            if (!r.is(c, "CWDH")) return;
            const u32 lo = r.r16(c + 8), hi = r.r16(c + 10);
            if (index >= lo && index <= hi) {
                const std::size_t p = c + 16 + 3 * std::size_t{index - lo};
                left = static_cast<std::int8_t>(r.r8(p));
                width = std::clamp(static_cast<int>(r.r8(p + 1)), 0, cw);
                advance = static_cast<int>(r.r8(p + 2));
                return;
            }
            next = r.r32(c + 12);
        }
    }

    const u8* SheetData(u32 i) const { return d.data() + data + std::size_t{sheet_size} * i; }

    /// Where a character's cell is: its sheet and its corner there
    bool Cell(u32 index, u32& sheet, int& x, int& y) const {
        const u32 per = static_cast<u32>(cols * rows), c = index % per;
        sheet = index / per;
        x = static_cast<int>(c) % cols * (cw + 1) + 1;
        y = static_cast<int>(c) / cols * (ch + 1) + 1;
        return sheet < sheets && x + cw <= sw && y + ch <= sh;
    }

    /// 3D World's character, or nothing
    std::shared_ptr<Glyph> Get(u32 code) {
        const auto it = glyphs.find(code);
        u32 sheet;
        int x0, y0;
        if (land || it == glyphs.end() || !Cell(it->second, sheet, x0, y0)) return nullptr;
        if (const auto got = made.find(code); got != made.end()) return got->second;
        const Bytes& px = Decoded(sheet);
        auto g = std::make_shared<Glyph>();
        g->w = cw;
        g->h = ch;
        g->colors = size == 4;
        g->outline = outline;
        const std::size_t n = static_cast<std::size_t>(cw * ch);
        g->a.resize(n);
        if (g->colors) g->rgb.resize(n * 3);
        else g->l.resize(n);
        for (int y = 0; y < ch; ++y)
            for (int x = 0; x < cw; ++x) {
                const std::size_t i = static_cast<std::size_t>(y * cw + x), p = static_cast<std::size_t>((y0 + y) * sw + x0 + x);
                if (g->colors) {
                    g->a[i] = static_cast<float>(px[p * 4 + 3]) / 255.f;
                    for (std::size_t c = 0; c < 3; ++c) g->rgb[i * 3 + c] = static_cast<float>(px[p * 4 + c]) / 255.f * g->a[i];
                } else {   // one channel: with an outline its lower half is that, and the upper half the letter over it
                    const float v = static_cast<float>(px[p]) / 255.f;
                    g->a[i] = outline ? std::min(1.f, v * 2.f) : v;
                    g->l[i] = outline ? std::max(0.f, v * 2.f - 1.f) : 1.f;
                }
            }
        if (!Bounds(g->a, g->w, g->h).any) g = nullptr;   // (a space)
        made[code] = g;
        return g;
    }

private:
    void ReadMap(std::size_t next) {
        const bool wide = !land && !r.big;   // (the Switch's have 32-bit characters)
        for (int guard = 0; next && guard < 256; ++guard) {
            const std::size_t c = next - 8;
            if (!r.is(c, "CMAP")) return;
            const u32 lo = wide ? r.r32(c + 8) : r.r16(c + 8), hi = wide ? r.r32(c + 12) : r.r16(c + 10);
            std::size_t p = c + (wide ? 16 : 12);
            const u32 method = r.r16(p);
            next = r.r32(p + 4);
            p += 8;
            const auto put = [&](u32 code, u32 g) { if (g != 0xFFFF) glyphs.emplace(code, g); };
            if (method == 0) { for (u32 k = lo; k <= hi && k - lo < 0x10000; ++k) put(k, r.r16(p) + k - lo); }
            else if (method == 1) { for (u32 k = lo; k <= hi && k - lo < 0x10000; ++k) put(k, r.r16(p + 2 * std::size_t{k - lo})); }
            else if (method == 2) {
                const u32 count = r.r16(p);
                for (u32 k = 0; k < count; ++k) {
                    if (wide) put(r.r32(p + 4 + 8 * std::size_t{k}), r.r16(p + 8 + 8 * std::size_t{k}));
                    else put(r.r16(p + 2 + 4 * std::size_t{k}), r.r16(p + 4 + 4 * std::size_t{k}));
                }
            }
        }
    }

    // A sheet of 3D World's, its rows from the top (they are stored from the bottom)
    const Bytes& Decoded(u32 sheet) {
        Bytes& out = decoded[sheet];
        if (!out.empty()) return out;
        const int channels = size == 4 ? 4 : 1;
        out.assign(static_cast<std::size_t>(sw * sh * channels), 0);
        const u32 bw = static_cast<u32>(sw / edge), bh = static_cast<u32>(sh / edge);
        const u32 align = 32 * std::max(256u / (64 * size), 1u), pitch = r.big ? (bw + align - 1) / align * align : (bw * size + 63) / 64;
        const u8* from = SheetData(sheet);
        const std::size_t room = d.size() - std::min(d.size(), data + std::size_t{sheet_size} * sheet);
        for (u32 y = 0; y < bh; ++y)
            for (u32 x = 0; x < bw; ++x) {
                const std::size_t at = r.big ? Gx2Place(x, y, size, pitch, sheet) : NxPlace(x, y, size, pitch, block);
                if (at + size > room) continue;
                if (channels == 4) {
                    u8* o = &out[(static_cast<std::size_t>(sh) - 1 - y) * static_cast<std::size_t>(sw) * 4 + x * 4];
                    std::memcpy(o, from + at, 4);
                    if (r.big) for (int c = 0; c < 3; ++c) o[c] = Byte(Shown(static_cast<float>(o[c]) / 255.f));   // (linear there; the Switch's is sRGB)
                    continue;
                }
                u8 px[16];
                Bc4(from + at, px);
                for (u32 k = 0; k < 16; ++k) out[(static_cast<std::size_t>(sh) - 1 - (y * 4 + k / 4)) * static_cast<std::size_t>(sw) + x * 4 + k % 4] = px[k];
            }
        return out;
    }

    Bytes d;
    Reader r;
    std::size_t data = 0, widths = 0;
    u32 size = 0, edge = 1, block = 1;
    std::vector<Bytes> decoded;
    std::unordered_map<u32, std::shared_ptr<Glyph>> made;
};

// ---- 3D World's side ----
struct Tone { std::array<float, 3> dark{0, 0, 0}, light{1, 1, 1}, top{1, 1, 1}, bottom{1, 1, 1}; };   // of a counter's text

struct World {
    // each language's fonts, in the order that they are asked
    std::map<std::string, std::vector<std::pair<std::string, std::shared_ptr<Font>>>> fonts;
    Tone coin, timer, star;
    std::mutex lock;

    std::shared_ptr<Glyph> Find(const std::vector<std::string>& languages, const std::vector<std::string>& names, u32 code, const Font** from = nullptr) {
        std::lock_guard<std::mutex> guard(lock);
        const bool own = code >= 0x2E80;   // (Chinese characters, kana and Hangul: another language's are heavier or lighter)
        for (const auto& name : names)
            for (const auto& language : languages) {
                if (own && &language != languages.data()) break;
                const auto it = fonts.find(language);
                if (it == fonts.end()) continue;
                for (const auto& [n, font] : it->second)
                    if (n.compare(0, name.size(), name) == 0 && n.find("Solid") == std::string::npos)
                        if (auto g = font->Get(code)) {
                            if (from) *from = font.get();
                            return g;
                        }
            }
        return nullptr;
    }
};

// The colors of a counter's text: its material's two (the outline's, the letter's) and the two that they are multiplied by
void ReadTone(const Bytes& packed, const char* pane, Tone& tone) {
    Bytes b = NlWorld::Yaz0(packed);
    for (int deep = 0; deep < 3; ++deep) {
        const auto files = NlWorld::Archive(b);
        const NlWorld::Entry *inner = nullptr, *layout = nullptr;
        for (const auto& f : files) {
            if (f.name.size() > 6 && !f.name.compare(f.name.size() - 6, 6, ".lyarc")) inner = &f;
            if (f.name.size() > 6 && !f.name.compare(f.name.size() - 6, 6, ".bflyt")) layout = &f;
        }
        const auto* next = layout ? layout : inner;
        if (!next) return;
        Bytes n(b.begin() + static_cast<std::ptrdiff_t>(next->at), b.begin() + static_cast<std::ptrdiff_t>(next->at + next->size));
        b = std::move(n);
        if (layout) break;
        b = NlWorld::Yaz0(b);
    }
    Reader r{b.data(), b.size(), b.size() > 6 && b[4] == 0xFE};
    if (!r.is(0, "FLYT")) return;
    const auto color = [&](std::size_t p) { return std::array<float, 3>{static_cast<float>(r.r8(p)) / 255.f, static_cast<float>(r.r8(p + 1)) / 255.f, static_cast<float>(r.r8(p + 2)) / 255.f}; };
    std::vector<std::size_t> materials;
    for (std::size_t p = r.r16(6); p + 8 <= b.size();) {
        const std::size_t n = r.r32(p + 4);
        if (n < 8) return;
        if (r.is(p, "mat1")) for (u32 i = 0; i < r.r16(p + 8); ++i) materials.push_back(p + r.r32(p + 12 + 4 * std::size_t{i}));
        if (r.is(p, "txt1") && p + n <= b.size() && n > 0x70 && !std::strncmp(reinterpret_cast<const char*>(&b[p + 0xC]), pane, 0x18)) {
            const u32 m = r.r16(p + 0x58);
            if (m >= materials.size()) return;
            const std::size_t c = materials[m] + (r.big ? 0x1C : 0x24);
            tone = {color(c), color(c + 4), color(p + 0x68), color(p + 0x6C)};
            return;
        }
        p += n;
    }
}

std::shared_ptr<World> ReadWorld(const std::filesystem::path& folder) {
    auto w = std::make_shared<World>();
    ReadTone(NlWorld::ReadFile(folder / "CounterCoinParts.szs"), "TxtCounter", w->coin);
    ReadTone(NlWorld::ReadFile(folder / "CounterTimerParts.szs"), "TxtTimer", w->timer);
    ReadTone(NlWorld::ReadFile(folder / "CounterGreenStarParts.szs"), "TxtCounter", w->star);
    for (const char* language : {"UsEn", "EuEn", "EuRu", "JpJa", "KRko", "TWzh", "CNzh"}) {
        const Bytes b = NlWorld::Yaz0(NlWorld::ReadFile(folder / (std::string("font-") + language + ".szs")));
        for (const auto& f : NlWorld::Archive(b)) {
            if (f.name.size() < 6 || f.name.compare(f.name.size() - 6, 6, ".bffnt") || f.name.find("Stamp") != std::string::npos) continue;
            auto font = std::make_shared<Font>();
            if (font->Open(Bytes(b.begin() + static_cast<std::ptrdiff_t>(f.at), b.begin() + static_cast<std::ptrdiff_t>(f.at + f.size))))
            {
                auto& fonts = w->fonts[language];
                std::string name = f.name.substr(f.name.rfind('/') + 1);
                // (a font made for this language, "..._TWzh", before the common one: its strokes are its own)
                const bool special = name.find(std::string("_") + language) != std::string::npos;
                fonts.insert(special ? fonts.begin() : fonts.end(), {std::move(name), std::move(font)});
            }
        }
    }
    return w->fonts.empty() ? nullptr : w;
}

// ---- 3D Land's side ----
enum class Kind { Letters, Message, Pictures, Single };   // MarioFont, MessageFont, PictureFont; a picture of its own
struct Sheet {
    std::shared_ptr<Font> font;       // null: one picture (Single)
    u32 index = 0;                    // in the font
    Kind kind = Kind::Letters;
    std::string language;
    u32 w = 0, h = 0;
    int format = 0;
    Bytes level0;
    int single = 0;                   // which of Singles
};
struct Entry {
    std::size_t sheet = 0;
    Bytes level0;                     // not empty: this one with cells the port changed (the device's buttons, font_glyphs.cpp)
};

std::array<std::shared_ptr<World>, NlWorld::Sources> worlds;
std::vector<Sheet> sheets;
std::unordered_map<u64, std::size_t> by_hash;     // CityHash64 of a sheet's data -> sheets
std::atomic<bool> active{false}, ready{false};
std::atomic<unsigned> version{0};
std::array<std::atomic<bool>, NlWorld::Sources> have{};
std::mutex lock;
std::vector<Entry> entries;                       // (lock)
std::unordered_map<u64, int> seen_as;             // a texture's content -> entries, or -1 (lock)
std::unordered_map<u64, std::pair<std::size_t, std::array<int, Parts>>> keys;   // (lock)

u32 Tile(u32 x, u32 y) { return (x & 1) | (y & 1) << 1 | (x & 2) << 1 | (y & 2) << 2 | (x & 4) << 2 | (y & 4) << 3; }

// A 3DS texture's pixel, 0 to 1 (the formats that fonts have)
void Pixel(const u8* d, u32 w, int format, u32 x, u32 y, float* out) {
    const u32 i = (y / 8 * (w / 8) + x / 8) * 64 + Tile(x & 7, y & 7);
    const auto four = [](u32 v) { return static_cast<float>(v & 15) / 15.f; };
    switch (format) {
    case 4: {
        const u32 v = d[i * 2] | static_cast<u32>(d[i * 2 + 1]) << 8;
        out[0] = four(v >> 12); out[1] = four(v >> 8); out[2] = four(v >> 4); out[3] = four(v);
        return;
    }
    case 8: out[0] = out[1] = out[2] = 0.f; out[3] = static_cast<float>(d[i]) / 255.f; return;
    case 9: out[0] = out[1] = out[2] = four(d[i] >> 4u); out[3] = four(d[i]); return;
    default: out[0] = out[1] = out[2] = 0.f; out[3] = four(d[i / 2] >> (i & 1 ? 4 : 0)); return;
    }
}

int BitsOf(int format) { return format == 4 ? 16 : format == 11 ? 4 : 8; }

// 3D World's language for each of 3D Land's, then the others
std::vector<std::string> Languages(const std::string& land) {
    const char* first = land == "EuRussian" ? "EuRu" : land == "JpJapanese" ? "JpJa" : land == "KrKorean" ? "KRko" : land == "TwTradChinese" ? "TWzh"
                        : land.compare(0, 2, "Eu") == 0 ? "EuEn" : "UsEn";
    std::vector<std::string> out{first};
    for (const char* l : {"EuEn", "UsEn", "EuRu", "JpJa", "KRko", "TWzh", "CNzh"}) if (out[0] != l) out.push_back(l);
    return out;
}

// ---- drawing ----
float Cubic(const std::vector<float>& v, int w, int h, int stride, int channel, float x, float y) {   // (Catmull-Rom; outside: 0)
    x -= .5f;
    y -= .5f;
    const int ix = static_cast<int>(std::floor(x)), iy = static_cast<int>(std::floor(y));
    const auto weights = [](float t, float* k) {
        k[0] = ((-.5f * t + 1.f) * t - .5f) * t;
        k[1] = (1.5f * t - 2.5f) * t * t + 1.f;
        k[2] = ((-1.5f * t + 2.f) * t + .5f) * t;
        k[3] = (.5f * t - .5f) * t * t;
    };
    float kx[4], ky[4], sum = 0.f;
    weights(x - static_cast<float>(ix), kx);
    weights(y - static_cast<float>(iy), ky);
    for (int j = 0; j < 4; ++j) {
        const int yy = iy - 1 + j;
        if (yy < 0 || yy >= h) continue;
        for (int i = 0; i < 4; ++i) {
            const int xx = ix - 1 + i;
            if (xx >= 0 && xx < w) sum += kx[i] * ky[j] * v[static_cast<std::size_t>((yy * w + xx) * stride + channel)];
        }
    }
    return sum;
}

// A character in its place: g's pixel (gx, gy) = (x - x0) / sx, (y - y0) / sy, in the 3DS's pixels
struct Place { float x0 = 0, y0 = 0, sx = 1, sy = 1; };

// A picture's place over the one it stands in for: the same height, in the same middle, never outside the cell
Place Over(const Box& mine, const Box& theirs, int cw, int ch, bool whole) {
    const float w = whole ? static_cast<float>(cw) : theirs.w(), h = whole ? static_cast<float>(ch) : theirs.h();
    const float s = std::min(whole ? w / mine.w() : static_cast<float>(cw) / mine.w(), h / mine.h());
    float x = (theirs.x0 + theirs.x1) * .5f - mine.w() * s * .5f, y = (theirs.y0 + theirs.y1) * .5f - mine.h() * s * .5f;
    x = std::clamp(x, 0.f, std::max(0.f, static_cast<float>(cw) - mine.w() * s));
    y = std::clamp(y, 0.f, std::max(0.f, static_cast<float>(ch) - mine.h() * s));
    return {x - mine.x0 * s, y - mine.y0 * s, s, s};
}

// Draws a character into its cell of the new sheet. tone: for one of two tones in a font with colors.
void Draw(const Glyph& g, const Place& at, const Tone* tone, int format, Picture& out, int cx, int cy, int cw, int ch) {
    const float grow = static_cast<float>(Scale) * at.sx, sharp = std::clamp(grow * .8f, 1.f, 2.4f);
    const Box box = Bounds(g.a, g.w, g.h);
    for (int y = 0; y < ch * Scale; ++y) {
        u8* o = &out.rgba[(static_cast<std::size_t>(cy * Scale + y) * out.w + static_cast<std::size_t>(cx * Scale)) * 4];
        const float gy = ((static_cast<float>(y) + .5f) / Scale - at.y0) / at.sy;
        const float down = Unit((gy - box.y0) / std::max(1.f, box.h()));
        for (int x = 0; x < cw * Scale; ++x, o += 4) {
            const float gx = ((static_cast<float>(x) + .5f) / Scale - at.x0) / at.sx;
            float a = 0.f, l = 0.f, c[3] = {0.f, 0.f, 0.f};
            const bool inside = gx > -2.f && gy > -2.f && gx < static_cast<float>(g.w) + 2.f && gy < static_cast<float>(g.h) + 2.f;
            if (inside) a = Cubic(g.a, g.w, g.h, 1, 0, gx, gy);
            if (g.colors) {
                if (inside && a > .002f) for (int i = 0; i < 3; ++i) c[i] = Unit(Cubic(g.rgb, g.w, g.h, 3, i, gx, gy) / a);
                a = Unit(a);
            } else {
                if (inside && g.outline) l = Unit((Cubic(g.l, g.w, g.h, 1, 0, gx, gy) - .5f) * sharp + .5f);
                a = Unit((a - .5f) * sharp + .5f);
                if (!g.outline) l = a > 0.f ? 1.f : 0.f;
                if (tone) for (std::size_t i = 0; i < 3; ++i) c[i] = Shown((tone->dark[i] + (tone->light[i] - tone->dark[i]) * l) * (tone->top[i] + (tone->bottom[i] - tone->top[i]) * down));
                else if (format == 9) c[0] = c[1] = c[2] = l;
                else if (g.outline) a = Unit((l - .5f) * 1.2f + .62f) * (l > 0.f ? 1.f : 0.f);   // (a font without outlines: the letter alone, a little bolder)
            }
            for (int i = 0; i < 3; ++i) o[i] = Byte(c[i]);
            o[3] = Byte(a);
        }
    }
}

// What a character of 3D Land's picture font is in 3D World: which part, font, character, and its text's colors
struct Swap { u32 land; Part part; const char* font; u32 code; Tone World::* tone; };
constexpr Swap Pictures[] = {
    {'+', Counters, "MarioFont128", '+', &World::coin},   {':', Counters, "PictureFont80", 0x50, nullptr}, {'@', Counters, "IconFont80", 0x52, nullptr},
    {'A', Counters, "IconFont80", 0x50, &World::coin},    {'`', Counters, "IconFont80", 0x51, &World::timer},
    {'C', Medals, "IconFont80", 0x53, &World::star},      {'D', Medals, "IconFont80", 0x54, &World::star},
    {'S', Faces, "PictureFont80", 0x40, nullptr},         {'T', Faces, "PictureFont80", 0x41, nullptr},
};

// Pictures that are one character in 3D World: the little star of the map's course buttons, the file select's letters
struct Single { const char *layout, *name; Part part; const char* font; u32 code; };
constexpr Single Singles[] = {
    {"CourseSelectWorld", "MyMedalIcon", Medals, "IconFont80", 0x53},
    {"CourseSelectMap", "MyMedalIcon", Medals, "IconFont80", 0x53},
    {"FileSelect", "MyFileA", Text, "MarioFont128", 'A'},
    {"FileSelect", "MyFileB", Text, "MarioFont128", 'B'},
    {"FileSelect", "MyFileC", Text, "MarioFont128", 'C'},
};

int PartOf(const Sheet& s) { return s.kind == Kind::Single ? Singles[s.single].part : Text; }

float Median(std::vector<float> v) {
    if (v.empty()) return 0.f;
    std::nth_element(v.begin(), v.begin() + static_cast<std::ptrdiff_t>(v.size() / 2), v.end());
    return v[v.size() / 2];
}

// The game's own character: its cell's coverage
std::vector<float> CellAlpha(const u8* level0, const Sheet& s, int x0, int y0, int cw, int ch) {
    std::vector<float> a(static_cast<std::size_t>(cw * ch));
    float p[4];
    for (int y = 0; y < ch; ++y)
        for (int x = 0; x < cw; ++x) {
            Pixel(level0, s.w, s.format, static_cast<u32>(x0 + x), static_cast<u32>(y0 + y), p);
            a[static_cast<std::size_t>(y * cw + x)] = p[3];
        }
    return a;
}

// How much of two characters' shapes is the same (0 to 1), g in its place over the game's own cell
float Alike(const Glyph& g, const Place& at, const std::vector<float>& land, int cw, int ch) {
    float both = 0.f, any = 0.f;
    for (int y = 0; y < ch; ++y)
        for (int x = 0; x < cw; ++x) {
            const float gx = (static_cast<float>(x) + .5f - at.x0) / at.sx, gy = (static_cast<float>(y) + .5f - at.y0) / at.sy;
            const float a = Unit(Cubic(g.a, g.w, g.h, 1, 0, gx, gy)), b = land[static_cast<std::size_t>(y * cw + x)];
            both += std::min(a, b);
            any += std::max(a, b);
        }
    return any > 0.f ? both / any : 0.f;
}

// How a font of 3D World's stands to one of 3D Land's (the same letters, larger): the scale, and how far down
struct Fit { float s = 0, y = 0; };
std::map<std::pair<const Font*, const Font*>, Fit> fits;   // (lock_fit)
std::mutex lock_fit;

// (MarioFont64: white letters with an outline, as 3D Land's; the larger MarioFont128's are black with a white rim, for titles)
const std::vector<std::string>& FontNames(Kind k) {
    static const std::vector<std::string> letters{"MarioFont64"}, message{"nintendo_", "MessageFont38", "MessageFont"};
    return k == Kind::Letters ? letters : message;
}

Fit FitOf(const Sheet& s, World& w, const std::vector<std::string>& languages, const Font* world) {
    std::lock_guard<std::mutex> guard(lock_fit);
    Fit& f = fits[{s.font.get(), world}];
    if (f.s > 0.f) return f;
    std::vector<float> scales, downs;
    std::vector<std::pair<Box, Box>> pairs;
    for (const auto& [code, index] : s.font->glyphs) {
        if (code < 0x21 || code >= 0xE000 || pairs.size() > 400) continue;
        u32 sheet;
        int x, y;
        const Font* from = nullptr;
        const auto g = w.Find(languages, FontNames(s.kind), code, &from);
        if (!g || from != world || !s.font->Cell(index, sheet, x, y)) continue;
        const Box land = Bounds(CellAlpha(s.font->SheetData(sheet), s, x, y, s.font->cw, s.font->ch), s.font->cw, s.font->ch);
        const Box mine = Bounds(s.format == 9 || !g->outline ? g->a : g->l, g->w, g->h);
        if (!land.any || !mine.any || land.h() < static_cast<float>(s.font->ch) * .3f) continue;
        scales.push_back(land.h() / mine.h());
        pairs.emplace_back(land, mine);
    }
    f.s = scales.empty() ? static_cast<float>(s.font->ch) / 64.f : Median(scales);
    for (const auto& [land, mine] : pairs) downs.push_back(land.y1 - mine.y1 * f.s);
    f.y = Median(downs);
    return f;
}

u64 KeyOf(std::size_t entry, const std::array<int, Parts>& pick) {
    u64 k = 0x3D3017D000000000ull | static_cast<u64>(entry) << 12;
    for (int i = 0; i < Parts; ++i) k |= static_cast<u64>(pick[static_cast<std::size_t>(i)]) << (2 * i);
    return k * 0x9E3779B97F4A7C15ull;
}

void Load(std::filesystem::path user_nl, GameFile game) {
    for (int s : {NlWorld::Switch, NlWorld::WiiU}) {
        if (!have[static_cast<std::size_t>(s)]) continue;
        worlds[static_cast<std::size_t>(s)] = ReadWorld(NlWorld::Folder(user_nl, s));
        if (!worlds[static_cast<std::size_t>(s)]) {
            have[static_cast<std::size_t>(s)] = false;
            std::fprintf(stderr, "nl: hud: the %s files of Super Mario 3D World can't be read: add them again\n", s == NlWorld::WiiU ? "Wii U" : "Switch");
        }
    }
    const auto add = [](Sheet s) {
        if (s.w * Scale > 4096 || s.h * Scale > 4096) return;   // (a game mod's: the game's are 256 at most)
        const u64 h = Common::CityHash64(reinterpret_cast<const char*>(s.level0.data()), s.level0.size());
        if (by_hash.emplace(h, sheets.size()).second) sheets.push_back(std::move(s));
    };
    for (const char* language : {"UsEnglish", "UsFrench", "UsSpanish", "EuEnglish", "EuFrench", "EuGerman", "EuItalian", "EuSpanish", "EuDutch", "EuPortuguese",
                                 "EuRussian", "JpJapanese", "KrKorean", "TwEnglish", "TwTradChinese"}) {
        const Bytes b = NlWorld::Yaz0(game(std::string("LocalizedData/") + language + "/LayoutData/Font.szs"));
        for (const auto& f : NlWorld::Archive(b)) {
            const std::string name = f.name.substr(f.name.rfind('/') + 1);
            const bool letters = !name.compare(0, 9, "MarioFont"), message = !name.compare(0, 11, "MessageFont"), pictures = !name.compare(0, 11, "PictureFont");
            if (!letters && !message && !pictures) continue;   // (LCFont: 7 pixels high, not shown in the game)
            auto font = std::make_shared<Font>();
            if (!font->Open(Bytes(b.begin() + static_cast<std::ptrdiff_t>(f.at), b.begin() + static_cast<std::ptrdiff_t>(f.at + f.size))) || !font->land) {
                std::fprintf(stderr, "nl: hud: %s of %s can't be read\n", name.c_str(), language);
                continue;
            }
            for (u32 i = 0; i < font->sheets; ++i) {
                const u8* p = font->SheetData(i);
                add({font, i, letters ? Kind::Letters : message ? Kind::Message : Kind::Pictures, language, static_cast<u32>(font->sw), static_cast<u32>(font->sh), font->format,
                     Bytes(p, p + font->sheet_size), 0});
            }
        }
    }
    for (int i = 0; i < static_cast<int>(std::size(Singles)); ++i) {
        const Bytes b = NlWorld::Yaz0(game(std::string("LayoutData/") + Singles[i].layout + ".szs"));
        for (const auto& f : NlWorld::Archive(b)) {
            // a BCLIM: the texture, then "CLIM" and "imag" with its size and format (IA4 here: a byte a pixel)
            if (f.name.substr(f.name.rfind('/') + 1) != std::string(Singles[i].name) + ".bclim" || f.size < 0x28) continue;
            const Reader r{&b[f.at], f.size, false};
            const u32 w = r.r16(f.size - 0x0C), h = r.r16(f.size - 0x0A);
            if (!r.is(f.size - 0x28, "CLIM") || !w || !h || w % 8 || h % 8 || std::size_t{w} * h > f.size - 0x28) continue;
            Sheet s{nullptr, 0, Kind::Single, "", w, h, 9, Bytes(b.begin() + static_cast<std::ptrdiff_t>(f.at), b.begin() + static_cast<std::ptrdiff_t>(f.at + std::size_t{w} * h)), i};
            add(std::move(s));
        }
    }
    std::fprintf(stderr, "nl: hud: %zu font sheets of the game's; Super Mario 3D World's from the%s%s%s\n", sheets.size(), worlds[NlWorld::Switch] ? " Switch" : "",
                 worlds[NlWorld::Switch] && worlds[NlWorld::WiiU] ? " and" : "", worlds[NlWorld::WiiU] ? " Wii U" : worlds[NlWorld::Switch] ? "" : " (none)");
    ready = true;
    ++version;
}

// Whether a texture is this sheet with only its cells of the A, B, X and Y buttons changed (font_glyphs.cpp draws a
// PlayStation controller's or the keyboard's there)
bool ButtonsChanged(const Sheet& s, const u8* level0) {
    if (!s.font) return false;
    const Font& f = *s.font;
    std::vector<std::pair<int, int>> cells;
    for (u32 code = 0xE000; code < 0xE004; ++code) {
        const auto it = f.glyphs.find(code);
        u32 sheet;
        int x, y;
        if (it != f.glyphs.end() && f.Cell(it->second, sheet, x, y) && sheet == s.index) cells.emplace_back(x, y);
    }
    if (cells.empty()) return false;
    const std::size_t tile = static_cast<std::size_t>(BitsOf(s.format)) * 8;
    for (std::size_t t = 0; t < s.level0.size() / tile; ++t) {
        if (!std::memcmp(&s.level0[t * tile], level0 + t * tile, tile)) continue;
        const int x = static_cast<int>(t % (s.w / 8)) * 8, y = static_cast<int>(t / (s.w / 8)) * 8;
        if (std::none_of(cells.begin(), cells.end(), [&](const auto& c) { return x < c.first + f.cw && x + 8 > c.first && y < c.second + f.ch && y + 8 > c.second; }))
            return false;
    }
    return true;
}

// The characters of a font that `wanted` names, their insides alone (without the outline)
template <typename Wanted> NL::Look::Lettering::Letters LettersOf(Font& f, Wanted&& wanted) {
    NL::Look::Lettering::Letters out;
    for (const auto& [code, index] : f.glyphs) {
        if (code != 'E' && !wanted(code)) continue;
        int left, width, advance;
        f.Spacing(index, left, width, advance);
        NL::Look::Lettering::Letter l;
        l.code = code;
        l.left = static_cast<float>(left);
        l.advance = static_cast<float>(advance);
        const auto g = f.Get(code);
        if (g && !g->colors && width > 0) {
            l.w = width;
            l.h = g->h;
            l.ink.resize(static_cast<std::size_t>(l.w * l.h));
            for (int y = 0; y < l.h; ++y)
                for (int x = 0; x < l.w; ++x) {
                    const std::size_t from = static_cast<std::size_t>(y * g->w + x);
                    l.ink[static_cast<std::size_t>(y * l.w + x)] = Byte(g->a[from] * g->l[from]);
                }
            if (code == 'E') {
                std::vector<float> ink(l.ink.size());
                for (std::size_t i = 0; i < ink.size(); ++i) ink[i] = static_cast<float>(l.ink[i]) / 255.f;
                const Box b = Bounds(ink, l.w, l.h);
                out.cap = b.h();
                out.feet = b.y1;
            }
        }
        if (wanted(code)) out.all.push_back(std::move(l));
    }
    return out;
}

// The menu's lettering, or nothing. Super Mario 3D World's Mario font is spread over several: MarioFont128Solid has the
// letters without an outline but no digits, no Q and no X; MarioFont64 has all of them, with one, and in the places of the
// brackets and the percent sign pictures (a Fire Flower, a crown, a Super Mushroom).
std::shared_ptr<const NL::Look::Lettering> ReadMenuLetters(const std::filesystem::path& user_nl) {
    if (!NlWorld::Have(user_nl, NlWorld::Switch)) return nullptr;
    auto out = std::make_shared<NL::Look::Lettering>();
    for (const char* language : {"UsEn", "EuEn"}) {
        const Bytes b = NlWorld::Yaz0(NlWorld::ReadFile(NlWorld::Folder(user_nl, NlWorld::Switch) / (std::string("font-") + language + ".szs")));
        for (const auto& f : NlWorld::Archive(b)) {
            const std::string name = f.name.substr(f.name.rfind('/') + 1);
            const bool solid = !name.compare(0, 17, "MarioFont128Solid"), figures = !name.compare(0, 11, "MarioFont64"), words = !name.compare(0, 14, "nintendo_NTLG_");
            if (!solid && !figures && !words) continue;
            Font font;
            if (!font.Open(Bytes(b.begin() + static_cast<std::ptrdiff_t>(f.at), b.begin() + static_cast<std::ptrdiff_t>(f.at + f.size))) || font.land) continue;
            const auto letter = [](u32 c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); };
            if (solid) out->title = LettersOf(font, [&](u32 c) { return letter(c) || c == ' ' || c == '!' || c == '\'' || c == '-' || (c > 0xA0 && c < 0x100); });
            else if (figures) out->figures = LettersOf(font, [&](u32 c) { return letter(c) || (c >= '0' && c <= '9') || c == '+' || c == '/'; });
            else out->words = LettersOf(font, [](u32 c) { return (c >= 0x20 && c < 0x100) || (c >= 0x2013 && c <= 0x2026); });
        }
        const auto whole = [](const NL::Look::Lettering::Letters& l, std::size_t least) { return l.cap > 8.f && l.all.size() >= least; };
        if (whole(out->title, 52) && whole(out->figures, 62) && whole(out->words, 90)) return out;
        *out = {};
    }
    std::fprintf(stderr, "nl: menu: Super Mario 3D World's letters can't be read: Inter's\n");
    return nullptr;
}

}  // namespace

void LoadMenuLetters(const std::filesystem::path& user_nl) {
    if (!NlWorld::Have(user_nl, NlWorld::Switch)) return NL::Look::UseLettering(nullptr);
    if (NL::Look::HasLettering()) return;
    std::thread([user_nl] {
        if (auto letters = ReadMenuLetters(user_nl)) {
            NL::Look::UseLettering(std::move(letters));
            std::fprintf(stderr, "nl: menu: in Super Mario 3D World's lettering\n");
        }
    }).detach();
}

void Start(const std::filesystem::path& user_nl, GameFile game) {
    if (active) return;
    for (int s : {NlWorld::Switch, NlWorld::WiiU}) have[static_cast<std::size_t>(s)] = NlWorld::Have(user_nl, s);
    NL::Presentation::hud_worlds = (have[NlWorld::Switch] ? 1 << NlWorld::Switch : 0) | (have[NlWorld::WiiU] ? 1 << NlWorld::WiiU : 0);
    if (!have[NlWorld::Switch] && !have[NlWorld::WiiU]) return;
    LoadMenuLetters(user_nl);
    active = true;
    std::thread(Load, user_nl, std::move(game)).detach();
}

bool Active() { return active.load(std::memory_order_relaxed); }
bool Have(int source) { return source > NlWorld::Land && source < NlWorld::Sources && have[static_cast<std::size_t>(source)]; }

int Chosen(int part) {
    if (part < 0 || part >= Parts) return NlWorld::Land;
    const int c = NL::Presentation::hud_from[part].load(std::memory_order_relaxed);
    if (c <= NlWorld::Land || c >= NlWorld::Sources) return NlWorld::Land;
    if (Have(c)) return c;
    const int other = c == NlWorld::Switch ? NlWorld::WiiU : NlWorld::Switch;
    return Have(other) ? other : NlWorld::Land;
}
unsigned Version() {
    unsigned v = version.load(std::memory_order_relaxed);
    for (const auto& from : NL::Presentation::hud_from) v = v << 2 | (static_cast<unsigned>(from.load(std::memory_order_relaxed)) & 3);
    return v;
}

u64 Find(const u8* level0, u32 w, u32 h, int format, u64 content, bool* pending) {
    *pending = false;
    if (!active || (format != 4 && format != 8 && format != 9 && format != 11) || w > 1024 || h > 1024) return 0;
    if (!ready.load(std::memory_order_acquire)) { *pending = true; return 0; }
    const std::size_t bytes = std::size_t{w} * h * static_cast<std::size_t>(BitsOf(format)) / 8;
    const u64 seen = content ^ (static_cast<u64>(w) << 40) ^ (static_cast<u64>(h) << 20) ^ static_cast<u64>(format);
    std::lock_guard<std::mutex> guard(lock);
    const auto [it, fresh] = seen_as.emplace(seen, -1);
    if (fresh) {
        const auto same = [&](const Sheet& s) { return s.w == w && s.h == h && s.format == format && s.level0.size() == bytes; };
        const auto exact = by_hash.find(Common::CityHash64(reinterpret_cast<const char*>(level0), bytes));
        if (exact != by_hash.end() && same(sheets[exact->second])) {
            it->second = static_cast<int>(entries.size());
            entries.push_back({exact->second, {}});
        } else {
            for (std::size_t i = 0; i < sheets.size() && it->second < 0; ++i)
                if (same(sheets[i]) && ButtonsChanged(sheets[i], level0)) {
                    it->second = static_cast<int>(entries.size());
                    entries.push_back({i, Bytes(level0, level0 + bytes)});
                }
        }
    }
    if (it->second < 0) return 0;
    const std::size_t e = static_cast<std::size_t>(it->second);
    const Kind kind = sheets[entries[e].sheet].kind;
    std::array<int, Parts> pick{};
    for (int p = 0; p < Parts; ++p) if (kind == Kind::Pictures ? p != Text : p == PartOf(sheets[entries[e].sheet])) pick[static_cast<std::size_t>(p)] = Chosen(p);
    if (std::all_of(pick.begin(), pick.end(), [](int p) { return p == NlWorld::Land; })) return 0;
    const u64 key = KeyOf(e, pick);
    keys.emplace(key, std::make_pair(e, pick));
    return key;
}

bool Ours(u64 key) {
    if (!active) return false;
    std::lock_guard<std::mutex> guard(lock);
    return keys.count(key) != 0;
}

bool Original(u64 key, u32* w, u32* h, int* format, Bytes* level0) {
    std::lock_guard<std::mutex> guard(lock);
    const auto it = keys.find(key);
    if (it == keys.end()) return false;
    const Sheet& s = sheets[entries[it->second.first].sheet];
    *w = s.w;
    *h = s.h;
    *format = s.format;
    *level0 = s.level0;   // (a pack has the game's, not the one with the port's buttons in it)
    return true;
}

bool Make(u64 key, const Picture* pack, Picture* out) {
    std::array<int, Parts> pick;
    Bytes changed;
    const Sheet* sp;
    {
        std::lock_guard<std::mutex> guard(lock);
        const auto it = keys.find(key);
        if (it == keys.end()) return false;
        pick = it->second.second;
        const Entry& e = entries[it->second.first];
        sp = &sheets[e.sheet];   // (they stay as they are once read)
        changed = e.level0;
    }
    const Sheet& s = *sp;
    const u8* now = changed.empty() ? s.level0.data() : changed.data();
    out->w = s.w * Scale;
    out->h = s.h * Scale;
    out->rgba.assign(std::size_t{out->w} * out->h * 4, 0);

    // The game's own cells (or a pack's) as large, for what isn't 3D World's
    std::vector<float> own(std::size_t{s.w} * s.h * 4);
    for (u32 y = 0; y < s.h; ++y)
        for (u32 x = 0; x < s.w; ++x) {
            float* p = &own[(std::size_t{y} * s.w + x) * 4];
            Pixel(now, s.w, s.format, x, y, p);
            for (int c = 0; c < 3; ++c) p[c] *= p[3];
        }
    const bool lettering = s.kind == Kind::Letters || s.kind == Kind::Message;
    const auto keep = [&](int x0, int y0, int w, int h, bool from_pack) {
        for (int y = y0 * Scale; y < (y0 + h) * Scale; ++y)
            for (int x = x0 * Scale; x < (x0 + w) * Scale; ++x) {
                u8* o = &out->rgba[(static_cast<std::size_t>(y) * out->w + static_cast<std::size_t>(x)) * 4];
                if (from_pack) {
                    const std::size_t px = static_cast<std::size_t>(x) * pack->w / out->w, py = static_cast<std::size_t>(y) * pack->h / out->h;
                    std::memcpy(o, &pack->rgba[(py * pack->w + px) * 4], 4);
                    continue;
                }
                const float gx = (static_cast<float>(x) + .5f) / Scale, gy = (static_cast<float>(y) + .5f) / Scale;
                const float a = Unit(Cubic(own, static_cast<int>(s.w), static_cast<int>(s.h), 4, 3, gx, gy));
                // (letters: edges as sharp as those beside them)
                if (a > .002f) for (int c = 0; c < 3; ++c) {
                    const float v = Cubic(own, static_cast<int>(s.w), static_cast<int>(s.h), 4, c, gx, gy) / a;
                    o[c] = Byte(lettering ? (v - .5f) * 2.4f + .5f : v);
                }
                o[3] = Byte(!lettering ? a : s.kind == Kind::Letters ? (a - .5f) * 2.4f + .5f : (a - .46f) * 1.9f + .5f);
            }
    };

    if (s.kind == Kind::Single) {
        const Single& one = Singles[s.single];
        const auto g = worlds[static_cast<std::size_t>(pick[one.part])]->Find(Languages(s.language), {one.font}, one.code);
        if (!g) return false;
        const int w = static_cast<int>(s.w), h = static_cast<int>(s.h);
        Draw(*g, Over(Bounds(g->a, g->w, g->h), Bounds(CellAlpha(now, s, 0, 0, w, h), w, h), w, h, false), nullptr, 9, *out, 0, 0, w, h);
        return true;
    }

    const Font& f = *s.font;
    const auto languages = Languages(s.language);
    // the digits of the counters: one scale for all ten, by their height
    float digits = 0.f, digits_bottom = 0.f;
    if (s.kind == Kind::Pictures && pick[Counters]) {
        std::vector<float> scales, bottoms;
        for (u32 c = '0'; c <= '9'; ++c) {
            const auto it = f.glyphs.find(c);
            const auto g = worlds[static_cast<std::size_t>(pick[Counters])]->Find(languages, {"IconFont80"}, c);
            u32 sheet;
            int x, y;
            if (it == f.glyphs.end() || !g || !f.Cell(it->second, sheet, x, y)) continue;
            const Box land = Bounds(CellAlpha(f.SheetData(sheet), s, x, y, f.cw, f.ch), f.cw, f.ch), mine = Bounds(g->a, g->w, g->h);
            if (!land.any) continue;
            scales.push_back(land.h() / mine.h());
            bottoms.push_back(land.y1);
        }
        digits = Median(scales);
        digits_bottom = Median(bottoms);
    }

    std::vector<bool> done(static_cast<std::size_t>(f.cols * f.rows), false);
    for (const auto& [code, index] : f.glyphs) {
        u32 sheet;
        int x, y;
        if (!f.Cell(index, sheet, x, y) || sheet != s.index) continue;
        const std::size_t cell = index % static_cast<u32>(f.cols * f.rows);
        if (done[cell]) continue;
        const auto mine_now = CellAlpha(now, s, x, y, f.cw, f.ch);
        if (!changed.empty() && mine_now != CellAlpha(s.level0.data(), s, x, y, f.cw, f.ch)) continue;   // (a button the port drew: kept)
        const Box theirs = Bounds(mine_now, f.cw, f.ch);
        if (!theirs.any) continue;
        std::shared_ptr<Glyph> g;
        Place at;
        const Tone* tone = nullptr;
        const int wide = f.Width(index);   // (the game draws no more of the cell)
        if (s.kind == Kind::Pictures) {
            if (code >= '0' && code <= '9') {
                if (!pick[Counters] || digits <= 0.f) continue;
                World& w = *worlds[static_cast<std::size_t>(pick[Counters])];
                g = w.Find(languages, {"IconFont80"}, code);
                if (!g) continue;
                const Box mine = Bounds(g->a, g->w, g->h);
                const float sx = std::min(digits, static_cast<float>(wide) / mine.w());
                const float left = std::clamp((theirs.x0 + theirs.x1) * .5f - mine.w() * sx * .5f, 0.f, static_cast<float>(wide) - mine.w() * sx);
                at = {left - mine.x0 * sx, digits_bottom - mine.y1 * digits, sx, digits};
                tone = &w.coin;
            } else {
                const Swap* swap = nullptr;
                for (const auto& p : Pictures) if (p.land == code) swap = &p;
                if (!swap || !pick[static_cast<std::size_t>(swap->part)]) continue;
                World& w = *worlds[static_cast<std::size_t>(pick[static_cast<std::size_t>(swap->part)])];
                g = w.Find(languages, {swap->font}, swap->code);
                if (!g) continue;
                at = Over(Bounds(g->a, g->w, g->h), theirs, wide, f.ch, swap->part == Faces);
                static const Tone plain;
                tone = swap->tone ? &(w.*swap->tone) : &plain;
            }
        } else {
            if (code >= 0xE000) continue;
            World& w = *worlds[static_cast<std::size_t>(pick[Text])];
            const Font* from = nullptr;
            g = w.Find(languages, FontNames(s.kind), code, &from);
            if (!g) {
                if (std::getenv("NL_HUD_TRACE")) std::fprintf(stderr, "hud: %s %d U+%04X none\n", s.language.c_str(), static_cast<int>(s.kind), code);
                continue;
            }
            const Fit fit = FitOf(s, w, languages, from);
            const Box mine = Bounds(s.format == 9 || !g->outline ? g->a : g->l, g->w, g->h);
            // as wide as the game's own within a tenth (the text's widths are the game's), on the same line
            const float sx = std::min(std::clamp(theirs.w() / mine.w(), fit.s * .9f, fit.s * 1.1f), static_cast<float>(wide) / mine.w());
            const float left = std::clamp((theirs.x0 + theirs.x1) * .5f - mine.w() * sx * .5f, 0.f, static_cast<float>(wide) - mine.w() * sx);
            float top = fit.y;
            if (std::fabs(mine.y1 * fit.s + top - theirs.y1) > 1.6f) top = theirs.y1 - mine.y1 * fit.s;   // (another shape than there: where the game's is)
            at = {left - mine.x0 * sx, top, sx, fit.s};
            // (the title font has pictures in the places of some signs, others in each game: only the same shapes are taken)
            const float same = Alike(*g, at, mine_now, f.cw, f.ch);
            if (std::getenv("NL_HUD_TRACE")) std::fprintf(stderr, "hud: %s %d U+%04X %.2f\n", s.language.c_str(), static_cast<int>(s.kind), code, static_cast<double>(same));
            if (s.kind == Kind::Letters && same < .8f) continue;
        }
        Draw(*g, at, tone, s.format, *out, x, y, f.cw, f.ch);
        done[cell] = true;
    }
    for (std::size_t c = 0; c < done.size(); ++c)
        if (!done[c]) {
            const int x = static_cast<int>(c) % f.cols * (f.cw + 1), y = static_cast<int>(c) / f.cols * (f.ch + 1);
            bool drawn_here = false;
            if (!changed.empty()) drawn_here = CellAlpha(now, s, x + 1, y + 1, f.cw, f.ch) != CellAlpha(s.level0.data(), s, x + 1, y + 1, f.cw, f.ch);
            keep(x + 1, y + 1, f.cw, f.ch, pack && !pack->rgba.empty() && !drawn_here);
        }
    return true;
}

}  // namespace NlHud
