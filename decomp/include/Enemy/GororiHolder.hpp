#pragma once

#include "Library/Scene/ISceneObjTypes.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class Gorori;
class GororiHolder;
struct S_0030506C_0;
struct S_C_003C711C_10;
struct S_C_003C711C_8;
namespace al { class ActorInitInfo; }

// 0x1c bytes, as far as is known
struct S_0030506C_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_C_003C711C_10
{
    Gorori* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003C711C_8
{
    u8 unk0[0x4];
};

// Keeps the rolling rocks of one size, so that generators take a free one from it.
// 0x14 bytes
class GororiHolder : public al::ISceneObj
{
public:
    GororiHolder(s32 num, bool isBig, const al::ActorInitInfo& info); // 0013A0A8
    Gorori* getFreeGorori(); // 0025F9DC

    bool mIsBig; // 4
    u8 unk5[0x3];
    sead::PtrArrayImpl mGororis; // 8
};
