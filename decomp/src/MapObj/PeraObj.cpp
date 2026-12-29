#include "MapObj/PeraObj.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/PooSpanner.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Item/KickKouraParts.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/PeraObjNrvBreak.hpp"
#include "Library/Nerve/PeraObjNrvBreakFire.hpp"
#include "Library/Nerve/PeraObjNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include "Util/StringFind.hpp"

bool PeraObj::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived = al::isNerve(this, &sPeraObjNrvWait);
    if (isReceived) {
        if (!al::isMsgPlayerRollingAttack(msg) && !rp::isMsgHipDrop5Or8(msg) && !al::isMsgKickKouraAttack(msg) && !al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerInvincibleAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg) && !al::isMsgKickStoneAttack(msg)) {
            if (!al::isMsgPlayerFireBallAttack(msg)) {
                isReceived = al::isMsg50(msg);
                if (!isReceived) return isReceived;
            }
            al::startHitReaction(this, "\203\164\203\100\203\103\203\101\201\133" /* ファイアー */);
            al::invalidateCollisionParts(this);
            al::BreakModel* breakModel = mBreakModel;
            breakModel->appear();
            al::tryStartAction(mBreakModel, "Break");
            al::setNerve(this, &sPeraObjNrvBreakFire);
            return true;
        }
        if (al::isMsgPlayerTailAttack(msg) || al::isMsgPlayerInvincibleAttack(msg) || al::isMsgPlayerBoomerangAttack(msg)) al::startHitReaction(this, "\215\144\222\274" /* 硬直 */);
        al::startHitReactionBreak(this);
        al::invalidateCollisionParts(this);
        al::BreakModel* breakModel2 = mBreakModel;
        breakModel2->appear();
        al::tryStartAction(mBreakModel, "Wait");
        al::setNerve(this, &sPeraObjNrvBreak);
        if (al::isMsgPlayerInvincibleAttack(msg)) {
            isReceived = false;
        } else {
            isReceived = true;
        }
    }
    return isReceived;
}

void PeraObj::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isNerve(this, &sPeraObjNrvWait) || (!al::isSensorName(self, "Push") && !al::isSensorName(self, "Push2"))) return;
    al::sendMsgPushAndKillVelocityToTarget(this, self, other);
}

void PeraObj::initAfterPlacement()
{
    sead::Vector3f startWork;
    sead::Vector3f startOffsetWork;
    sead::Vector3f upDir;
    sead::Vector3f startOffset;
    sead::Vector3f startTrans;
    sead::Vector3f lineOffset;
    sead::Vector3f lineWork;
    upDir.x = 0.0f;
    upDir.y = 1.0f;
    upDir.z = 0.0f;
    al::calcUpDirByQuat(&upDir, this);
    lineWork.setMul(upDir, -200.0f);
    lineOffset = lineWork;
    sead::Vector3f* trans = &al::getTrans(this);
    startOffsetWork.setMul(upDir, 50.0f);
    startOffset = startOffsetWork;
    startWork.setAdd(*trans, startOffset);
    startTrans = startWork;
    al::attachMtxConnectorToCollision(mMtxConnector, this, startTrans, lineOffset);
    sead::Vector3f* curTrans = &al::getTrans(this);
    f32 transX = curTrans->x;
    f32 transY = curTrans->y;
    mInitTrans.z = curTrans->z;
    mInitTrans.x = transX;
    mInitTrans.y = transY;
    sead::Quatf* quat = &al::getQuat(this);
    f32 quatX = quat->x;
    f32 quatY = quat->y;
    f32 quatZ = quat->z;
    mInitQuat.w = quat->w;
    mInitQuat.x = quatX;
    mInitQuat.y = quatY;
    mInitQuat.z = quatZ;
}

