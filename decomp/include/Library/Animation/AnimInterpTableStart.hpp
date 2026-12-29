#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001D944C_0;
struct S_001D944C__0;
namespace al { class AnimInterpTable; }
namespace nw { namespace gfx { class Skeleton; } }
namespace nw { namespace os { class IAllocator; } }
namespace sead { class StrTreeMap; }

// How many frames one animation takes to blend into another, from the model's AnimInterp file.
// 0x1c bytes, as far as is known
class al::AnimInterpTable
{
public:
    AnimInterpTable(nw::os::IAllocator* allocator, s32 jointNum, nw::gfx::Skeleton* skeleton); // 001D9564
    void init(const char* archivePath); // 001D9080
    void cancelInterp(); // 001D943C
    void update(); // 001D9550
    bool interpJoint(sead::Matrix34f* transform, s32 jointIndex); // 001D8D84
    void startInterp(nw::gfx::Skeleton* skeleton, const char* animName, const char* previousAnimName); // 001D944C

    u8 unk0[0x4];
    sead::StrTreeMap* mInterpFrames; // 4
    u8 unk8[0x4];
    s32 mRestInterpFrame; // C
    s32 mInterpFrameMax; // 10
    s32 mDefaultInterpFrame; // 14
    u8 unk18[0x4];
};

// 0x10 bytes, as far as is known
struct S_001D944C__0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
struct S_001D944C_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};
