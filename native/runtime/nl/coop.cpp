// Co-op: two players in a course, Mario and Luigi (the setting Two players; PWR_NL_COOP=1 for tests).
//
// The game has one player: an object its course makes, sets up (its initSpecial) and registers with the application
// (Register), which everything else asks for through one accessor (GetPlayer). Here a second one is made the same way
// right before the first is registered, with the game's own choice of model (IsLuigi) answered for the other brother.
// The scene then runs both as it runs any actor, its fixed lists given the room (Rooms). Who is meant when code asks for
// "the player": a player's own code, himself; any other actor, the one it deals with (who touches it, sent it a message
// or took one from it: Tie), else the nearer one in play; the scene, the interface and the
// camera's areas, the one still in play; the camera, the point between the two (its view widening as they part).
// A player who dies, or is left far behind, floats in a bubble by the other and comes back with a jump; the course starts
// again only when both are out.
//
// Everything a frame's outcome depends on is in the game's own memory (State, in the spare end of its constants' last
// page), so a save state has it, and two copies that start from one state and get the same inputs stay the same.
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <vector>
#include "cpu.h"
#include "nl.h"
#include "same_math.h"
#include "nl/cheats.h"
#include "nl/overlay.h"
#include "nl/presentation.h"
extern "C" {
#include "kernel.h"
}