void PeraObj::init(const al::ActorInitInfo& info)
{
    s32 objectName[2];
    s32 isShowShadow[2];
    const char* archiveName;
    al::tryGetObjectName((const char**)objectName, info);
    if (rp::findString((const char*)field<s32>(objectName, 0x0), "StreetPass", 0xA)) {
        archiveName = "PeraKuribo";
        field<s32>(objectName, 0x0) = (s32)archiveName;
    } else {
        archiveName = (const char*)field<s32>(objectName, 0x0);
    }
    al::initActorWithArchiveName(this, info, archiveName, NULL);
    al::initNerve(this, &sPeraObjNrvWait, 0);
    mMtxConnector = new al::MtxConnector();
    sead::FormatFixedSafeString<128> breakModelName("%sBreak", field<s32>(objectName, 0x0));
    void* breakModel = operator new(0x70);
    void* newBreakModel = breakModel;
    if (newBreakModel) {
        new (newBreakModel) al::BreakModel(this, "\203\171\203\211\203\116\203\212\203\173\201\133\211\363\202\352\203\202\203\146\203\213" /* ペラクリボー壊れモデル */, breakModelName.cstr(), NULL, "Break");
        breakModel = newBreakModel;
    }
    mBreakModel = (al::BreakModel*)breakModel;
    vcall<void>(breakModel, 0x4, (s32)&info);
    al::tryGetArg0(&mIsCoin, info);
    if (mIsCoin) rp::initItemCountUpCoin(this, info, 1);
    al::tryGetArg1(&mIsOneUp, info);
    if (mIsOneUp) rp::initItemOneUp(this, info, 1);
    field<u8>(isShowShadow, 0x0) = 1;
    al::tryGetArg2((bool*)isShowShadow, info);
    if (field<u8>(isShowShadow, 0x0) == 0) al::hideShadow(this);
    al::initStageSwitchWriteA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchB(&((al::IUseStageSwitch&)*this), info);
    makeActorAppeared();
}

PeraObj::PeraObj(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMtxConnector = NULL;
    mBreakModel = NULL;
    mInitTrans = *&sead::Vector3f::zero;
    f32 quatZ = data_00430508;
    f32 quatW = flt((s32)data_0043050C);
    copy<2>(&mInitQuat, (void*)&sead::Quatf::unit);
    mInitQuat.z = quatZ;
    mInitQuat.w = quatW;
    mIsCoin = false;
    mIsOneUp = false;
}

void PeraObjNrvBreakFire::execute(al::NerveKeeper* a1)
{
    PeraObj* host = (PeraObj*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (!host->mIsOneUp) {
            if (host->mIsCoin) rp::appearCountUpCoinAbove(host, 150.0f);
        } else {
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyItemAppearLight");
            sead::Quatf* quat = &al::getQuat(host);
            rp::appearOneUpPopUp(host, al::getTrans(host), *quat);
        }
        al::hideModelIfShow(host);
    }
    if (!al::isGreaterEqualStep(host, 0xA)) return;
    al::tryOnStageSwitchA(&((al::IUseStageSwitch&)*host));
    host->kill();
}

void PeraObjNrvWait::execute(al::NerveKeeper* a1)
{
    PeraObj* host = (PeraObj*)a1->mHost;
    al::setTrans(host, host->mInitTrans);
    al::setQuat(host, host->mInitQuat);
    al::connectPoseQT(host, host->mMtxConnector);
    if (!al::isValidStageSwitchB(&((al::IUseStageSwitch&)*host)) || !al::isOnStageSwitchB(&((al::IUseStageSwitch&)*host))) return;
    al::invalidateCollisionParts(host);
    al::BreakModel* breakModel = host->mBreakModel;
    breakModel->appear();
    al::tryStartAction(host->mBreakModel, "Wait");
    al::setNerve(host, &sPeraObjNrvBreak);
}

void PeraObjNrvBreak::execute(al::NerveKeeper* a1)
{
    PeraObj* host = (PeraObj*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (!host->mIsOneUp) {
            if (host->mIsCoin) rp::appearCountUpCoinAbove(host, 150.0f);
        } else {
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyItemAppearLight");
            sead::Quatf* quat = &al::getQuat(host);
            rp::appearOneUpPopUp(host, al::getTrans(host), *quat);
        }
        al::hideModelIfShow(host);
    }
    if (!al::isGreaterEqualStep(host, 0xA)) return;
    al::tryOnStageSwitchA(&((al::IUseStageSwitch&)*host));
    host->kill();
}
