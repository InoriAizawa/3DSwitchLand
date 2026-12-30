#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "MapObj/BlockQuestionFlyingType.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockEmpty;
class BlockQuestionFlying;
class BlockQuestionFlyingNrvAppear;
class BlockQuestionFlyingNrvAppearItem;
class BlockQuestionFlyingNrvEnd;
class BlockQuestionFlyingNrvMove;
class BlockQuestionFlyingNrvWait;
class BlockStateItem;
class BlockStateRoulette;
class BlockStateRouletteNrvEnd;
class BlockStateRouletteNrvRoulette;
struct S_002CF4E4;
struct S_C_003CE45C_74;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class IUseStageSwitch; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003CE45C_74
{
    u8 unk0[0x4];
};

// 0x60 bytes, as far as is known
struct S_002CF4E4
{
    u8 unk0[0x18];
    sead::Vector3f unk18; // 18
    u8 unk24[0xc];
    sead::Vector3f unk30; // 30
    sead::Vector3f unk3C; // 3C
    sead::Vector3f unk48; // 48
    sead::Vector3f unk54; // 54
};

// The winged blocks that fly along a rail: with one item, or as a roulette.
// 0x78 bytes
class BlockQuestionFlying : public al::MapObjActor
{
public:
    BlockQuestionFlying(const sead::SafeString& name); // 0018C020
    virtual void init(const al::ActorInitInfo& info); // 0018BC68 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0018BC3C v34
    virtual void control(); // 0018BFA8 v4C

    BlockStateItem* mStateBlockItem; // 60
    BlockStateRoulette* mStateRoulette; // 64
    BlockEmpty* mBlockEmpty; // 68
    f32 mSpeed; // 6C
    BlockQuestionFlyingType mType; // 70
    s32 mTimer; // 74
};

namespace rp { bool isAppearByMissNum(s32 checkpointIndex, s32 interval); } // 0016BBC8
namespace al { bool isOnStageSwitchAppear(al::IUseStageSwitch* user); } // 001D2C80
namespace al { bool isVisAnimOneTime(al::LiveActor* actor, const char* animName); } // 001D2CD0
namespace rp { void appearItemSuperStar(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 002CF4E4
namespace rp { void appearCountUpCoin_002D0DCC(al::LiveActor* actor, const sead::Vector3f& trans); } // 002D0DCC

extern BlockQuestionFlyingNrvAppear sBlockQuestionFlyingNrvAppear;
extern BlockQuestionFlyingNrvWait sBlockQuestionFlyingNrvWait;
extern BlockQuestionFlyingNrvMove sBlockQuestionFlyingNrvMove;
extern BlockQuestionFlyingNrvAppearItem sBlockQuestionFlyingNrvAppearItem;
extern BlockQuestionFlyingNrvEnd sBlockQuestionFlyingNrvEnd;
extern BlockStateRouletteNrvRoulette sBlockStateRouletteNrvRoulette;
extern BlockStateRouletteNrvEnd sBlockStateRouletteNrvEnd;
extern sead::Vector3f sBlockQuestionLongCoinOffsets[2];
