#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CourseSelectBGNrvWait;
struct S_00265320;
struct S_00265320_34;
namespace al { class LayoutActor; }
namespace al { class NerveKeeper; }

// 0x50 bytes, as far as is known
struct S_00265320
{
    u8 unk0[0x30];
    s32 unk30; // 30
    S_00265320_34* unk34; // 34
    u8 unk38[0x15];
    u8 unk4D; // 4D
    u8 unk4E[0x2];
};

// 0x20 bytes, as far as is known
struct S_00265320_34
{
    f32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
};

// 0x4 bytes, as far as is known
class CourseSelectBGNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035C72C v00

};

namespace al { void setPaneTexture(al::LayoutActor* layout, const sead::SafeString& paneName, s32 texture); } // 00265320
namespace rp { void setPaneCounterTime(al::LayoutActor* layout, const char* paneName, s32 time); } // 002653D8