namespace {

// ---- the game (the North American game's addresses, the running release's wherever they are used: release.h) ----
GameAddrOnce Register{0x276868};
// Where a course's setup registers its player: the call returns there, r6 is the scene, and its stack's +0x38 is what the
// player was set up with. (The title's returns to 0x125aa8, a Toad House's to 0x17f3b4; a third to 0x31b0f4: alone there.)
GameAddrOnce CourseRegisters{0x12355c};
constexpr uint32_t CourseInfo = 0x38;
GameAddrOnce GetPlayerPos{0x27a5c4}, GetPlayer{0x189158}, IsLuigi{0x277ce4};
GameAddrOnce New{0x2932a8}, Construct{0x2768a4}, InitInfo{0x27687c}, PlayerTable{0x3c6828};
constexpr uint32_t PlayerSize = 0x15c, InitSpecial = 0x60;   // (+InitSpecial in the class's table)
GameAddrOnce ActorMovement{0x26df3c};   // what 258 of the 268 actor classes move by
GameAddrOnce Movement{0x132a58}, Control{0x1326fc}, AttackSensor{0x130430}, ReceiveMsg{0x1302c4};
GameAddrOnce SensorPass{0x1ccde0};      // an actor's sensors: its attackSensor called for each sensor of another that touches one
GameAddrOnce SetNerve{0x280608};        // (an actor, its new state)
GameAddrOnce MayHold{0x1d2d08}, BeginHold{0x1cd818};   // (an object's sensor, the player's): may it take hold of him; it does
constexpr uint32_t MsgStand = 0x1b, MsgMayHold = 0x37;
constexpr uint32_t Stands[] = {0x127254, 0x13a478, 0x147d40, 0x14a870, 0x2f5668};   // the receiveMsg that count who stands on them
// The form a player keeps from course to course (small, fire, the tail, ...). The game has it twice, for its one player: in
// a running record (KeepForm notes his form as a course ends; ForgetForms, which the first of the two runs into, empties
// the record as a course begins: filled from the file again) and in his file, where a course that was cleared puts it
// (FileForm; FileNone: none). GiveForm gives it to him in the next course: the record's, while it says it holds (+0x20),
// else the file's.
GameAddrOnce KeepForm{0x257368}, NoteForm{0x176be8}, FileForm{0x25b390}, FileNone{0x25b5c8}, ForgetForms{0x25b5f8}, ForgetForms2{0x25b608};
GameAddrOnce GiveForm{0x27380c}, SetForm{0x27381c}, FormRecord{0x25bb58};
GameAddrOnce TakeLife{0x138c38}, FatalHitTable{0x3cd9a8};
// A port's pad: GetPad answers with the recording the title's demo plays, and with none (0) in play, where the pad is the
// controllers' first (+4). Its fields: pressed now, let go now, held, the left stick (two floats, up to 1).
GameAddrOnce GetPad{0x24edd0}, Controllers{0x3e26bc};
constexpr uint32_t PadTrigger = 0, PadRelease = 4, PadHold = 0x10c, PadStick = 0x118, PadBytes = 0x130;
// A player's status object (+0x98) answers questions: the first, whether he is on the ground; the fifth, whether his death
// has begun. Its +8 is his action graph: the node he is in, whose +4 is the action.
constexpr uint32_t StatusAt = 0x98, OnGround = 0, Dying = 4, ActionSetup = 0x14, ActionTeardown = 0x18;

// The scene's lists of what it updates and draws each have a fixed room, made for one player ("player [Movement]" holds
// 1): the rows a player's actors, shadows and silhouettes go into, doubled. {the row's room, as the game has it}
struct Room { uint32_t at, had; };
constexpr Room Rooms[] = {
    {0x3a916c, 1}, {0x3a917c, 8}, {0x3a918c, 8}, {0x3a919c, 32}, {0x3a91ac, 8},                  // updates: the player's
    {0x3a924c, 16}, {0x3a925c, 8}, {0x3a926c, 8}, {0x3a927c, 32}, {0x3a928c, 8},                 // silhouettes, shadows
    {0x3a941c, 8}, {0x3a943c, 32}, {0x3a944c, 16}, {0x3a94fc, 8},                                // draws: the same
    {0x3a952c, 8}, {0x3a953c, 8}, {0x3a954c, 32}, {0x3a955c, 8},
};
bool MoreRoom() {   // (again after a save state is loaded: the game's constants are in it, as they were when it was made)
    for (const Room& r : Rooms) if (!Rel(r.at) || (rd32(Rel(r.at)) != r.had && rd32(Rel(r.at)) != 2 * r.had)) return false;
    for (const Room& r : Rooms) wr32(Rel(r.at), 2 * r.had);
    return true;
}

// ---- the state, in the game's memory ----
struct Player {
    uint32_t actor, pad, held;   // his object, his pad's (like the game's own), the buttons it held the frame before
    uint32_t normal;             // the action he is in when nothing happens: what a bubble puts him back to
    uint32_t bubble, dying, since, back;   // (back: the frame he last came out of a bubble)
};
struct State {
    uint32_t magic;
    Player p[2];
    uint32_t between;            // the point between the players (a vector of the game's)
    uint32_t frames, apart;      // the course's frames; how many of them the two have been far apart
    float share, widen;          // how much of the point between is the second player's; the camera's view, 1 the game's
    uint32_t buttons, circle;    // what the second player holds (HID's bits; the circle pad, x and y as 16 bits each)
    float last[2][3];            // where each player was as the frame before began (a pipe or a warp moves one far at once)
    uint32_t seen;               // last holds them
    uint32_t brothers;           // 1: the first player is Mario, 2: he is Luigi, 3: both the same (a test); 0: not known
    // (from here on since 0.2.2: zeros in a save state made before)
    struct { uint32_t actor, player, until; } ties[12];   // which player an actor deals with, until that frame (Tie)
    // for each player: the last actor whose message he took; the one that holds him now (a pole, a warp box); the frame
    // one last took hold of him
    struct { uint32_t from, holder, began; } hold[2];
    struct { uint32_t actor, at[2]; } stood[6];           // a trampoline or a note block, and when each last stood on it
};
// (every release's constants end before StateAt, in that same last page)
constexpr uint32_t StateAt = 0x3e0e60, StateEnd = 0x3e1000, Magic = 0x504F4F43;   // "COOP"
static_assert(StateAt + sizeof(State) <= StateEnd);
// The second player's form, from course to course (#48), as the game keeps the first's: not in State, which ends with the
// course. (The file's is for this session: the title forgets it.)
struct Kept { uint32_t magic; uint16_t record, file; };
constexpr uint32_t KeptAt = StateEnd - sizeof(Kept), KeptMagic = 0x4D524F46;   // "FORM"
static_assert(StateAt + sizeof(State) <= KeptAt);
Kept& K() { return *reinterpret_cast<Kept*>(g_mem + KeptAt); }
State& S() { return *reinterpret_cast<State*>(g_mem + StateAt); }
bool On() { return S().magic == Magic; }   // a course with two players

thread_local int who;            // whose code this thread runs: 0 the first player's (or no player's), 1 the second's
thread_local uint32_t asking;    // the actor whose code this thread runs (0: none, or a player)
thread_local bool moving;        // in a player's own code (run from here): his movement, or a function of his another actor calls
thread_local int touching = -1;  // the player whose sensor touches the actor's own, in its answer to that (-1: none)
bool nearest;                    // PWR_NL_COOP_NEAREST=1 (a test): who an actor deals with by distance alone, as up to 0.2.1
bool installed, twin;            // (twin: a test, PWR_NL_COOP=2: the second player is the same brother)
std::atomic<bool> wanted{false}; // two players in the courses entered from now on

// ---- memory and calls ----
extern "C" uint32_t g_text_hi;   // main.c: where the game's code ends
bool Code(uint32_t a) { return a >= 0x00100000 && a < g_text_hi && !(a & 3); }
bool Valid(uint32_t a) { return a >= 0x00100000 && !(a & 3) && k_region_state(a) != 0; }
float Float(uint32_t a) { const uint32_t v = rd32(a); float f; std::memcpy(&f, &v, 4); return f; }
void SetFloat(uint32_t a, float f) { uint32_t v; std::memcpy(&v, &f, 4); wr32(a, v); }

// One of the game's functions, run to its end from a hook; the CPU is put back, its r0 is the answer.
uint32_t Run(CPU* c, uint32_t function, uint32_t r0 = 0, uint32_t r1 = 0, uint32_t r2 = 0) {
    const CPU at = *c;
    c->r[0] = r0; c->r[1] = r1; c->r[2] = r2;
    c->r[13] = (at.r[13] - 0x40) & ~7u;
    c->r[14] = EXIT_MAGIC;
    c->r[15] = function;
    c->thumb = 0;
    rt_run(c);
    const uint32_t r = c->r[0];
    *c = at;
    return r;
}
// The function just entered, run to its end from its own hook, then back to its caller with what it answered.
void RunThis(CPU* c) {
    const CPU at = *c;
    c->r[14] = EXIT_MAGIC;
    rt_run(c);
    const uint32_t r0 = c->r[0], r1 = c->r[1];
    *c = at;
    c->r[0] = r0; c->r[1] = r1;
    c->r[15] = at.r[14] & ~1u;
    c->thumb = at.r[14] & 1;
}
void Answered(CPU* c, uint32_t r0) {   // in place of the function just entered
    c->r[0] = r0;
    c->r[15] = c->r[14] & ~1u;
    c->thumb = c->r[14] & 1;
}

// ---- where the players are, and which one is meant ----
const char* Name(int p) { return p ? "player 2" : "player 1"; }
uint32_t Trans(uint32_t actor) {   // an actor's place: its pose keeper's first vector
    const uint32_t pose = Valid(actor) ? rd32(actor + 0x14) : 0;
    return Valid(pose) ? pose + 4 : 0;
}
uint32_t Property(int p) {   // a player's own: his place, front (+0xc), up (+0x18), speed (+0x24)
    const uint32_t held = rd32(S().p[p].actor + 0x74);
    return Valid(held) ? rd32(held) : 0;
}
float Apart(uint32_t a, uint32_t b) {   // the square of the distance between two actors
    const uint32_t p = Trans(a), q = Trans(b);
    if (!p || !q) return 1e30f;
    const float x = Float(p) - Float(q), y = Float(p + 4) - Float(q + 4), z = Float(p + 8) - Float(q + 8);
    return x * x + y * y + z * z;
}
bool InPlay(int p) { return !S().p[p].bubble && !S().p[p].dying; }
// The one the scene and the interface mean: the first in play, else the one not in a bubble.
int Lead() { return InPlay(0) ? 0 : InPlay(1) ? 1 : S().p[0].bubble ? 1 : 0; }
// Which player an actor deals with. By distance alone, a goal pole, a tree or a trampoline took the one standing nearer its
// middle for the one on it: the other could not hold on to it, or jumped in his place (#46, #57, #58, #59).
// A touch counts for this frame and the next, and stays with who came first while he still touches; an answer (a message
// the player took from it, or the actor going into another state in his code) for a second, or until another's.
constexpr uint32_t TieTouch = 2, TieHeld = 5, TieAnswer = 60;   // (frames; TieHeld: again each frame he is held)
bool IsPlayer(uint32_t actor) { return actor == S().p[0].actor || actor == S().p[1].actor; }
// An object that takes hold of a player (a goal pole, a tree, a warp box, a cannon) has a sensor named Bind, which it moves
// to where the player is: along a pole, to his height. With two players it looks for each in turn, a frame each, while
// both are about; the one it holds has it until he is let go (Held).
constexpr uint32_t SensorsAt = 0x30;   // (an actor's sensor keeper: how many +4, the list +8; a sensor's name +0)
constexpr float BindReach = 600.0f;
GameAddrOnce Held{0x3cc2bc};           // the action of a player who is held (its class's table)
bool Named(uint32_t sensor, const char* name) {
    const uint32_t at = Valid(sensor) ? rd32(sensor) : 0;
    return Valid(at & ~3u) && !std::strncmp(reinterpret_cast<const char*>(g_mem + at), name, 16);
}
bool Binds(uint32_t actor) {
    const uint32_t keeper = rd32(actor + SensorsAt), n = Valid(keeper) ? rd32(keeper + 4) : 0, list = n && n < 32 ? rd32(keeper + 8) : 0;
    for (uint32_t i = 0; Valid(list) && i < n; ++i) if (Named(rd32(list + 4 * i), "Bind")) return true;
    return false;
}
float Beside(uint32_t a, uint32_t b) {   // the square of the distance between two actors, their heights left out
    const uint32_t p = Trans(a), q = Trans(b);
    if (!p || !q) return 1e30f;
    const float x = Float(p) - Float(q), z = Float(p + 8) - Float(q + 8);
    return x * x + z * z;
}
int PlayerOf(uint32_t actor) { return actor == S().p[0].actor ? 0 : actor == S().p[1].actor ? 1 : -1; }
int TiedTo(uint32_t actor) {
    for (const auto& t : S().ties) if (t.actor == actor && t.until >= S().frames && InPlay(static_cast<int>(t.player))) return static_cast<int>(t.player);
    return -1;
}
void Tie(uint32_t actor, int p, uint32_t frames) {
    State& s = S();
    if (!actor || IsPlayer(actor)) return;
    auto* at = &s.ties[0];
    for (auto& t : s.ties) {
        if (t.actor == actor) { at = &t; break; }
        if (t.until < at->until) at = &t;   // (else the one over first)
    }
    const uint32_t until = s.frames + frames;
    if (at->actor == actor && at->until >= s.frames && static_cast<int>(at->player) == p) { at->until = std::max(at->until, until); return; }
    if (at->actor == actor && at->until >= s.frames && frames == TieTouch && InPlay(static_cast<int>(at->player))) return;
    *at = {actor, static_cast<uint32_t>(p), until};
}
uint32_t Meant() {
    const uint32_t a = S().p[0].actor, b = S().p[1].actor;
    if (who) return b;
    if (moving) return a;
    if (touching >= 0) return touching ? b : a;
    if (const int tied = asking ? TiedTo(asking) : -1; tied >= 0) return tied ? b : a;
    if (!nearest && asking && InPlay(0) && InPlay(1) && Binds(asking)) {
        const float x = Beside(asking, a), y = Beside(asking, b);
        if (x < BindReach * BindReach && y < BindReach * BindReach) return S().frames & 1 ? b : a;
        return y < x ? b : a;
    }
    if (asking && InPlay(0) && InPlay(1)) return Apart(asking, b) < Apart(asking, a) ? b : a;
    return Lead() ? b : a;
}
// The camera's own code asking where the player is (the helper its five classes share, and its states)
bool CameraAsks(uint32_t from) {
    struct Span { uint32_t lo, hi; };
    static constexpr Span Spans[] = {{0x25becc, 0x25c040}, {0x2529b4, 0x252ab0}, {0x2cfbb4, 0x2cfc10}, {0x36f9a0, 0x36fba0}, {0x263abc, 0x264040}};
    static const auto here = [] {   // (the running release's)
        std::array<Span, std::size(Spans)> at{};
        for (std::size_t i = 0; i < at.size(); ++i) at[i] = {Rel(Spans[i].lo), Rel(Spans[i].hi)};
        return at;
    }();
    for (const Span& s : here) if (from >= s.lo && from < s.hi) return true;
    return false;
}

// ---- the pads ----
uint32_t FirstPad() {
    const uint32_t all = rd32(Controllers), list = Valid(all) && rd32(all + 0xd0) ? rd32(all + 0xd8) : 0;
    const uint32_t first = Valid(list) ? rd32(list) : 0;
    return Valid(first) ? first + 4 : 0;
}
// The 3DS's buttons as the game's pad has them (sead's: A B C X Y Z, ..., Start, Select, L, R, Touch, the D-pad, the stick)
uint32_t PadBits(uint32_t hid, float x, float y) {
    static constexpr uint8_t To[12] = {0, 1, 12, 11, 19, 18, 16, 17, 14, 13, 3, 4};   // HID's A B Select Start Right Left Up Down R L X Y
    uint32_t bits = 0;
    for (int i = 0; i < 12; ++i) if (hid >> i & 1) bits |= 1u << To[i];
    if (y > 0.5f) bits |= 1u << 20;
    if (y < -0.5f) bits |= 1u << 21;
    if (x < -0.5f) bits |= 1u << 22;
    if (x > 0.5f) bits |= 1u << 23;
    return bits;
}
void FillPad(Player& p, uint32_t from, uint32_t hold, float x, float y) {
    std::memcpy(g_mem + p.pad, g_mem + from, PadBytes);   // (the rest as the game's pad has it)
    wr32(p.pad + PadTrigger, hold & ~p.held);
    wr32(p.pad + PadRelease, p.held & ~hold);
    wr32(p.pad + 8, 0);
    wr32(p.pad + PadHold, hold);
    SetFloat(p.pad + PadStick, x);
    SetFloat(p.pad + PadStick + 4, y);
    p.held = hold;
}

// ---- (a test) both players driven by the course's frame alone, and what they did in the log: two copies compared ----
// PWR_NL_COOP_SCRIPT=<seed>: every 12 to 43 frames another direction and other buttons, from the seed.
// PWR_NL_COOP_KEYS=<player>@<frame>:<buttons, hex>:<x>:<y>/...: each player holds that from that frame of the course on
// (buttons as PadBits gives them: 1 A, 2 B, 8 X, 10 Y; the stick -1 to 1, y up); 0:... as with the script, both driven so.
uint32_t script;
struct Key { int player; uint32_t frame, hold; float x, y; };
std::vector<Key> keys;
struct Driver {
    uint32_t seed = 0, until = 0, hold = 0;
    float x = 0, y = 0;
    void At(uint32_t frame) {
        if (frame < until) return;
        seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
        static constexpr float D = 0.70710678f;
        static constexpr float Way[8][2] = {{1, 0}, {D, D}, {0, 1}, {-D, D}, {-1, 0}, {-D, -D}, {0, -1}, {D, -D}};
        const uint32_t r = seed, w = (r & 3) ? 1 + (r >> 4) % 3 : (r >> 4) & 7;   // mostly on into the course
        x = Way[w][0]; y = Way[w][1];
        hold = ((r >> 8) & 1 ? 0x2u : 0) | ((r >> 9) & 1 ? 0x10u : 0);   // jump, run
        until = frame + 12 + ((r >> 16) & 31);
    }
} driver[2];
uint32_t trail;
void ScriptStart() {
    driver[0] = Driver{}; driver[1] = Driver{};
    driver[0].seed = script * 2654435761u | 1; driver[1].seed = script * 40503u + 0x9e3779b9u;
    trail = 2166136261u;
    static int attempt;
    std::fprintf(stderr, "[coop] attempt %d\n", ++attempt);
}
void GiveSecond(CPU* c, uint32_t form);
void Tell() {   // where both are, every 30 frames, with a running hash of every frame (PWR_NL_COOP_TELL=1 without a script)
    const uint32_t a = Trans(S().p[0].actor), b = Trans(S().p[1].actor), n = S().frames;
    if (!a || !b) return;
    for (uint32_t k = 0; k < 12; k += 4) for (const uint32_t at : {a, b}) trail = (trail ^ rd32(at + k)) * 16777619u;
    if (n % 30 == 0 && n <= 7200)
        std::fprintf(stderr, "[coop] step %u: %08x | %08x %08x %08x | %08x %08x %08x\n", n, trail, rd32(a), rd32(a + 4), rd32(a + 8),
                     rd32(b), rd32(b + 4), rd32(b + 8));
    static const uint32_t each = [] { const char* e = std::getenv("PWR_NL_COOP_TELL"); return e ? static_cast<uint32_t>(std::atoi(e)) : 0u; }();
    if (each > 1 && n % each == 0)   // PWR_NL_COOP_TELL=<frames, 2 or more>: their places in plain numbers that often
        std::fprintf(stderr, "[coop] at %u: %.0f %.0f %.0f | %.0f %.0f %.0f\n", n, Float(a), Float(a + 4), Float(a + 8), Float(b), Float(b + 4), Float(b + 8));
    static uint32_t acts[2];   // (the action each is in: its class's table)
    for (int p = 0; p < 2; ++p) {
        const uint32_t status = rd32(S().p[p].actor + StatusAt), graph = Valid(status) ? rd32(status + 8) : 0, node = Valid(graph) ? rd32(graph) : 0;
        const uint32_t act = Valid(node) ? rd32(node + 4) : 0, table = Valid(act) ? rd32(act) : 0, at = Trans(S().p[p].actor);
        if (table != acts[p]) std::fprintf(stderr, "[coop] frame %u: %s action %08x at %.0f %.0f %.0f\n", n, Name(p), acts[p] = table, Float(at), Float(at + 4), Float(at + 8));
    }
    static uint32_t figures[2] = {~0u, ~0u};   // (what each is: 0 as he starts, 1 small, 2 fire, 3 the tail, 4 boomerang, ...)
    for (int p = 0; p < 2; ++p) {
        const uint32_t own = rd32(S().p[p].actor + 0x74), director = Valid(own) ? rd32(own + 0x40) : 0, figure = Valid(director) ? rd32(director + 4) : ~0u;
        if (figure != figures[p]) std::fprintf(stderr, "[coop] frame %u: %s is in form %d\n", n, Name(p), static_cast<int>(figures[p] = figure));
    }
}
void ScriptFrame() {
    const uint32_t from = FirstPad(), n = S().frames;
    if (!from) return;
    if (!keys.empty()) {
        for (int p = 0; p < 2; ++p) {
            Key now{p, 0, 0, 0.0f, 0.0f};
            for (const Key& k : keys) if (k.player == p + 1 && k.frame <= n && k.frame >= now.frame) now = k;
            FillPad(S().p[p], from, now.hold | PadBits(0, now.x, now.y), now.x, now.y);
        }
        return;
    }
    for (int p = 0; p < 2; ++p) { driver[p].At(n); FillPad(S().p[p], from, driver[p].hold, driver[p].x, driver[p].y); }
}

// ---- out of play: the bubble ----
constexpr uint32_t JumpButtons = 0x3;   // A and B
constexpr uint32_t BubbleWait = 45;     // frames in a bubble before jumping brings him back
constexpr float FarApart = 1700.0f, TooFar = 2600.0f;
constexpr float WarpStep = 1200.0f;     // farther in one frame than anyone runs, jumps or falls: a pipe, a door, a warp box
bool Answer(CPU* c, int p, uint32_t question) {
    const uint32_t status = rd32(S().p[p].actor + StatusAt), table = Valid(status) ? rd32(status) : 0;
    if (!Valid(table) || !Code(rd32(table + 4 * question))) return false;
    const int before = who;
    who = p;
    const bool yes = Run(c, rd32(table + 4 * question), status) & 0xff;
    who = before;
    return yes;
}
uint32_t Graph(int p) { const uint32_t status = rd32(S().p[p].actor + StatusAt); return Valid(status) ? rd32(status + 8) : 0; }
void Place(int p, const float at[3]) {   // where a player is, in both places that hold it, and at rest
    const uint32_t trans = Trans(S().p[p].actor), property = Property(p);
    for (const uint32_t to : {trans, property}) if (Valid(to)) for (uint32_t k = 0; k < 3; ++k) SetFloat(to + 4 * k, at[k]);
    if (Valid(property)) for (uint32_t k = 0; k < 12; k += 4) SetFloat(property + 0x24 + k, 0.0f);
}
// Out of what he is doing (his death), into the action he is in when nothing happens; false: not possible
bool ToNormal(CPU* c, int p) {
    Player& me = S().p[p];
    const uint32_t graph = Graph(p), now = Valid(graph) ? rd32(graph) : 0;
    if (!Valid(now) || !Valid(me.normal)) return false;
    if (now != me.normal) {   // out of what he was doing (his death), as the graph goes from one action to another
        const uint32_t was = rd32(now + 4), next = rd32(me.normal + 4);
        const uint32_t leave = Valid(was) && Valid(rd32(was)) ? rd32(rd32(was) + ActionTeardown) : 0;
        const uint32_t enter = Valid(next) && Valid(rd32(next)) ? rd32(rd32(next) + ActionSetup) : 0;
        if (!Code(leave) || !Code(enter)) {
            std::fprintf(stderr, "[coop] the player's actions are not as expected (%08x, %08x): no bubble\n", leave, enter);
            return false;
        }
        const int before = who;
        who = p;
        Run(c, leave, was);
        wr32(graph, me.normal);
        Run(c, enter, next);
        who = before;
    }
    return true;
}
void ToBubble(CPU* c, int p, const char* why, bool died) {
    Player& me = S().p[p];
    if (!ToNormal(c, p)) return;
    // A hit while small stays noted (an object of his own, its +0x10), as the course starts over after it: he died again
    // each time he came back (found in 1-2, 2026-12-17).
    const uint32_t own = rd32(me.actor + 0x74);
    for (uint32_t k = 0; Valid(own) && k < 0xf8; k += 4) {
        const uint32_t part = rd32(own + k);
        if (Valid(part) && rd32(part) == FatalHitTable) g_mem[part + 0x10] = 0;
    }
    me.bubble = 1; me.dying = 0; me.since = S().frames;
    S().hold[p] = {};
    if (died) Run(c, TakeLife);
    std::fprintf(stderr, "[coop] frame %u: %s in a bubble (%s)\n", S().frames, Name(p), why);
}
void BubbleFrame(int p, uint32_t pressed) {   // in place of his movement
    const uint32_t other = Trans(S().p[1 - p].actor), mine = Trans(S().p[p].actor);
    if (!other || !mine || !InPlay(1 - p)) return;   // (both out: the course is about to start again)
    const uint32_t gone = S().frames - S().p[p].since;
    const float pull = std::min(1.0f, 0.05f + static_cast<float>(gone) * 0.01f);
    float at[3];
    for (uint32_t k = 0; k < 3; ++k) {
        const float to = Float(other + 4 * k) + (k == 1 ? 260.0f + 12.0f * static_cast<float>(SameMath::Sin(static_cast<double>(gone) * 0.12)) : 0.0f);
        at[k] = Float(mine + 4 * k) + (to - Float(mine + 4 * k)) * pull;
    }
    Place(p, at);
    if (gone < BubbleWait || !(pressed & JumpButtons)) return;
    S().p[p].bubble = 0;
    S().p[p].back = S().frames;
    std::fprintf(stderr, "[coop] frame %u: %s back in play\n", S().frames, Name(p));
}

// ---- a frame of the course ----
void FrameStart(CPU* c) {   // once, before the first player moves: the point between the two, and the one left behind
    State& s = S();
    ++s.frames;
    const uint32_t a = Trans(s.p[0].actor), b = Trans(s.p[1].actor);
    if (!a || !b || !Valid(s.between)) return;
    // A pipe, a door or a warp box takes one player far in one frame: the other comes along, in a bubble above him (found
    // on 2-Airship, 2026-12-17: Luigi went down the pipe to the boss's room, and Mario stayed in the room before it)
    const uint32_t at[2] = {a, b};
    float jump[2] = {0.0f, 0.0f};
    for (int p = 0; p < 2 && s.seen; ++p)
        for (uint32_t k = 0; k < 3; ++k) { const float d = Float(at[p] + 4 * k) - s.last[p][k]; jump[p] += d * d; }
    for (int p = 0; p < 2; ++p) {
        constexpr float Far = WarpStep * WarpStep;
        if (!(jump[p] > Far && jump[1 - p] < Far && InPlay(p) && !s.p[1 - p].dying)) continue;
        if (!s.p[1 - p].bubble) ToBubble(c, 1 - p, "brought along", false);
        if (s.p[1 - p].bubble) {
            const float above[3] = {Float(at[p]), Float(at[p] + 4) + 260.0f, Float(at[p] + 8)};
            Place(1 - p, above);
            s.p[1 - p].since = s.frames;
            std::fprintf(stderr, "[coop] frame %u: %s went far at once (%.0f): %s with him\n", s.frames, Name(p), std::sqrt(jump[p]), Name(1 - p));
        }
        s.apart = 0;
        break;
    }
    for (int p = 0; p < 2; ++p) for (uint32_t k = 0; k < 3; ++k) s.last[p][k] = Float(at[p] + 4 * k);
    s.seen = 1;
    const bool both = InPlay(0) && InPlay(1);
    const float far = both ? std::sqrt(Apart(s.p[0].actor, s.p[1].actor)) : 0.0f;
    s.share += std::clamp((both ? 0.5f : Lead() ? 1.0f : 0.0f) - s.share, -0.025f, 0.025f);
    for (uint32_t k = 0; k < 12; k += 4) SetFloat(s.between + k, Float(a + k) + (Float(b + k) - Float(a + k)) * s.share);
    s.widen += std::clamp(1.0f + 0.45f * std::clamp((far - 500.0f) / 1200.0f, 0.0f, 1.0f) - s.widen, -0.01f, 0.015f);
    s.apart = far > FarApart ? s.apart + 1 : 0;
    if (far < TooFar && s.apart < 45) return;
    // who leaves the other behind: the one moving away from him faster
    const uint32_t pa = Property(0), pb = Property(1);
    float away = 0;
    if (Valid(pa) && Valid(pb))
        for (uint32_t k = 0; k < 12; k += 4) away += (Float(pa + 0x24 + k) + Float(pb + 0x24 + k)) * (Float(a + k) - Float(b + k));
    ToBubble(c, away >= 0 ? 1 : 0, "left behind", false);
    s.apart = 0;
}
void SecondPad() {   // his buttons and circle pad (input.c's second pad, or what came over the network), as the game's pad
    uint32_t buttons;
    int x, y;
    if (nl_coop_second_input(&buttons, &x, &y)) {
        S().buttons = buttons;
        S().circle = static_cast<uint32_t>(x & 0xffff) | static_cast<uint32_t>(y) << 16;
    }
    const uint32_t from = FirstPad();
    if (!from) return;
    constexpr float Rim = 156.0f;   // (input.c CIRCLE_MAX)
    const float fx = std::clamp(static_cast<float>(static_cast<int16_t>(S().circle & 0xffff)) / Rim, -1.0f, 1.0f);
    const float fy = std::clamp(static_cast<float>(static_cast<int16_t>(S().circle >> 16)) / Rim, -1.0f, 1.0f);
    FillPad(S().p[1], from, PadBits(S().buttons, fx, fy), fx, fy);
}
// (a test) PWR_NL_COOP_WARP=<frame>:<x>,<y>,<z>[:<player>]/...: both players put there as that frame of the course comes
// (with a player, 1 or 2, him alone)
void Warp(CPU* c) {
    struct Spot { uint32_t frame; float at[3]; int only; };
    static const std::vector<Spot> spots = [] {
        std::vector<Spot> all;
        for (const char* e = std::getenv("PWR_NL_COOP_WARP"); e && *e; e = std::strchr(e, '/') ? std::strchr(e, '/') + 1 : nullptr) {
            Spot t{};
            if (std::sscanf(e, "%u:%f,%f,%f:%d", &t.frame, &t.at[0], &t.at[1], &t.at[2], &t.only) >= 4) all.push_back(t);
        }
        return all;
    }();
    static const std::vector<std::array<uint32_t, 3>> forms = [] {   // PWR_NL_COOP_FORM=<player>@<frame>:<form>/...
        std::vector<std::array<uint32_t, 3>> all;
        for (const char* e = std::getenv("PWR_NL_COOP_FORM"); e && *e; e = std::strchr(e, '/') ? std::strchr(e, '/') + 1 : nullptr) {
            std::array<uint32_t, 3> f{};
            if (std::sscanf(e, "%u@%u:%u", &f[0], &f[1], &f[2]) == 3) all.push_back(f);
        }
        return all;
    }();
    for (const auto& f : forms) if (S().frames == f[1]) f[0] == 2 ? GiveSecond(c, f[2]) : static_cast<void>(Run(c, SetForm, f[2]));
    for (const Spot& t : spots) {
        if (S().frames != t.frame) continue;
        const float second[3] = {t.at[0] + 100.0f, t.at[1], t.at[2]};
        if (t.only != 2) Place(0, t.at);
        if (t.only != 1) Place(1, t.only == 2 ? t.at : second);
        std::fprintf(stderr, "[coop] frame %u: %s put at %.0f %.0f %.0f\n", t.frame, t.only == 1 ? "player 1" : t.only == 2 ? "player 2" : "both",
                     t.at[0], t.at[1], t.at[2]);
    }
}
// In the bubble his movement still runs, with nothing pressed, and he is put back where the bubble is, at rest: with it
// skipped, his model stayed where he had been (the user saw Luigi's bubble not float over Mario, 2026-12-17: his place
// was right, his picture was not). What would reach him, hits and items, does not (PlayerHook); a death there is undone.
void HeldStill(CPU* c, int p, uint32_t pad) {
    const uint32_t at = Trans(S().p[p].actor);
    float spot[3] = {0.0f, 0.0f, 0.0f};
    for (uint32_t k = 0; at && k < 3; ++k) spot[k] = Float(at + 4 * k);
    uint8_t kept[PadBytes];
    const bool quiet = Valid(pad) && Valid(pad + PadBytes - 4);
    if (quiet) {
        std::memcpy(kept, g_mem + pad, PadBytes);
        for (const uint32_t o : {PadTrigger, PadRelease, PadHold, PadStick, PadStick + 4}) wr32(pad + o, 0);
    }
    who = p; moving = true;
    RunThis(c);
    who = 0; moving = false;
    if (quiet) std::memcpy(g_mem + pad, kept, PadBytes);
    if (Answer(c, p, Dying)) ToNormal(c, p);
    if (at) Place(p, spot);
}
void MovementHook(CPU* c) {
    if (!On() || who || moving) return;
    const uint32_t self = c->r[0];
    const int p = self == S().p[1].actor ? 1 : self == S().p[0].actor ? 0 : -1;
    if (p < 0) return;
    if (p == 0) {
        static const bool tell = script || std::getenv("PWR_NL_COOP_TELL");
        if (tell) Tell();
        if (script) ScriptFrame();
        FrameStart(c);
        Warp(c);
    } else if (!script) {
        SecondPad();
    }
    Player& me = S().p[p];
    if (me.bubble) {
        const uint32_t pad = p || script ? me.pad : FirstPad();
        BubbleFrame(p, pad ? rd32(pad + PadTrigger) : 0);
        if (me.bubble) return HeldStill(c, p, pad);
    }
    who = p; moving = true;
    RunThis(c);
    who = 0; moving = false;
    if (!me.normal && Answer(c, p, OnGround)) me.normal = rd32(Graph(p));
    if (!nearest) {   // held by the one whose message he took last, until he is let go
        const uint32_t graph = Graph(p), node = Valid(graph) ? rd32(graph) : 0, act = Valid(node) ? rd32(node + 4) : 0;
        const bool held = Valid(act) && rd32(act) == Held;
        if (held && !S().hold[p].holder) S().hold[p].holder = S().hold[p].from;
        if (!held) S().hold[p].holder = 0;
        if (S().hold[p].holder) Tie(S().hold[p].holder, p, TieHeld);
    }
    const bool dying = Answer(c, p, Dying);
    // Dead as he comes back: the bubble, above the other one, was in a ceiling (1-2's cave), which crushed him. He comes
    // back where the other one stands instead, where there is room for a player.
    if (dying && !me.dying && me.back && S().frames - me.back < 4 && InPlay(1 - p) && ToNormal(c, p)) {
        const uint32_t other = Trans(S().p[1 - p].actor);
        const float at[3] = {Float(other), Float(other + 4) + 5.0f, Float(other + 8)};
        Place(p, at);
        return;
    }
    if (dying && !me.dying) {
        me.dying = 1;
        if (InPlay(1 - p)) ToBubble(c, p, "he died", true);
        else std::fprintf(stderr, "[coop] frame %u: %s died, the last in play\n", S().frames, Name(p));
    } else if (!dying) {
        me.dying = 0;
    }
}
// A player's other functions, called by whoever: run as him; nothing reaches him in the bubble.
void PlayerHook(CPU* c) {
    if (!On()) return;
    const uint32_t self = c->r[0];
    const int p = self == S().p[1].actor ? 1 : self == S().p[0].actor ? 0 : -1;
    if (p < 0) return;
    // (in the bubble his own control still runs as his movement goes on, HeldStill: it moves his model; hits and
    // messages never reach him)
    if (S().p[p].bubble && !(c->r[15] == Control && moving && who == p)) return Answered(c, 0);
    if (p == who && (who || moving || nearest)) return;
    const int before = who;
    const bool own = moving, message = c->r[15] == ReceiveMsg;
    who = p; moving = own || !nearest;
    RunThis(c);
    who = before; moving = own;
    if (message && !nearest && asking && !who && !moving && (c->r[0] & 0xff)) {
        S().hold[p].from = asking;
        Tie(asking, p, Binds(asking) ? TieHeld : TieAnswer);
    }
}
// PWR_NL_COOP_TELL: each new contact between a player and an object (their classes' tables, their sensors' names)
bool told;
void ToldTouch(uint32_t host, uint32_t sensor, uint32_t their, uint32_t other) {
    const int p = PlayerOf(their) >= 0 ? PlayerOf(their) : PlayerOf(host);
    if (p < 0 || PlayerOf(host) == PlayerOf(their)) return;
    static struct { uint32_t key, frame; } seen[64];
    const uint32_t key = sensor * 31 + other, n = S().frames;
    auto& slot = seen[(key >> 4) % 64];
    const bool fresh = slot.key != key || n - slot.frame > 3;
    slot = {key, n};
    const auto name = [](uint32_t s) { const uint32_t a = rd32(s); return Valid(a & ~3u) ? reinterpret_cast<const char*>(g_mem + a) : "?"; };
    if (fresh) std::fprintf(stderr, "[coop] frame %u: touch: %08x (%.20s) and %08x (%.20s), %s, deals with %d\n", n, rd32(host), name(sensor), rd32(their), name(other), Name(p), TiedTo(PlayerOf(host) >= 0 ? their : host) + 1);
}
// The collision pass, as the game does it, with the player known whose sensor touches the actor's
void SensorHook(CPU* c) {
    if (!On() || nearest) return;
    const uint32_t keeper = c->r[0];
    const int before = touching;
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(rd32(keeper + 4)); ++i) {
        const uint32_t sensor = rd32(rd32(keeper + 8) + 4 * i);
        for (uint32_t j = 0; j < rd16(sensor + 0x1a); ++j) {
            const uint32_t other = rd32(rd32(sensor + 0x1c) + 4 * j), host = rd32(sensor + 0x28), their = rd32(other + 0x28);
            if (g_mem[their + 0x54]) continue;   // (dead)
            const int mine = PlayerOf(host), theirs = PlayerOf(their);
            if (theirs >= 0 && mine < 0 && InPlay(theirs)) {
                touching = theirs;
                if (!Named(other, "Eye") && !Binds(host)) Tie(host, theirs, TieTouch);   // (Eye: what a player looks at, far around him)
            }
            if (mine >= 0 && InPlay(mine) && !Named(sensor, "Eye") && !Binds(their)) Tie(their, mine, TieTouch);
            Run(c, rd32(rd32(host) + 0x30), host, sensor, other);
            touching = before;
            if (told) ToldTouch(host, sensor, their, other);
        }
    }
    Answered(c, 0);
}
// A warp box or a pole that holds one player already doesn't take the other: World 1-3's pink box took both, knew only the
// one who came in last, and the first never came out again (#49).
bool HoldsOther(uint32_t actor, int p) {
    const auto& other = S().hold[1 - p];
    return actor && (other.holder == actor || (other.from == actor && other.began && S().frames - other.began < 4));
}
void HoldHook(CPU* c) {   // a player's sensor (r1) asks an object's (r0) to take hold of him, or tells it to begin
    if (!On() || nearest) return;
    const uint32_t actor = Valid(c->r[0]) ? rd32(c->r[0] + 0x28) : 0;
    const int p = Valid(c->r[1]) ? PlayerOf(rd32(c->r[1] + 0x28)) : -1;
    if (p < 0) return;
    if (HoldsOther(actor, p)) return Answered(c, 0);
    if (c->r[15] == BeginHold) { S().hold[p].from = actor; S().hold[p].began = S().frames; }
}
// A trampoline or a note block counts that someone stands on it, not who, and then throws up whoever touches it: the one
// beside or under it jumped as the other landed (#46).
void StandHook(CPU* c) {   // its receiveMsg: r1 the message, r2 the sender's sensor
    if (!On() || nearest || (c->r[1] != MsgStand && c->r[1] != MsgMayHold)) return;
    const int p = Valid(c->r[2]) ? PlayerOf(rd32(c->r[2] + 0x28)) : -1;
    if (p < 0) return;
    State& s = S();
    auto* at = &s.stood[0];
    for (auto& t : s.stood) {
        if (t.actor == c->r[0]) { at = &t; break; }
        if (std::max(t.at[0], t.at[1]) < std::max(at->at[0], at->at[1])) at = &t;   // (else the one longest ago)
    }
    const bool known = at->actor == c->r[0];
    if (c->r[1] == MsgStand) {
        if (!known) *at = {c->r[0], {0, 0}};
        at->at[p] = s.frames;
        return;
    }
    const auto lately = [&](int q) { return known && at->at[q] && s.frames - at->at[q] < 4; };   // (it counts three frames)
    if (lately(1 - p) && !lately(p)) Answered(c, 0);
}
void NerveHook(CPU* c) {   // an actor goes into another state in a player's code, or as he touches it: it deals with him
    if (!On() || nearest || (!who && !moving && touching < 0)) return;
    const int p = touching >= 0 ? touching : who;
    const bool binds = Valid(c->r[0]) && Binds(c->r[0]);   // (it takes hold of him by this: Held)
    if (binds) S().hold[p].from = c->r[0];
    Tie(c->r[0], p, binds ? TieHeld : TieAnswer);
}
// PWR_NL_COOP_TELL: code that asks for the player while no object is known to ask, once for each way there
void ToldNobody(CPU* c) {
    static std::vector<uint32_t> seen;
    uint32_t way[6] = {c->r[14]}, key = c->r[14];
    int n = 1;
    for (uint32_t a = c->r[13]; a < c->r[13] + 0x180 && n < 6; a += 4)
        if (const uint32_t w = rd32(a); Code(w & ~1u) && (rd32((w & ~3u) - 4) >> 24 & 0xF) >= 0xA) { way[n++] = w; key = key * 31 + w; }
    if (std::find(seen.begin(), seen.end(), key) != seen.end() || seen.size() > 400) return;
    seen.push_back(key);
    std::fprintf(stderr, "[coop] frame %u: nobody asks: %06x %06x %06x %06x %06x %06x\n", S().frames, way[0], way[1], way[2], way[3], way[4], way[5]);
}
void ActorHook(CPU* c) {   // any other actor moves: it is the one asking until it is done
    const uint32_t self = c->r[0];
    if (told && On() && S().frames % 10 == 0) {   // PWR_NL_COOP_WATCH=<class table, hex>: where its actors are (a test)
        static const uint32_t watch = [] { const char* e = std::getenv("PWR_NL_COOP_WATCH"); return e ? static_cast<uint32_t>(std::strtoul(e, nullptr, 16)) : 0u; }();
        if (const uint32_t at = watch && rd32(self) == watch ? Trans(self) : 0)
            std::fprintf(stderr, "[coop] watch %u: %08x at %.0f %.0f %.0f, deals with %d\n", S().frames, self, Float(at), Float(at + 4), Float(at + 8), TiedTo(self) + 1);
    }
    if (!On() || asking || who || moving || self == S().p[0].actor || self == S().p[1].actor) return;
    asking = self;
    RunThis(c);
    asking = 0;
}

