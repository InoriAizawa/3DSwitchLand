#pragma once

#include "Item/ItemType.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockEmpty;
class BlockStateCoin10;
class BlockStateCoinRandom10;
class BlockStateItem;
class BlockStateItemNrvCoin10;
class BlockStateItemNrvCoinRandom10;
class PropellerBlock;
struct S_00178600;
struct S_00178600_;
struct S_00178600__0;
class SnowCover;
namespace al { class ActorInitInfo; }
namespace al { class FunctorBase; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x10 bytes, as far as is known
struct S_00178600_
{
    S_00178600__0* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
struct S_00178600__0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x24 bytes, as far as is known
struct S_00178600
{
    u8 unk0[0x18];
    s32 unk18; // 18
    u8 unk1C[0x4];
    s32 unk20; // 20
};

// The part of a block that gives its item: one item, or coins for as long as it is hit.
// 0x48 bytes
class BlockStateItem : public al::NerveStateBase
{
public:
    BlockStateItem(al::LiveActor* actor, const al::ActorInitInfo& info, const sead::SafeString& name, bool isUseBlockEmpty, bool isIgnoreClippingTrans); // 0026884C
    virtual void init(); // 00146EC4 v0C
    void appearItem(bool isHipDrop); // 00146B68
    bool tryHit(bool isHipDrop); // 00146DF8
    bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00268BDC
    void setAppearFunctor(const al::FunctorBase& functor); // 00146EA4
    void appearCoinCountUp(); // 00146D80
    bool isEnd(); // 00327694
    void appearEmptyBlock(); // 00213650

    al::LiveActor* mActor; // C
    ItemType mItemType; // 10
    BlockEmpty* mBlockEmpty; // 14
    PropellerBlock* mPropellerBlock; // 18
    al::FunctorBase* mAppearFunctor; // 1C
    BlockStateCoin10* mStateCoin10; // 20
    BlockStateCoinRandom10* mStateCoinRandom10; // 24
    bool mIsHitByRolling; // 28
    u8 unk29[0x3];
    s32 mAppearDir; // 2C
    bool mIsAppearForward; // 30
    u8 unk31[0x3];
    const char* mAppearSeName; // 34
    sead::Vector3f mClippingTrans; // 38
    SnowCover* mSnowCover; // 44
};

extern u8 data_003D5BBC[];
extern BlockStateItemNrvCoin10 sBlockStateItemNrvCoin10;
extern BlockStateItemNrvCoinRandom10 sBlockStateItemNrvCoinRandom10;
