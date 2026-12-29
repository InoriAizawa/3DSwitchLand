#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "MapObj/IUseWaterFlow.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_C_003C87A4_D8;
class WaterFlowCube;
namespace al { class ActorInitInfo; }
namespace al { class AreaShape; }

// 0x8 bytes, as far as is known
struct S_C_003C87A4_D8
{
    u8 unk0[0x4];
    sead::Matrix34f* unk4; // 4
};

// A box of flowing water that pushes swimmers up its axis; the speed swings between two values.
// 0xdc bytes
class WaterFlowCube : public al::MapObjActor, public IUseWaterFlow
{
public:
    WaterFlowCube(const sead::SafeString& name); // 00145A60
    virtual void init(const al::ActorInitInfo& info); // 00145828 v04
    virtual void control(); // 00145A5C v4C
    virtual bool isDead(); // v60
    virtual bool isInFlow(const sead::Vector3f& position); // v64
    virtual void calcFlow(sead::Vector3f* outFlow, const sead::Vector3f& position); // v68

    f32 mSpeed; // 64
    f32 mMaxSpeed; // 68
    f32 mMinSpeed; // 6C
    s32 mCycleTime; // 70
    f32 mEndSpeed; // 74
    sead::Matrix34f mBaseMtx; // 78
    sead::Matrix34f mEffectMtx; // A8
    al::AreaShape* mAreaShape; // D8
};