uint32_t Form(int p) {   // 0 as he starts, 1 small, 2 fire, 3 the tail, 4 boomerang, 5 the statue, 6 the white suit
    const uint32_t own = rd32(S().p[p].actor + 0x74), director = Valid(own) ? rd32(own + 0x40) : 0;
    return Valid(director) ? rd32(director + 4) : 0;
}
void GiveSecond(CPU* c, uint32_t form) {
    const int before = who;
    who = 1;
    Run(c, SetForm, form);
    who = before;
}
void KeepFormHook(CPU* c) {   // each his own: the first's was the one's still in play, with him in a bubble
    if (!On()) return;
    const uint32_t form = Form(1);
    const uint16_t file = K().magic == KeptMagic ? K().file : 0;
    K() = {KeptMagic, static_cast<uint16_t>(form == 6 ? 3 : form > 6 ? 0 : form), file};   // (the white suit as the plain one)
    Run(c, NoteForm, Form(0));
    std::fprintf(stderr, "[coop] the forms they keep: %u, %u\n", Form(0), K().record);
    Answered(c, 0);
}
void FileFormHook(CPU*) { if (K().magic == KeptMagic) K().file = K().record; }
void FileNoneHook(CPU*) { if (K().magic == KeptMagic) K().file = 0; }
void ForgetFormsHook(CPU*) { if (K().magic == KeptMagic) K().record = K().file; }
void GiveFormHook(CPU* c) {   // (the first player's follows, in the game's own call)
    if (!On() || who || K().magic != KeptMagic) return;
    const uint32_t record = Run(c, FormRecord);
    const uint32_t form = Valid(record) && rd32(record + 0x20) ? K().record : K().file;
    if (form <= 5) GiveSecond(c, form);
}

