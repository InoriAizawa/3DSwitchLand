#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "MapObj/TreeAItemKind.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class TreeAPlayerBinder;
namespace al { class ActorInitInfo; }
namespace al { class CameraTicket; }
namespace al { class HitSensor; }
namespace al { class MtxConnector; }

// 0xb8 bytes
class TreeA : public al::MapObjActor
{
public:
    TreeA(const sead::SafeString& name); // 002F9ED4
    virtual void init(const al::ActorInitInfo& info); // 002F9BFC v04
    virtual void initAfterPlacement(); // 002F9B10 v08
    virtual void calcAnim(); // 00177B58 v20
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 002F96D0 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 002F9530 v34
    virtual void control(); // 002F9DE4 v4C
    void startBind(); // 002F9698
    void endBind(); // 002F9EA4
    void calcClimbPose(sead::Vector3f* trans, sead::Vector3f* front, f32 height, f32 degree); // 002F9864
    void exeReaction(); // 00214400
    void exeRollingAttackCoin(); // 002F96DC
    void calcCatchPose(const sead::Vector3f& trans, f32* height, f32* degree); // 002F995C
    void appearItem(); // 002F9318
    void startJump(); // 002F9AC4

    TreeAPlayerBinder* mPlayerBinder; // 60
    al::MtxConnector* mMtxConnector; // 64
    sead::Vector3f unk68; // 68
    sead::Vector3f mInitTrans; // 74
    sead::Quatf mInitQuat; // 80
    sead::Vector3f mBindSensorPos; // 90
    f32 unk9C; // 9C
    al::CameraTicket* mCameraTicket; // A0
    s32 unkA4; // A4
    TreeAItemKind mItemKind; // A8
    s32 unkAC; // AC
    s32 mCoinNum; // B0
    s32 mAppearedCoinNum; // B4
};
