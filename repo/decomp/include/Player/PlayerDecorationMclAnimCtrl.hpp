#pragma once

#include "Types.hpp"

class PlayerDecoration;
class PlayerDecorationMclAnimCtrl;
class PlayerDecorationMclAnimInfo;
class PlayerModel;
struct S_002A3668_0;
struct S_002A3668_8;
struct S_002A3668_8_8;
namespace al { class LiveActor; }

// 0xc bytes, as far as is known
class PlayerDecorationMclAnimInfo
{
public:
    const char* mAnimName; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_002A3668_8
{
    u8 unk0[0x8];
    S_002A3668_8_8* unk8; // 8
};

// 0x14 bytes, as far as is known
struct S_002A3668_8_8
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x28 bytes, as far as is known
struct S_002A3668_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// Lets a hand or the tail change color with the player.
// 0x10 bytes
class PlayerDecorationMclAnimCtrl
{
public:
    PlayerDecorationMclAnimCtrl(PlayerDecoration* decoration, PlayerModel* playerModel); // 0018A628
    virtual void init(); // 0018A568 v00
    virtual void update(); // 0018A56C v04

    PlayerDecoration* mDecoration; // 4
    PlayerModel* mPlayerModel; // 8
    PlayerDecorationMclAnimInfo* mAnimInfo; // C
};

namespace al { void clearMclAnim(al::LiveActor* actor); } // 001CE214
