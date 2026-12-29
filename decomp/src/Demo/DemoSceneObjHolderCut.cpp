#include "Demo/DemoSceneObjHolderCut.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunBattleParam.hpp"
#include "Boss/BunbunParam.hpp"
#include "Boss/BunbunStateBattleVs2.hpp"
#include "Boss/BunbunStateBattleVs2Parts.hpp"
#include "Boss/BunbunStateSpinAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoCamera.hpp"
#include "Demo/DemoPlayer.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/PukupukuLoopRail.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/TurnMoveToPlayer.hpp"
#include "Library/Nerve/BlockStateItemNrvKill.hpp"
#include "Library/Nerve/BunbunStateBattleVs2NrvDie.hpp"
#include "Library/Nerve/BunbunStateBattleVs2NrvDiePressDown.hpp"
#include "Library/Nerve/BunbunStateBattleVs2NrvKouraAttack.hpp"
#include "Library/Nerve/BunbunStateBattleVs2NrvPressDown.hpp"
#include "Library/Nerve/ButtonBackNrvEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PhotoLayoutNrvEnd.hpp"
#include "Library/Nerve/TitleSceneNrvFileSelect.hpp"
#include "Library/Sound/SeStopAll.hpp"
#include "MapObj/BlockEmpty.hpp"
#include "MapObj/BlockStateItem.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/LavaConveyer.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void BunbunStateBattleVs2::exeDown()
{
    if (al::isFirstStep((al::IUseNerve*)this)) {
        BunbunStateSpinAttack* stateSpinAttack = mStateSpinAttack;
        if (!stateSpinAttack->mIsDead) stateSpinAttack->kill();
    }
    al::ActorParamMove* stopMove = mParam->mStopMove;
    rp::walkAndTurnToPlayer(mBunbun, false, stopMove->mMoveAccel, stopMove->mGravity, stopMove->mMoveFriction, stopMove->mTurnSpeedDegree);
    if (!al::isStep((al::IUseNerve*)this, 0x19) || !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvPressDown) || !mIsSecondRound || mLife > 0) {
        if (!al::isActionEnd(mBunbun)) return;
        if (mLife > 0) {
            al::setNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvKouraAttack);
            return;
        }
        if (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvPressDown)) {
            al::setNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvDie);
            return;
        }
    }
    al::setNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvDiePressDown);
}

void ButtonBack::end()
{
    al::setNerve((al::LiveActor*)this, &sButtonBackNrvEnd);
}

// The item is out: the empty block and the propeller block take the block's place, and the block goes.
void BlockStateItem::appearEmptyBlock()
{
    BlockEmpty* blockEmpty = mBlockEmpty;
    if (blockEmpty) {
        al::copyPose(blockEmpty, mActor);
        BlockEmpty* blockEmpty2 = mBlockEmpty;
        blockEmpty2->appear();
    }
    PropellerBlock* propellerBlock = mPropellerBlock;
    if (propellerBlock) {
        al::copyPose(propellerBlock, mActor);
        PropellerBlock* propellerBlock2 = mPropellerBlock;
        propellerBlock2->appear();
    }
    al::setNerve((al::LiveActor*)this, &sBlockStateItemNrvKill);
}

void DemoSceneObjHolder::endCamera()
{
    DemoCamera* camera = mCamera;
    if (!camera) return;
    camera->endAll();
}

bool DemoSceneObjHolder::isExistCamera()
{
    s32 camera = (s32)mCamera;
    if (camera != 0) camera = 1;
    return camera;
}

bool DemoSceneObjHolder::isPlayerCutEnd()
{
    DemoPlayer* player = mPlayer;
    if (!player) return (s32)player;
    return player->isCutEnd();
}

bool DemoSceneObjHolder::isExistPlayer()
{
    s32 player = (s32)mPlayer;
    if (player != 0) player = 1;
    return player;
}

void PhotoLayout::startEnd()
{
    al::stopAllSe(&((al::IUseAudioKeeper&)*this), 5);
    al::setNerve((al::LiveActor*)this, &sPhotoLayoutNrvEnd);
}

// Moves along the rail and turns; returns 0 while it rises at the start, 1 while it sinks at the end and 2 in between.
s32 LavaConveyer::updateMove()
{
    bool isLooped = al::moveSyncRailLoop(this, mMoveSpeed);
    if (isLooped) al::resetPosition(this);
    f32 railCoord = al::getRailCoord(this);
    f32 liftDistance = mMoveSpeed * mLiftFrame;
    f32 x11 = railCoord / liftDistance;
    if (x11 < 0.0f) {
        x11 = 0.0f;
    } else if (x11 > 1.0f) {
        x11 = 1.0f;
    }
    f32 startRate = x11;
    f32 liftRate = (al::getRailTotalLength(this) - railCoord) / liftDistance;
    if (liftRate < 0.0f) {
        liftRate = 0.0f;
    } else if (liftRate > 1.0f) {
        liftRate = 1.0f;
    }
    f32 endRate = liftRate;
    if (startRate < liftRate) liftRate = startRate;
    f32 x15 = al::calcSmoothRate(liftRate);
    al::moveTransLocalAxis(this, 1, mLiftHeight * x15);
    f32 x22 = al::modf(mRotateDegree + mRotateSpeed * 0.01f + 360.0f, 360.0f);
    mRotateDegree = x22;
    al::setQuatRotatedLocalAxisDegree(this, mStartQuat, mRotateAxis, x22);
    return startRate < endRate ? 0 : (startRate > endRate ? 1 : 2);
}

// Bounces off the ground; true when it has come to rest there.
bool GamaguchiKun::updateBounce(f32 boundRate)
{
    sead::Vector3f reflected;
    sead::Vector3f newVelocity;
    sead::Vector3f boundVelocity;
    f32 y;
    f32 z;
    s32 isStopped;
    if (al::isOnGround(this, 0)) {
        if (al::isGreaterStep(this, 9)) {
            sead::Vector3f* currentVelocity = &al::getVelocity(this);
            f32 x13 = currentVelocity->x;
            y = currentVelocity->y;
            z = currentVelocity->z;
            if (x13 * x13 + y * y + z * z < 400.0f) {
                isStopped = 1;
                return isStopped;
            }
        }
        sead::Vector3f* vector3f2 = &al::getVelocity(this);
        if (vector3f2->y < 0.0f) {
            al::startHitReactionOnGround(this);
            sead::Vector3f* velocity = &al::getVelocity(this);
            f32 x26 = velocity->x;
            f32 y2 = velocity->y;
            reflected.z = velocity->z;
            reflected.x = x26;
            reflected.y = y2;
            reflected.y = -y2;
            boundVelocity.setMul(reflected, boundRate);
            newVelocity = boundVelocity;
            al::setVelocity(this, newVelocity);
        }
    }
    isStopped = 0;
    return isStopped;
}
