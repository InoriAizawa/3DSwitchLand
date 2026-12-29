#pragma once

#include "Library/Audio/BgmLine.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_003409A4;
namespace al { class BgmLineInfo; }
namespace al { class BgmLineNoteObj; }
namespace al { class BgmPlayParamList; }
namespace nw { namespace snd { namespace internal { namespace driver { class SoundThreadLock; } } } }

// 0x4 bytes, as far as is known
struct S_003409A4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
class nw::snd::internal::driver::SoundThreadLock
{
public:
    ~SoundThreadLock(); // 0021494C

    s32 unk0; // 0
};

// The music of the note blocks: every note taken lets it play one measure further.
// 0x30 bytes
class al::BgmLineNoteObj : public al::BgmLine
{
public:
    BgmLineNoteObj(al::BgmLineInfo* info, al::BgmPlayParamList* playParamList); // 001BEF88
    virtual void update(); // 001BEED8 v0C
    s32 getTick(); // 00336D14
    void start(const char* name); // 001BEEA0
    void playNote(s32 noteIndex, f32 tempoRate); // 001EA67C
    void setTempoRate(f32 tempoRate); // 001EA720
    void startFromTick(s32 tick); // 001EA728

    s32 mRestNoteNum; // 28
    s32 mNoteIndex; // 2C
};