// The heap a course's files are in has a size of its own for each course (GameSystemDataTable, 7 to 11.5 MB), made for one
// brother's files: the other's (1.3 MB) did not fit beside the largest courses'. The game has the memory for it (kernel.c:
// 96 MB in place of 64).
GameAddrOnce MakeHeap{0x2911e0}, CourseFiles{0x24f454};
constexpr uint32_t MoreFiles = 2u << 20;   // (the call for that heap returns there)
void HeapHook(CPU* c) {   // (r1: its size)
    if (!wanted.load() || c->r[14] != CourseFiles) return;
    c->r[1] += MoreFiles;
    std::fprintf(stderr, "[coop] %.1f MB for the course's files, both brothers'\n", c->r[1] / 1048576.0);
}

void RegisterHook(CPU* c) {   // a scene registers its player: in a course, a second one is made first
    if (who) return;
    State& s = S();
    const uint32_t first = c->r[0];
    std::memset(&s, 0, sizeof s);
    if (!wanted.load() || c->r[14] != CourseRegisters || !Valid(first)) return;
    const uint32_t scene = c->r[6], info = c->r[13] + CourseInfo;
    const uint32_t named = Valid(scene) ? rd32(scene + 0x20) : 0, name = Valid(named) ? rd32(named + 8) : 0;
    const uint32_t second = Run(c, New, PlayerSize, scene), between = Run(c, New, 12, scene);
    const uint32_t pads[2] = {Run(c, New, PadBytes, scene), Run(c, New, PadBytes, scene)};
    if (!Valid(second) || !Valid(between) || !Valid(pads[0]) || !Valid(pads[1])) {
        std::fprintf(stderr, "[coop] no memory for a second player: this course has one\n");
        return;
    }
    const bool first_luigi = Run(c, IsLuigi) & 0xff;   // (the file's brother: the first player's)
    const CPU at = *c;
    const uint32_t mine = (at.r[13] - 0x20) & ~7u;   // (12 bytes of the stack: what the player is set up with)
    c->r[13] = mine - 0x20;
    who = 1;
    Run(c, Construct, second, name);
    Run(c, InitInfo, mine);
    s.p[0].actor = first; s.p[1].actor = second;
    s.p[0].pad = pads[0]; s.p[1].pad = pads[1];
    s.between = between; s.share = 0.5f; s.widen = 1.0f;
    s.brothers = twin ? 3 : first_luigi ? 2 : 1;
    s.magic = Magic;   // (from here on the accessor answers with him in his own setup)
    Run(c, rd32(rd32(second) + InitSpecial), second, info, mine);
    who = 0;
    *c = at;
    if (const uint32_t start = Trans(second)) {
        const float beside[3] = {Float(start) + 100.0f, Float(start + 4), Float(start + 8)};
        Place(1, beside);
    }
    if (script) ScriptStart();
    std::fprintf(stderr, "[coop] a second player made: %08x beside %08x\n", second, first);
}

}  // namespace

