#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Gorori;
class GororiHolder;
namespace al { class ActorInitInfo; }

// Lets out rolling rocks, straight ahead, from above or (the searching kind) toward the player.
// 0x84 bytes
class GororiGenerator : public al::MapObjActor
{
public:
    GororiGenerator(const sead::SafeString& a1); // 0015D824
    virtual void init(const al::ActorInitInfo& info); // 0015D31C v04
    bool tryAddCoin(); // 0015D300
    void stop(); // 0015D6E0
    void start(); // 0015D6F4

    GororiHolder* mGororiHolder; // 60
    Gorori* mGorori; // 64
    s32 mInterval; // 68
    s32 mSearchTime; // 6C
    f32 mGororiSpeed; // 70
    f32 mGororiRadius; // 74
    s32 mAppearedCoinNum; // 78
    f32 mShadowDistance; // 7C
    bool mIsRequestStart; // 80
    bool mIsRequestStop; // 81
    bool mIsAlwaysInvalidClipping; // 82
    u8 unk83[0x1];
};
