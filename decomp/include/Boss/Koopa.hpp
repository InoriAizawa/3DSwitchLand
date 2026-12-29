#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class KoopaCameras;
class KoopaMovePointKeeper;
class KoopaParts;
class KoopaSequence;
namespace al { class ActorInitInfo; }
namespace al { class AreaObjGroup; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// Bowser; what he does in which battle is up to his KoopaSequence.
// 0x74 bytes
class Koopa : public al::MapObjActor
{
public:
    Koopa(const sead::SafeString& name); // 002F84AC
    virtual void init(const al::ActorInitInfo& info); // 002F82FC v04
    virtual void appear(); // 002F8420 v0C
    virtual void kill(); // 002F8404 v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 002F82A0 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 002F8220 v34
    virtual void control(); // 002F8438 v4C
    void endBattle(); // 001426C8
    void endSwitchPress(); // 00141D38
    void resetFireRate(); // 00141DF8
    void startBlowDamage(f32 speedH, f32 speedUp); // 00141E24
    void shootBeam(); // 00141EC8
    void updateFallVelocity(); // 00142140
    void endCameraEndDemo(); // 0014241C
    void startCameraEndDemo(); // 00142698
    void setCameraEndDemoTarget(sead::Vector3f* targetPos); // 00142AF4
    void onSwitchKoopaSwitch(); // 001426B0
    void pressKoopaSwitch(); // 00142914
    al::LiveActor* getTrueFormLeafModel(); // 00141CCC
    al::LiveActor* getTrueFormModel(); // 00141CD8
    void invalidateFirstAreaPoints(); // 0015ECB4
    void invalidateMovePoint(s32 index); // 0015EC88
    void strengthenFires(); // 001420E4
    bool endDashCamera(); // 0014222C
    void updateDashCamera(); // 00142268
    bool hitCollisionPartsAround(); // 00142B0C
    void setLookAtPlayer(bool isLookAt); // 0025A748
    bool isLastSwitchPressed(); // 00326820
    void killFires(); // 0014CC28
    bool isSwitchPressed(); // 0025A73C
    bool endBattleCamera(); // 0025A700
    void updateBattleCamera(); // 0025A690
    bool canLookAtPlayer(); // 0025A7A4
    void prepareBattle(); // 0025A4F0
    void updateBlowVelocity(); // 00142118
    void setCameraBattleEndTarget(sead::Vector3f* targetPos); // 00142ADC
    void endCameraBattleEnd(); // 00142404
    void startCameraBattleEnd(); // 00142680
    bool selectMovePointAtSwitch(); // 00142704
    sead::Vector3f& getSwitchTrans(); // 00255DD4
    void onStageSwitchBySwitch(); // 00142214
    void breakSwitchPillars(); // 00142620
    bool isSwitchPressEnd(); // 00326844
    bool isPunchPoint(); // 00142168
    bool isThrowPoint(); // 001421F4
    bool isThrowBarrelPoint(); // 00142440
    bool isDashPoint(); // 002578D4
    s32 getMovePointIndex(); // 00142434
    void selectMovePointOpening(const sead::Vector3f& trans, s32 areaId); // 00142638
    bool selectMovePointReappear(); // 00142768
    void selectMovePointNearPlayer(); // 001428B4
    void startRoarCamera(); // 001428FC
    void endRoarCamera(); // 002737DC
    void shootFireNear(const sead::Vector3f& trans, const sead::Vector3f& velocity, s32 lifeTime); // 0014292C
    void shootFireLong(const sead::Vector3f& trans, const sead::Vector3f& velocity, s32 lifeTime); // 0014295C
    void shootFire(const sead::Vector3f& trans, const sead::Vector3f& velocity, s32 lifeTime); // 0014298C
    void turnToPlayerFromMovePoint(f32 degree); // 001429B4
    void turnToTargetFromMovePoint(const sead::Vector3f& target, f32 degree); // 00142A24
    bool selectMovePointInRange(); // 00142A90
    bool isPlayerInMovePointRange(); // 00142BD0
    void selectMovePointNormal(const sead::Vector3f& trans, s32 areaId); // 00263A84
    void selectMovePointOther(const sead::Vector3f& trans, s32 areaId); // 00263AA0
    bool isPlayerInArea(); // 00263A7C
    bool isPlayerInBattleArea(); // 00267A58
    s32 getPlayerAreaId(); // 00263B8C
    s32 getMovePointAreaId(); // 00263B68
    bool isPlayerInFront(); // 00264004
    bool isPlayerInTailRange(); // 0025A31C
    bool isPlayerOnSwitchSide(); // 0025A364
    sead::Vector3f& getMoveEndTrans(); // 00328A04
    sead::Vector3f& getMoveStartTrans(); // 00328A14
    sead::Quatf& getMoveEndQuat(); // 003289F4
    void onMovePointStageSwitch(); // 0026FA58
    f32 calcDashPathRate(const sead::Vector3f& trans); // 00267A90
    bool isPlayerInDashWidth(); // 00263F0C
    bool isPlayerOnDashPath(); // 00263E70
    bool isPlayerInDashAttackRange(); // 00263DD4
    bool isPlayerInCurrentMovePoint(); // 0014CD94

    al::AreaObjGroup* mAreaGroup; // 60
    KoopaCameras* mCameras; // 64
    KoopaParts* mParts; // 68
    KoopaMovePointKeeper* mMovePointKeeper; // 6C
    KoopaSequence* mSequence; // 70
};
