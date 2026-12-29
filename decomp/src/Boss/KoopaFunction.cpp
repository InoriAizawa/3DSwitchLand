#include "Boss/KoopaFunction.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/Koopa.hpp"
#include "Boss/KoopaMovePointHolder.hpp"
#include "Boss/KoopaMovePointInit.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaParts2.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/TurnVecOnPlane.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

void rp::turnToTargetDegree(al::LiveActor* actor, const sead::Vector3f& target, f32 degree)
{
    sead::Vector3f toTargetTmp;
    sead::Vector3f toTarget;
    sead::Vector3f up;
    sead::Vector3f front;
    sead::Quatf quat;
    toTargetTmp.setSub(target, al::getTrans(actor));
    toTarget = toTargetTmp;
    if (!al::normalizeOrZero(&toTarget)) {
        al::calcFrontDir(&front, actor);
        f32 cosLimit = cosF(degree * 0.017453292f);
        al::turnVecToVecCosOnPlane(&front, toTarget, al::getGravity(actor), cosLimit);
        sead::Vector3f* gravity = &al::getGravity(actor);
        f32 upY = -gravity->y;
        f32 upZ = -gravity->z;
        up.x = -gravity->x;
        up.y = upY;
        up.z = upZ;
        al::makeQuatUpFront(&quat, up, front);
        al::updatePoseQuat(actor, quat);
    }
}

bool Koopa::isPlayerInArea()
{
    return rp::isPlayerInAreaGroup(mAreaGroup);
}

void Koopa::selectMovePointNormal(const sead::Vector3f& trans, s32 areaId)
{
    mMovePointKeeper->selectNearestPoint(trans, areaId, 0, true);
}

void Koopa::selectMovePointOther(const sead::Vector3f& trans, s32 areaId)
{
    mMovePointKeeper->selectNearestPoint(trans, areaId, -2, false);
}

sead::Vector3f* rp::calcDirToKoopaSwitch(sead::Vector3f* outDir, Koopa* koopa)
{
    sead::Vector3f toSwitchTmp;
    sead::Vector3f toSwitch;
    sead::Vector3f fromPlayerTmp;
    sead::Vector3f fromPlayer;
    KoopaSwitch* koopaSwitch = koopa->mParts->mSwitch;
    if (!koopaSwitch) {
        sead::Vector3f* vector3f = &al::getTrans(koopa);
        fromPlayerTmp.setSub(*vector3f, rp::getPlayerPos());
        fromPlayer = fromPlayerTmp;
        al::normalize(outDir, fromPlayer);
        return outDir;
    }
    sead::Vector3f* switchTrans = &al::getTrans(koopaSwitch);
    toSwitchTmp.setSub(*switchTrans, al::getTrans(koopa));
    toSwitch = toSwitchTmp;
    al::normalize(outDir, toSwitch);
    return outDir;
}

s32 Koopa::getMovePointAreaId()
{
    s32 areaId;
    KoopaMovePointKeeper* movePointKeeper = mMovePointKeeper;
    if (movePointKeeper->mPointIndex == -1) {
        areaId = -1;
    } else {
        KoopaMovePoint* currentPoint = movePointKeeper->getCurrentPoint();
        areaId = currentPoint->mAreaId;
    }
    return areaId;
}

s32 Koopa::getPlayerAreaId()
{
    al::AreaObj* areaObj = rp::tryFindPlayerAreaObj(mAreaGroup);
    if (!areaObj) return -1;
    return al::getAreaObjArg0(areaObj);
}

s32 al::getRandom(s32 min, s32 max)
{
    return toInt((f32)min + sGlobalRandom->getF32() * ((f32)max - (f32)min));
}

void rp::calcKoopaFireDir(sead::Vector3f* dir, al::LiveActor* koopa, const sead::Vector3f& targetDir)
{
    rp::turnKoopaFireDir(dir, koopa, targetDir, 10.0f);
}

sead::Vector3f* rp::calcKoopaMouthPos(sead::Vector3f* outPos, al::LiveActor* koopa, f32 offsetX, f32 offsetY, f32 offsetZ)
{
    sead::Vector3f rotatedOffset;
    al::calcJointPos(outPos, koopa, "Mouth");
    sead::Quatf* quat = &al::getQuat(koopa);
    f32 quatY = quat->y;
    f32 x9 = quat->x;
    f32 quatZ = quat->z;
    f32 quatW = quat->w;
    f32 productX = quatY * offsetZ - quatZ * offsetY + quatW * offsetX;
    f32 productW = -(x9 * offsetX) - quatY * offsetY - quatZ * offsetZ;
    f32 productY = quatZ * offsetX - x9 * offsetZ + quatW * offsetY;
    f32 productZ = x9 * offsetY - quatY * offsetX + quatW * offsetZ;
    rotatedOffset.x = productX * quatW - productY * quatZ + productZ * quatY - productW * x9;
    rotatedOffset.y = productY * quatW + productX * quat->z - productZ * quat->x - productW * quat->y;
    rotatedOffset.z = productY * quat->x - productX * quat->y + productZ * quat->w - productW * quat->z;
    outPos->setAdd(*outPos, rotatedOffset);
    return outPos;
}

bool al::tryNormalize(sead::Vector3f* outDir, const sead::Vector3f& vec)
{
    outDir->x = vec.x;
    outDir->y = vec.y;
    outDir->z = vec.z;
    return al::normalizeOrZero(outDir);
}

