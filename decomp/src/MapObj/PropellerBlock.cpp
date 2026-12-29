#include "MapObj/PropellerBlock.hpp"

#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Effect/EffectIsEmitting.hpp"
#include "Library/Effect/EffectKeeperEmit.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModelParts.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/PropellerBlockNrvAppear.hpp"
#include "Library/Nerve/PropellerBlockNrvAttach.hpp"
#include "Library/Nerve/PropellerBlockNrvBlow.hpp"
#include "Library/Nerve/PropellerBlockNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/PropellerBlockPropeller.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerBlockRemoveInfo.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPropertyFront.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerWearBox.hpp"
#include "Player/PlayerWearBoxTypes.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"
#include "Util/PadHoldUtil.hpp"

void PropellerBlock::endClipped()
{
    al::LiveActor::endClipped();
    PropellerBlockPropeller* propeller = mPropeller;
    propeller->endClipped();
}

bool PropellerBlock::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isHandled = al::isSensorPlayer(other);
    if (isHandled) {
        if (!al::isMsg31(msg)) {
            if (!al::isNerve(this, &sPropellerBlockNrvWait)) {
                if (!al::isNerve(this, &sPropellerBlockNrvAppear) || !al::isMsg3(msg)) return false;
                if (rp::tryWearPropellerBlock(other, self)) goto L26;
            } else {
                if (!al::isMsg3(msg)) {
                    if (!al::isMsgPlayerFloorTouch(msg)) return false;
                    mIsPlayerOn = true;
                    return false;
                }
                if (rp::tryWearPropellerBlock(other, self)) goto L26;
            }
            return true;
        L26:;
            mPlayerSensor = other;
            al::invalidateClipping(this);
            al::invalidateHitSensors(this);
            al::showSilhouetteModel(this);
            al::invalidateCollisionParts(this);
            al::setNerve(this, &sPropellerBlockNrvAttach);
            return false;
        }
        PlayerBlockRemoveInfo* removeInfo = rp::getPlayerBlockRemoveInfo(other);
        blow(removeInfo->mIsAtGoal, removeInfo->mIsBlowLow);
        isHandled = true;
    }
    return isHandled;
}

void PropellerBlock::attackSensor(al::HitSensor* self, al::HitSensor* other)
{

}

void PropellerBlock::startClipped()
{
    al::LiveActor::startClipped();
    PropellerBlockPropeller* propeller = mPropeller;
    propeller->startClipped();
}

void PropellerBlock::init(const al::ActorInitInfo& info)
{
    s32 v8;
    PropellerBlock* propeller;
    al::initActorWithArchiveName(this, info, "BlockPropeller", NULL);
    al::initNerve(this, &sPropellerBlockNrvWait, 0);
    mPropeller = new PropellerBlockPropeller(this, "Propeller", (al::ActorInitInfo*)&info, "\203\166\203\215\203\171\203\211" /* プロペラ */);
    bool v6 = al::isPlaced(info);
    s32 v7 = field<s32>(this, 0x0);
    if (v6) {
        v8 = field<s32>(v7, 0x10);
        propeller = this;
    } else {
        makeActorDead();
        propeller = (PropellerBlock*)mPropeller;
        v8 = field<s32>(field<s32>(propeller, 0x0), 0x18);
    }
    ((void (*)(s32))v8)((s32)propeller);
    al::validateShadow(this, "Wait");
    al::invalidateShadow(this, "Body");
    al::offCollide(this);
}

void PropellerBlock::kill()
{
    al::LiveActor::kill();
    PropellerBlockPropeller* propeller = mPropeller;
    propeller->kill();
}

void PropellerBlock::appear()
{
    al::LiveActor::appear();
    al::validateHitSensors(this);
    al::validateClipping(this);
    al::validateCollisionParts(this);
    al::offCollide(this);
    al::validateShadow(this, "Wait");
    al::invalidateShadow(this, "Body");
    al::setNerve(this, &sPropellerBlockNrvAppear);
    al::copyPose(mPropeller, this);
    PropellerBlockPropeller* propeller = mPropeller;
    propeller->appear();
}

void PropellerBlock::control()
{
    f32 nextRate;
    f32 rotateRate;
    bool isWaitAnim = al::isSklAnimPlaying(this, "Wait", 0);
    f32 frameRate = 1.0f;
    if (isWaitAnim || al::isSklAnimPlaying(this, "WaitMini", 0)) {
        bool isAttach = al::isNerve(this, &sPropellerBlockNrvAttach);
        if (isAttach) {
            bool isRise = rp::isPlayerPropellerRise(mPlayerSensor);
            if (isRise) {
                f32 rotateRate3 = mRotateRate;
                nextRate = rotateRate3 + (12.0f - rotateRate3) * 0.1f;
                mRotateRate = nextRate;
                goto L33;
            }
            bool isJump = rp::isPlayerPropellerJump(mPlayerSensor);
            if (isJump) {
                bool isHoldJump = rp::isPadHoldJump(0);
                f32 rotateRate2 = mRotateRate;
                nextRate = rotateRate2 + ((isHoldJump ? 6.0f : 3.0f) - rotateRate2) * 0.1f;
                mRotateRate = nextRate;
                goto L33;
            }
        }
        rotateRate = mRotateRate;
        nextRate = rotateRate + (frameRate - rotateRate) * 0.1f;
        mRotateRate = nextRate;
    L33:;
        frameRate = nextRate;
    }
    al::setSklAnimFrameRate(this, 0, frameRate);
    al::setSklAnimFrameRate(mPropeller, 0, frameRate);
}

void PropellerBlockNrvBlow::execute(al::NerveKeeper* a1)
{
    ((PropellerBlock*)a1->mHost)->exeBlow();
}

