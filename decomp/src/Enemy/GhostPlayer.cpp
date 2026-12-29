#include "Enemy/GhostPlayer.hpp"

#include "Enemy/DossunTailParts.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/GhostPlayerFrame2.hpp"
#include "Enemy/GhostPlayerRecorder.hpp"
#include "Enemy/GhostPlayerTypes.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/CoinCharger.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/StringCompare.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/GhostPlayerNrvAppear.hpp"
#include "Library/Nerve/GhostPlayerNrvDisappear.hpp"
#include "Library/Nerve/GhostPlayerNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/NrvGhostPlayer__GhostPlayerNrvBegin.hpp"
#include "Library/Nerve/NrvGhostPlayer__GhostPlayerNrvNrv5.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Sound/SeParts.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPropertyFront.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);

bool GhostPlayer::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!al::isMsgPlayerInvincibleAttack(msg) || !al::isNerve(this, &sGhostPlayerNrvBegin)) return false;
    rp::startHitReactionAttackerByMsg(msg, self, other);
    al::startHitReactionDeath(this);
    al::setNerve(this, &sGhostPlayerNrvNrv5);
    return true;
}

void GhostPlayer::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!mIsRecordHidden && al::isNerve(this, &sGhostPlayerNrvBegin)) {
        if (al::isSensorPlayer(other)) {
            if (mIsBig && !al::isSensorEnemyAttack(self)) return;
            al::sendMsgEnemyAttack(other, self);
        }
        if (mIsBig && al::isSensorMapObj(other)) al::sendMsg53(other, self);
    }
}

void GhostPlayerNrvDisappear::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    GhostPlayer* host = (GhostPlayer*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (!host->mIsGoalDeath) {
            al::tryStartAction(host, "GhostDisappear");
        } else {
            bool isBig = host->mIsBig;
            host->mIsGoalDeath = false;
            if (!isBig) {
                sead::Vector3f* vector3f = &al::getTrans(host);
                vector.setMul(al::getGravity(host), 150.0f);
                vector3 = vector;
                vector4.setSub(*vector3f, vector3);
                vector2 = vector4;
                rp::appearCountUpCoinThreeThunk(host, vector2);
            } else {
                sead::Vector3f* vector3f2 = &al::getTrans(host);
                vector7.setMul(al::getGravity(host), 300.0f);
                vector6 = vector7;
                vector8.setSub(*vector3f2, vector6);
                vector5 = vector8;
                host->mCoinCharger->start(vector5, 0xA, false);
            }
            al::startHitReaction(host, "\203\123\201\133\203\213\216\200\226\123" /* ゴール死亡 */);
            al::startSe(&((al::IUseAudioKeeper&)*host), "GoalDie");
            host->mIsHide = true;
            al::tryStartAction(host, "GhostHide");
            if (!host->mFlags.mIsHideModel) al::hideModel(host);
        }
    }
    host->mCoinCharger->updateNerve();
    al::isFirstStep(host);
    if (!al::isGreaterEqualStep(host, 0xA)) return;
    host->mIsHide = true;
    al::tryStartAction(host, "GhostHide");
    if (!host->mFlags.mIsHideModel) al::hideModel(host);
    al::setNerve(host, &sGhostPlayerNrvWait);
}

void GhostPlayer::init(const al::ActorInitInfo& info)
{
    const char* b18;
    al::initActor(this, info);
    mCoinCharger = new CoinCharger(*info.mLayoutInitInfo);
    b18 = NULL;
    bool v4 = al::tryGetObjectName(&b18, info);
    if (!v4) {
        kill();
        return;
    }
    bool v8 = al::isEqualSubString(b18, "Big");
    if (v8) {
        mIsBig = true;
        al::setScaleAll(this, 3.0f);
    }
    al::invalidateClipping(this);
    rp::initItemCoin(this, info, (mIsBig ? 0xA : 3) << 1);
    if (!mIsBig) {
        nw::snd::writeSequenceGlobalVariable(5, -1);
    } else {
        nw::snd::writeSequenceGlobalVariable(5, 1);
    }
    al::initNerve(this, &sGhostPlayerNrvWait, 0);
    makeActorAppeared();
    mIsHide = true;
    al::tryStartAction(this, "GhostHide");
    if (!mFlags.mIsHideModel) al::hideModel(this);
}

void GhostPlayer::kill()
{
    al::startHitReactionDeath(this);
    al::LiveActor::kill();
}