void rp::calcDashPathPos(sead::Vector3f* outPos, Koopa* koopa, const sead::Vector3f& pos)
{
    sead::Vector3f stopTransTmp;
    sead::Vector3f stopTrans;
    sead::Vector3f stopOffsetTmp;
    sead::Vector3f stopOffset;
    sead::Vector3f endToStart;
    sead::Vector3f start;
    sead::Vector3f end;
    sead::Vector3f endToStartTmp;
    sead::Vector3f dir;
    sead::Vector3f* switchTrans = &al::getTrans(koopa->mParts->mLastSwitch);
    f32 switchX = switchTrans->x;
    f32 switchY = switchTrans->y;
    start.z = switchTrans->z;
    start.x = switchX;
    start.y = switchY;
    sead::Vector3f* endTrans = &koopa->mMovePointKeeper->mEndTrans;
    f32 endX = endTrans->x;
    f32 endY = endTrans->y;
    end.z = endTrans->z;
    end.x = endX;
    end.y = endY;
    endToStartTmp.setSub(start, end);
    endToStart = endToStartTmp;
    al::normalize(&dir, endToStart);
    stopOffsetTmp.setMul(dir, 650.0f);
    stopOffset = stopOffsetTmp;
    stopTransTmp.setSub(start, stopOffset);
    stopTrans = stopTransTmp;
    al::calcClosestSegmentPoint(outPos, pos, end, stopTrans);
}

bool Koopa::isPlayerInDashAttackRange()
{
    sead::Vector3f playerTrans;
    sead::Vector3f fromPlayer;
    sead::Vector3f fromPlayerTmp;
    s32 isInRange;
    sead::Vector3f* playerTransRef = &rp::getPlayerPos();
    f32 playerX = playerTransRef->x;
    f32 y = playerTransRef->y;
    playerTrans.z = playerTransRef->z;
    playerTrans.x = playerX;
    playerTrans.y = y;
    fromPlayerTmp.setSub(al::getTrans(this), playerTrans);
    fromPlayer = fromPlayerTmp;
    if (al::isNearZero(fromPlayer, 800.0f)) {
        f32 pathRate = calcDashPathRate(playerTrans);
        if (0.0f < pathRate && pathRate < 1.0f) {
            isInRange = 1;
            return isInRange;
        }
    }
    isInRange = 0;
    return isInRange;
}

bool Koopa::isPlayerOnDashPath()
{
    f32 playerRate = calcDashPathRate(rp::getPlayerPos());
    f32 koopaRate = calcDashPathRate(al::getTrans(this));
    if ((!(0.0f < koopaRate) || koopaRate >= 1.0f) && (!(koopaRate <= 0.0f) || !(playerRate > 0.0f)) && (koopaRate < 1.0f || playerRate >= 1.0f)) return false;
    return true;
}

bool Koopa::isPlayerInDashWidth()
{
    sead::Vector3f playerOffsetTmp;
    sead::Vector3f sideOffset;
    sead::Vector3f end;
    sead::Vector3f playerOffset;
    sead::Vector3f start;
    sead::Vector3f endToStart;
    sead::Vector3f endToStartTmp;
    sead::Vector3f pathDir;
    sead::Vector3f playerOffsetH;
    sead::Vector3f* switchTrans = &al::getTrans(mParts->mLastSwitch);
    f32 switchX = switchTrans->x;
    f32 switchY = switchTrans->y;
    start.z = switchTrans->z;
    start.x = switchX;
    start.y = switchY;
    sead::Vector3f* endTrans = &mMovePointKeeper->mEndTrans;
    f32 endX = endTrans->x;
    f32 endY = endTrans->y;
    end.z = endTrans->z;
    end.x = endX;
    end.y = endY;
    endToStartTmp.setSub(start, end);
    endToStart = endToStartTmp;
    playerOffsetTmp.setSub(rp::getPlayerPos(), end);
    playerOffset = playerOffsetTmp;
    al::verticalizeVec(&playerOffsetH, sead::Vector3f::ey, playerOffset);
    al::normalize(&pathDir, endToStart);
    al::verticalizeVec(&sideOffset, pathDir, playerOffsetH);
    f32 sideX = sideOffset.x;
    f32 sideY = sideOffset.y;
    f32 sideZ = sideOffset.z;
    return __builtin_sqrtf(sideX * sideX + sideY * sideY + sideZ * sideZ) < 400.0f ? 1 : 0;
}

bool Koopa::isPlayerInFront()
{
    sead::Vector3f front;
    al::calcFrontDir(&front, this);
    return al::isFaceToTargetDegreeH(this, rp::getPlayerPos(), front, 45.0f);
}

bool al::isNear(al::LiveActor* actor, const sead::Vector3f& position, f32 distance)
{
    sead::Vector3f* trans = &al::getTrans(actor);
    f32 diffX = trans->x - position.x;
    f32 diffZ = trans->z - position.z;
    f32 diffY = trans->y - position.y;
    return diffX * diffX + diffY * diffY + diffZ * diffZ < distance * distance ? 1 : 0;
}

void al::initStageSwitchWriteB(al::IUseStageSwitch* user, const al::ActorInitInfo& info)
{
    if (!user->getStageSwitchKeeper()) user->initStageSwitchKeeper();
    al::StageSwitchKeeper* stageSwitchKeeper6 = user->getStageSwitchKeeper();
    stageSwitchKeeper6->initForWrite(cStageSwitchKind_B, *info.mPlacementInfo);
}

void al::initStageSwitchWriteA(al::IUseStageSwitch* user, const al::ActorInitInfo& info)
{
    if (!user->getStageSwitchKeeper()) user->initStageSwitchKeeper();
    al::StageSwitchKeeper* stageSwitchKeeper6 = user->getStageSwitchKeeper();
    stageSwitchKeeper6->initForWrite(cStageSwitchKind_A, *info.mPlacementInfo);
}