// Two players or one, from the next course on (the settings; the network's session)
static std::atomic<int> setting{0}, session{0};
static void Want() {
    static const char* const test = std::getenv("PWR_NL_COOP");
    const bool now = setting.load() || session.load() || test;
    if (wanted.exchange(now) != now) std::fprintf(stderr, "[coop] two players: %s\n", now ? "on, from the next course" : "off");
    NL::Presentation::coop = now;   // (the view stays 16:9: the same for both, and what their camera is made for)
}
extern "C" void video_coop_first_pad(void);   // video.c
extern "C" void nl_coop_want(int on) { setting = on; Want(); }
extern "C" void nl_coop_session(int on) {
    if (session.exchange(on) == on) return;
    Want();
    if (!on) NL::GetOverlay().GetPlayerSettings().Publish();   // (the player's own cheats and view again)
}
// The host's rules, as both copies play by them: the cheats (bits 0-23) and the damage settings (their choices' places:
// taken at bit 24, dealt at bit 28)
template <std::size_t N>
uint32_t Choice(const std::array<int, N>& choices, int percent) {
    for (std::size_t i = 0; i < N; ++i) if (choices[i] == percent) return static_cast<uint32_t>(i);
    for (std::size_t i = 0; i < N; ++i) if (choices[i] == 100) return static_cast<uint32_t>(i);
    return 0;
}
extern "C" uint32_t nl_coop_rules(void) {
    namespace C = NL::Cheats;
    return (C::enabled.load() & 0x00FFFFFFu) | Choice(C::DamageTakenChoices, C::damage_taken.load()) << 24 |
           Choice(C::DamageDealtChoices, C::damage_dealt.load()) << 28;
}
// Held on both: from before the game across runs its first frame (coop_net.c), then each frame. What the player's own
// settings would change in the game (the camera zoom, the culling) is the same for both too; the settings applied again
// meanwhile leave these alone (overlay.cpp Publish, nl_coop_holding).
extern "C" void nl_coop_rules_hold(uint32_t rules) {
    namespace C = NL::Cheats;
    C::enabled = rules & 0x00FFFFFFu;
    C::damage_taken = C::DamageTakenChoices[std::min<std::size_t>(rules >> 24 & 7, C::DamageTakenChoices.size() - 1)];
    C::damage_dealt = C::DamageDealtChoices[std::min<std::size_t>(rules >> 28 & 7, C::DamageDealtChoices.size() - 1)];
    NL::Presentation::zoom = 1.f;
    NL::Presentation::wide_culling = true;
}
extern "C" int nl_coop_holding(void) { return session.load(); }   // an online session is on: its rules, not the player's
extern "C" int nl_coop_wanted(void) { return wanted.load(); }
extern "C" void nl_coop_scene(int kind) {
    if (kind == NL_SCENE_MAP || kind == NL_SCENE_TITLE) video_coop_first_pad();
    if (installed && kind == NL_SCENE_TITLE) K() = {};   // (another file may be chosen there)
    if (!installed || !On() || (kind != NL_SCENE_MAP && kind != NL_SCENE_TITLE)) return;
    std::memset(&S(), 0, sizeof(State));   // (the course's objects are gone, the players with them)
    std::fprintf(stderr, "[coop] the course is over\n");
}
extern "C" int nl_coop_playing(void) { return installed && On(); }
// A bubble, for the screen to say (the overlay): 0 player p is not in one; 1 he is; 2 jumping brings him back by now.
// `name`: Mario or Luigi (Player 1 or 2 when not known).
extern "C" int nl_coop_bubble(int p, const char** name) {
    if (!installed || !On() || p < 0 || p > 1 || !S().p[p].bubble) return 0;
    const uint32_t b = S().brothers;
    if (name) *name = b == 1 ? (p ? "Luigi" : "Mario") : b == 2 ? (p ? "Mario" : "Luigi") : p ? "Player 2" : "Player 1";
    return S().frames - S().p[p].since >= BubbleWait ? 2 : 1;
}
// The camera's view, 1 the game's: wider as the players part (nl/camera_fov.cpp)
extern "C" float nl_coop_widen(void) { return installed && On() ? std::clamp(S().widen, 1.0f, 1.5f) : 1.0f; }
extern "C" void nl_coop_loaded(void) {   // a save state was loaded: its own players are in it
    if (installed && !MoreRoom()) std::fprintf(stderr, "[coop] the lists' rooms are not where they were after a save state\n");
}