void GhostPlayer::control()
{
    s32 isApplyPose;
    if (!mIsStopped) {
        s32 stopTimer = mStopTimer;
        if (stopTimer >= 0) {
            mStopTimer = stopTimer - 1;
            if (stopTimer == 0) mIsStopped = true;
        }
    } else {
        s32 restartTimer = mRestartTimer;
        if (restartTimer >= 0) {
            mRestartTimer = restartTimer - 1;
            if (restartTimer == 0) mIsStopped = false;
        }
    }
    s32 reviveTimer = mReviveTimer;
    if (reviveTimer <= 0) {
        mIsOutsideArea = al::isInAreaObj("GhostPlayerArea", rp::getPlayerPos()) ^ 1;
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_GhostPlayerRecorder);
        bool isRecorded = ((GhostPlayerRecorder*)iSceneObj)->isRecorded(0x1E);
        bool isOutsideArea = mIsOutsideArea;
        mIsRecorded = isRecorded;
        s32 isActive = isOutsideArea && isRecorded && !mIsStopped ? 1 : 0;
        if (mIsActive != isActive) {
            mIsActive = isActive;
            al::setNerve(this, isActive != 0 ? (al::Nerve*)&sGhostPlayerNrvAppear : &sGhostPlayerNrvDisappear);
        }
        s32 isBegin = al::isNerve(this, &sGhostPlayerNrvBegin);
        s32 v10 = al::isNerve(this, &sGhostPlayerNrvAppear);
        s32 v11 = 0;
        if (v10 == v11) {
            v10 = al::isNerve(this, &sGhostPlayerNrvBegin);
            v11 = 0;
            if (v10 == v11) {
                v10 = al::isNerve(this, &sGhostPlayerNrvDisappear);
                v11 = 0;
                if (v10 == v11) {
                    isApplyPose = 0;
                    goto L54;
                }
            }
        }
        isApplyPose = 1;
    L54:;
        if ((isBegin | isApplyPose) == 0) {
            mIsNeedResetPosition = true;
        } else if (!mIsRecorded) {
            mIsNeedResetPosition = true;
            mIsHide = true;
            al::tryStartAction(this, "GhostHide");
            if (!mFlags.mIsHideModel) al::hideModel(this);
        } else {
            ((GhostPlayerRecorder*)iSceneObj)->apply(this, isBegin, isApplyPose, 0x1E);
            if (mIsNeedResetPosition) {
                mIsNeedResetPosition = false;
                al::resetPosition(this);
            }
        }
    } else {
        mIsActive = false;
        mReviveTimer = reviveTimer - 1;
    }
}

void NrvGhostPlayer::GhostPlayerNrvNrv5::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    GhostPlayer* host = (GhostPlayer*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (!host->mIsBig) {
            sead::Vector3f* vector3f = &al::getTrans(host);
            vector.setMul(al::getGravity(host), 150.0f);
            vector3 = vector;
            vector4.setSub(*vector3f, vector3);
            vector2 = vector4;
            rp::appearCountUpCoinThreeThunk(host, vector2);
        } else {
            sead::Vector3f* vector3f2 = &al::getTrans(host);
            vector7.setMul(al::getGravity(host), 300.0f);
            vector6 = vector7;
            vector8.setSub(*vector3f2, vector6);
            vector5 = vector8;
            rp::appearPopCoins(host, vector5, 0xA, NULL, 1.0f);
        }
        host->mReviveTimer = 0x1C2;
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeEvGhostPlayerDie");
        al::startSe(&((al::IUseAudioKeeper&)*host), "Die");
        host->mIsHide = true;
        al::tryStartAction(host, "GhostHide");
        if (!host->mFlags.mIsHideModel) al::hideModel(host);
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGhostPlayerNrvWait);
}

GhostPlayer::GhostPlayer(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mIsRecordHidden = false;
    mIsOutsideArea = false;
    mIsRecorded = false;
    mIsActive = false;
    mIsStopped = false;
    mIsHide = true;
    mIsBig = false;
    mIsNeedResetPosition = true;
    mIsGoalDeath = false;
    mReviveTimer = -1;
    mStopTimer = -1;
    mRestartTimer = -1;
    al::ISceneObj* iSceneObj = al::createSceneObj(cSceneObjId_GhostPlayerRecorder);
    if (field<s32>(iSceneObj, 0x4) == 0) ((GhostPlayerRecorder*)iSceneObj)->create(0x1E);
    field<s32>(iSceneObj, 0x8) = (s32)this;
}

