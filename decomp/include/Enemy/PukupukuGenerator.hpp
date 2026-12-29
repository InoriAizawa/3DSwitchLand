#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }
namespace al { class LiveActorGroup; }

// Sends Cheep Cheeps along a rail one after another while its switch is on; only three of them leave a coin.
// 0x74 bytes
class PukupukuGenerator : public al::MapObjActor
{
public:
    PukupukuGenerator(const sead::SafeString& name); // 001846CC
    virtual void init(const al::ActorInitInfo& info); // 0018441C v04
    void appearCoinByBlowDown(al::LiveActor* actor, EnemyStateBlowDown* state); // 00184374
    void appearCoin(al::LiveActor* actor); // 001843B4
    void stopBySwitch(); // 001843EC
    void startBySwitch(); // 00184698

    al::LiveActorGroup* mPukupukuGroup; // 60
    s32 mInterval; // 64
    f32 mMoveSpeed; // 68
    s32 mCoinNum; // 6C
    bool mIsStartAppear; // 70
    u8 unk71[0x3];
};