extern "C" void nl_coop_install(void) {
    if (const char* s = std::getenv("PWR_NL_COOP_SCRIPT")) script = static_cast<uint32_t>(std::strtoul(s, nullptr, 0));
    for (const char* e = std::getenv("PWR_NL_COOP_KEYS"); e && *e; e = std::strchr(e, '/') ? std::strchr(e, '/') + 1 : nullptr) {
        Key k{};
        if (std::sscanf(e, "%d@%u:%x:%f:%f", &k.player, &k.frame, &k.hold, &k.x, &k.y) == 5) keys.push_back(k);
    }
    if (!keys.empty()) script = 1;
    nearest = std::getenv("PWR_NL_COOP_NEAREST") != nullptr;
    told = std::getenv("PWR_NL_COOP_TELL") != nullptr;
    if (const char* t = std::getenv("PWR_NL_COOP")) twin = std::atoi(t) == 2;
    // the class's table has the functions hooked; a push at the start of the two that answer
    if (rd32(PlayerTable + 0x1c) != Movement || rd32(PlayerTable + 0x4c) != Control || rd32(PlayerTable + 0x30) != AttackSensor ||
        rd32(PlayerTable + 0x34) != ReceiveMsg || rd32(SensorPass) != 0xE92D41F0u || rd32(Register) != 0xE92D4010u || rd32(GetPlayer + 4) != 0xE92D4010u || !MoreRoom()) {
        std::fprintf(stderr, "[coop] the player's code is not where it was expected: no second player\n");
        wanted = false;
        return;
    }
    bool ok = rt_add_call_hook(MakeHeap, HeapHook) && rt_add_call_hook(Register, RegisterHook) && rt_add_call_hook(Movement, MovementHook) && rt_add_call_hook(ActorMovement, ActorHook);
    ok = ok && rt_add_call_hook(SensorPass, SensorHook) && rt_add_call_hook(SetNerve, NerveHook);
    ok = ok && rt_add_call_hook(MayHold, HoldHook) && rt_add_call_hook(BeginHold, HoldHook);
    ok = ok && rt_add_call_hook(KeepForm, KeepFormHook) && rt_add_call_hook(GiveForm, GiveFormHook) && rt_add_call_hook(FileForm, FileFormHook) && rt_add_call_hook(FileNone, FileNoneHook) &&
         rt_add_call_hook(ForgetForms, ForgetFormsHook) && rt_add_call_hook(ForgetForms2, ForgetFormsHook);
    for (const uint32_t f : Stands) ok = ok && Rel(f) && rt_add_call_hook(Rel(f), StandHook);
    for (const uint32_t f : {Rel(Control.usa), Rel(AttackSensor.usa), Rel(ReceiveMsg.usa)}) ok = ok && rt_add_call_hook(f, PlayerHook);
    ok = ok && rt_add_call_hook(GetPlayer, [](CPU* c) {
        if (!On()) return;
        if (told && !who && !moving && !asking && touching < 0) ToldNobody(c);
        Answered(c, Meant());
    });
    ok = ok && rt_add_call_hook(GetPlayerPos, [](CPU* c) {
        if (On() && S().frames && !who && !moving && !asking && CameraAsks(c->r[14])) Answered(c, S().between);
    });
    // The pad of the player whose code asks, or of the one the actor asking deals with (a pole's: #60); the first
    // player's is the game's own, unless a script drives him.
    ok = ok && rt_add_call_hook(GetPad, [](CPU* c) {
        if (!On()) return;
        const int p = who ? 1 : !nearest && !moving && (asking || touching >= 0) && Meant() == S().p[1].actor ? 1 : 0;
        if (p || (script && S().frames)) Answered(c, S().p[p].pad);
    });
    ok = ok && rt_add_call_hook(IsLuigi, [](CPU* c) {   // the second player is the other brother than the file's
        if (!who || twin) return;
        who = 0;
        const uint32_t luigi = Run(c, IsLuigi);
        who = 1;
        Answered(c, !(luigi & 0xff));
    });
    installed = ok;
    if (!ok) std::fprintf(stderr, "[coop] no room for its hooks: no second player\n");
    else nl_coop_want(wanted.load());
}
