#pragma once

#include "Item/IUseCoinObserver.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CoinRailGenerator;
struct S_C_003CD078_60_0;
struct S_C_003CD078_70;
namespace al { class ActorInitInfo; }
namespace al { class LiveActorGroup; }

// 0x4 bytes, as far as is known
struct S_C_003CD078_70
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_C_003CD078_60_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Moves along a rail and leaves coins behind it, which disappear after a while.
// 0x88 bytes
class CoinRailGenerator : public al::MapObjActor, public IUseCoinObserver
{
public:
    CoinRailGenerator(const sead::SafeString& name); // 0017B30C
    virtual void init(const al::ActorInitInfo& info); // 0017AFDC v04
    virtual void control(); // 0017B2B8 v4C
    virtual void onGetCoin(); // v60
    virtual void onDisappearCoin() {} // 00377378 for its second parent, v64
    void generateByStageSwitch(); // 0017B260
    void generateCoin(); // 0017AE88

    al::LiveActorGroup* mCoinGroup; // 64
    f32 mMoveSpeed; // 68
    f32 mInterval; // 6C
    s32 mGeneratedNum; // 70
    s32 mLifeTime; // 74
    sead::Quatf mStartQuat; // 78
};

extern u8 data_003D5CAC[];