void PropellerBlockNrvAttach::execute(al::NerveKeeper* a1)
{
    ((PropellerBlock*)a1->mHost)->exeAttach();
}

void PropellerBlock::blow(bool isAtGoal, bool isBlowLow)
{
    sead::Vector3f velocity;
    f32 backSpeed;
    f32 upSpeed;
    mIsRemovedAtGoal = isAtGoal;
    al::IUseEffectKeeper* propeller = (al::IUseEffectKeeper*)(void*)mPropeller;
    if (propeller) propeller = (al::IUseEffectKeeper*)((u8*)propeller + 0x4);
    if (al::isEffectEmitting(propeller, "Rise")) {
        al::IUseEffectKeeper* propeller2 = (al::IUseEffectKeeper*)(void*)mPropeller;
        if (propeller2) propeller2 = (al::IUseEffectKeeper*)((u8*)propeller2 + 0x4);
        al::deleteEffect(propeller2, "Rise");
    }
    al::IUseEffectKeeper* propeller3 = (al::IUseEffectKeeper*)(void*)mPropeller;
    if (propeller3) propeller3 = (al::IUseEffectKeeper*)((u8*)propeller3 + 0x4);
    if (al::isEffectEmitting(propeller3, "Glide")) {
        al::IUseEffectKeeper* propeller4 = (al::IUseEffectKeeper*)(void*)mPropeller;
        if (propeller4) propeller4 = (al::IUseEffectKeeper*)((u8*)propeller4 + 0x4);
        al::deleteEffect(propeller4, "Glide");
    }
    al::HitSensor* playerSensor = mPlayerSensor;
    if (isBlowLow) {
        backSpeed = 10.0f;
        upSpeed = 20.0f;
    } else {
        backSpeed = 8.5f;
        upSpeed = 32.5f;
    }
    al::calcFrontDir(&velocity, playerSensor->mParentActor);
    velocity.setMul(velocity, -backSpeed);
    velocity.y = upSpeed;
    *al::getVelocityPtr(this) = velocity;
    mPlayerSensor = NULL;
    startActionWithPropeller("Blow");
    if (!isAtGoal) {
        al::startSeByName(&((al::IUseAudioKeeper&)*this), "SePvDamageS");
        al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyRemovedItem");
    } else {
        al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyRemovedItemAtGoal");
    }
    mPropeller->mIsFollowJointUp = false;
    al::setNerve(this, &sPropellerBlockNrvBlow);
}

PropellerBlock::PropellerBlock(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPlayerSensor = NULL;
    mRotateRate = 1.0f;
    unk68 = 0;
    unk6C = 0;
    mIsMiniWait = false;
    mIsPlayerOn = false;
    mIsAppearHipDrop = false;
    mIsExistPropellerAnim = false;
    mIsRemovedAtGoal = false;
    mPropeller = NULL;
}

void al::setSklAnimFrameRate(al::LiveActor* actor, s32 index, f32 rate)
{
    actor->mModelKeeper->mModelCtr->mSklAnim->setAnimFrameRate(index, rate);
}

void PropellerBlock::startActionWithPropeller(const char* actionName)
{
    al::tryStartAction(this, actionName);
    PropellerBlockPropeller* propeller = mPropeller;
    if (!mIsExistPropellerAnim) {
        bool isStarted = al::tryStartActionIfExist(propeller, actionName);
        s32 isExist = isStarted | mIsExistPropellerAnim;
        if (isExist != 0) isExist = 1;
        mIsExistPropellerAnim = isExist;
    } else if (!al::isEqualString(al::getPlayingActionName(propeller), actionName) || al::isActionEnd(mPropeller)) {
        al::tryStartActionIfExist(mPropeller, actionName);
    }
}

bool rp::tryWearPropellerBlock(al::HitSensor* playerSensor, al::HitSensor* blockSensor)
{
    s32 b18;
    s32 v = field<s32>(playerSensor->mParentActor, 0xA4);
    vcall<void>(v, 0x1C);
    b18 = 0;
    return ((PlayerWearBox*)field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0xAC))->wear(b18, blockSensor);
}

bool al::isMsg3(u32 msg)
{
    return (s32)msg == 3 ? 1 : 0;
}

bool al::isMsg31(u32 msg)
{
    return (s32)msg == 0x1F ? 1 : 0;
}

bool al::isSklAnimPlaying(al::LiveActor* actor, const char* name, s32 index)
{
    return al::isEqualString(name, actor->mModelKeeper->mModelCtr->mSklAnim->getPlayingAnimName(index));
}

bool rp::isPlayerPropellerJump(al::HitSensor* playerSensor)
{
    s32 v = field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0xD8);
    return vcall<bool>(v, 0x0);
}

void PropellerBlockNrvWait::execute(al::NerveKeeper* a1)
{
    PropellerBlock* host = (PropellerBlock*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::hideSilhouetteModel(host);
        host->mIsPlayerOn = false;
    }
    if (!host->mIsPlayerOn) {
        if (!al::isEqualString(al::getPlayingActionName(host), "WaitItem")) host->startActionWithPropeller("WaitItem");
    } else if (!al::isEqualString(al::getPlayingActionName(host), "WaitItemStop")) {
        host->startActionWithPropeller("WaitItemStop");
    }
    host->mIsPlayerOn = false;
}

void PropellerBlockNrvAppear::execute(al::NerveKeeper* a1)
{
    PropellerBlock* host = (PropellerBlock*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (!host->mIsAppearHipDrop) {
            host->startActionWithPropeller("Appear");
        } else {
            host->startActionWithPropeller("AppearHipDrop");
        }
        al::hideSilhouetteModel(host);
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPropellerBlockNrvWait);
}
