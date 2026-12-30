#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "MapObj/RouletteItem.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class BlockStateRoulette;
struct S_C_003CDF2C_10;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class MapObjActor; }
namespace al { class PartsModel; }

// 0x8 bytes, as far as is known
struct S_C_003CDF2C_10
{
    u8 unk0[0x8];
};

// The part of a roulette block that shows one item after another and gives the one that is shown when it is hit.
// 0x40 bytes
class BlockStateRoulette : public al::NerveStateBase
{
public:
    BlockStateRoulette(al::MapObjActor* actor, const al::ActorInitInfo& info, bool isFlying); // 00187470
    virtual void init(); // 00187304 v0C
    void appearItem(); // 00186D68
    bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0018719C
    void killItemModels(); // 001872CC
    void exeRoulette(); // 0018731C
    bool isEnd(); // 0032B97C

    al::MapObjActor* mActor; // C
    RouletteItem mItem; // 10
    s32 mAppearDir; // 14
    bool mIsAppearForward; // 18
    u8 unk19[0x3];
    s32 mShuffleSeIndex; // 1C
    al::PartsModel* mItemModels[5]; // 20
    sead::Vector3f mShadowOffset; // 34
};

namespace rp { bool isInSpecialWorld(); } // 0016BB50
namespace al { al::PartsModel* createPartsModelByFixFile(al::LiveActor* actor, const al::ActorInitInfo& info, const char* name, const char* archiveName, const char* a5, const char* a6); } // 00256AC4