void GhostPlayerRecorder::create(s32 frameNum)
{
    GhostPlayerFrame* frames = mFrames;
    if (frames) deleteArray(frames);
    void* p = operator new[](frameNum * 0x24);
    if (p) constructArray(p, (void*)&construct<GhostPlayerFrame>, 0x24, frameNum);
    mFrames = (GhostPlayerFrame*)p;
    mWriteIndex = 0;
    mIsFirstLap = true;
    mFrameNum = frameNum;
}

void GhostPlayerRecorder::apply(GhostPlayer* ghostPlayer, bool isApplyAnim, bool isApplyPose, s32 delay)
{
    s32 frameNum = mFrameNum;
    s32 frameIndex = mWriteIndex + frameNum - delay;
    if ((u32)frameNum <= (u32)frameIndex) frameIndex -= frameNum;
    GhostPlayerFrame* ghostPlayerFrame = &mFrames[frameIndex];
    const char* playingActionName = al::getPlayingActionName(ghostPlayer);
    if (isApplyAnim) {
        const char* actionName = ghostPlayerFrame->mActionName;
        f32 playingFrame = -1.0f;
        if (actionName) {
            f32 frameRate = 1.0f;
            if (strcmp(actionName, "Move") == 0 || strcmp(actionName, "LuigiMove") == 0) actionName = "Run";
            if (!playingActionName || !al::isEqualString(playingActionName, actionName)) {
                if (!al::tryStartActionIfExist(ghostPlayer, actionName)) goto L49;
            } else {
                playingFrame = al::getSklAnimFrame(ghostPlayer, 0);
            }
            if (playingFrame >= 0.0f) {
                f32 animFrame = ghostPlayerFrame->mAnimFrame;
                if (!(animFrame < playingFrame)) {
                    frameRate = animFrame - playingFrame;
                } else {
                    f32 frameMax = al::getSklAnimFrameMax(ghostPlayer, 0);
                    frameRate = frameMax + (ghostPlayerFrame->mAnimFrame - playingFrame);
                }
            }
            al::setSklAnimFrameRate(ghostPlayer, 0, frameRate);
            al::setSklAnimFrame(ghostPlayer, 0, ghostPlayerFrame->mAnimFrame - frameRate);
        }
    }
L49:;
    if (isApplyPose) {
        al::setTrans(ghostPlayer, ghostPlayerFrame->mTrans);
        al::setRotate(ghostPlayer, ghostPlayerFrame->mRotate);
    }
    ghostPlayer->mIsRecordHidden = ghostPlayerFrame->mIsHidden;
}

bool GhostPlayerRecorder::isRecorded(s32 delay)
{
    if ((u32)delay > (u32)mFrameNum || (mIsFirstLap && (u32)mWriteIndex <= (u32)delay)) return false;
    return true;
}

void NrvGhostPlayer::GhostPlayerNrvBegin::execute(al::NerveKeeper* a1)
{
    GhostPlayer* host = (GhostPlayer*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startHitReaction(host, "GhostBegin");
        al::startSe(&((al::IUseAudioKeeper&)*host), "LetsStart");
    }
    if (host->mIsRecordHidden) {
        host->mIsHide = true;
        al::tryStartAction(host, "GhostHide");
        if (!host->mFlags.mIsHideModel) al::hideModel(host);
    } else {
        host->mIsHide = false;
        if (host->mFlags.mIsHideModel) al::showModel(host);
    }
    al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeEmLvGhostPlayerAmbientPlaying", 2);
}

void GhostPlayerNrvAppear::execute(al::NerveKeeper* a1)
{
    GhostPlayer* host = (GhostPlayer*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "GhostAppear");
    al::isFirstStep(host);
    if (al::isGreaterEqualStep(host, 0xB4)) {
        host->mIsHide = false;
        if (host->mFlags.mIsHideModel) al::showModel(host);
        al::setNerve(host, &sGhostPlayerNrvBegin);
    }
    al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeEmLvGhostPlayerAmbientStartEffect", 2);
}

void GhostPlayerNrvWait::execute(al::NerveKeeper* a1)
{
    GhostPlayer* host = (GhostPlayer*)a1->mHost;
    if (al::isFirstStep(host)) {
        host->mIsActive = false;
        host->mIsHide = true;
        al::tryStartAction(host, "GhostHide");
        if (!host->mFlags.mIsHideModel) al::hideModel(host);
    }
    host->mCoinCharger->updateNerve();
}
