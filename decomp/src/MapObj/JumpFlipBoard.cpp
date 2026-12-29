#include "MapObj/JumpFlipBoard.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/KabeheiMove.hpp"
#include "Enemy/PooSpanner.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/HitReactionStartOnly.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/JumpFlipBoardNrvFlip.hpp"
#include "Library/Nerve/JumpFlipBoardNrvWait.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvStandBy.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KeyMoveAndFallParts.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void JumpFlipBoard::init(const al::ActorInitInfo& info)
{
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    al::initNerve(this, &sJumpFlipBoardNrvWait, 0);
    if (al::isExistJoint(this, "Rotate")) {
        al::initJointLocalZRotator(this, &mRotateDegree, "Rotate");
        mIsExistRotateJoint = true;
    }
    al::validateClipping(this);
    al::onDrawClipping(this);
    sead::Quatf* quatf = &al::getQuat(this);
    mStartQuat.x = quatf->x;
    mStartQuat.y = quatf->y;
    mStartQuat.z = quatf->z;
    mStartQuat.w = quatf->w;
    rp::trySetShadowLengthByArg(this, info, 0, &mShadowOffset, false);
    if (al::isExistShadow(this)) {
        sead::Vector3f* vector3f = al::getShadowSize(this, "Board");
        mShadowSize.x = vector3f->x;
        mShadowSize.y = vector3f->y;
        mShadowSize.z = vector3f->z;
    }
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

JumpFlipBoard::JumpFlipBoard(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 y;
    f32 z;
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mStartQuat.x = sead::Quatf::unit.x;
    mStartQuat.y = x5;
    mStartQuat.z = x6;
    mStartQuat.w = x7;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mShadowSize.x = sead::Vector3f::zero.x;
    mShadowSize.y = y;
    mShadowSize.z = z;
    f32 x8 = sead::Vector3f::zero.x;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mRotateDegree = 0.0f;
    mShadowOffset.x = x8;
    mShadowOffset.y = y2;
    mShadowOffset.z = z2;
    mIsFlipped = false;
    mIsExistRotateJoint = false;
}

void KeyMoveAndFallParts::startByStageSwitch()
{
    if (!al::isNerve(this, &sKeyMoveAndFallPartsNrvStandBy)) return;
    al::startHitReactionStart(this);
    if (!al::isExistAction(this, "MoveSign")) {
        al::startNerveAction(this, "Wait");
        return;
    }
    al::startNerveAction(this, "Activate");
}

void JumpFlipBoardNrvFlip::execute(al::NerveKeeper* a1)
{
    JumpFlipBoard* host = (JumpFlipBoard*)a1->mHost;
    bool v = al::isFirstStep(host);
    if (v) al::startHitReactionStart(host);
    al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeOjLvJumpFlipBoardFlip", 2);
    s32 isEnd = 0;
    if (!host->mIsFlipped) {
        f32 x13 = host->mRotateDegree - 9.0f;
        host->mRotateDegree = x13;
        if (x13 <= 0.0f) {
            isEnd = 1;
            host->mRotateDegree = 0.0f;
        }
    } else {
        f32 x14 = host->mRotateDegree + 9.0f;
        host->mRotateDegree = x14;
        if (x14 >= 180.0f) {
            isEnd = 1;
            host->mRotateDegree = 180.0f;
        }
    }
    host->updateRotate();
    bool isJump = rp::isPlayerJumpTrigger();
    if (!isJump) {
        if (isEnd != 0) {
            al::startHitReactionEnd(host);
            host->mIsFlipped = !host->mIsFlipped ? 1 : 0;
            al::setNerve(host, &sJumpFlipBoardNrvWait);
        }
    } else {
        host->mIsFlipped = !host->mIsFlipped ? 1 : 0;
        al::setNerve(host, &sJumpFlipBoardNrvFlip);
    }
}

void JumpFlipBoardNrvWait::execute(al::NerveKeeper* keeper)
{
    JumpFlipBoard* host = (JumpFlipBoard*)keeper->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mRotateDegree = host->mIsFlipped ? 0.0f : 180.0f;
        host->updateRotate();
    }
    if (rp::isPlayerJumpTrigger()) al::setNerve(host, &sJumpFlipBoardNrvFlip);
}

const char* KeyMoveAndFallPartsNrvStandBy::vf08()
{
    return "StandBy";
}

void KeyMoveAndFallPartsNrvStandBy::execute(al::NerveKeeper* a1)
{

}
