#include "Item/KickKouraParts.hpp"

#include "Enemy/BombHeiUpdateVelocity.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Item/KickKoura.hpp"
#include "Item/KinokoOneUp.hpp"
#include "Layout/ButtonItemStockParts.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/SwitchOnAreaGroupUpdate.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Clipping/ClippingDirector.hpp"
#include "Library/Clipping/ClippingJudgeIsOutOfFrustum.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/Collision/VelocityRebound.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/HitSensor/SensorPlayerOnly.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/SensorMiddlePos.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Movement/ReboundVelocity.hpp"
#include "Library/Nerve/KickKouraNrvAppear.hpp"
#include "Library/Nerve/KickKouraNrvBlow.hpp"
#include "Library/Nerve/KickKouraNrvMove.hpp"
#include "Library/Nerve/KickKouraNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/NoteObj.hpp"
#include "MapObj/RestartObj.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerBoomerangGravity.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerSensorState.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void KinokoOneUp::appearPopUpForwardByStageSwitch()
{
    sead::Vector3f vector;
    sead::Quatf quatf;
    sead::Vector3f* vector3f = &al::getFront(this);
    sead::Vector3f* vector3f2 = &al::getGravity(this);
    f32 x9 = -vector3f2->y;
    f32 x10 = -vector3f2->z;
    vector.x = -vector3f2->x;
    vector.y = x9;
    vector.z = x10;
    al::makeQuatUpFront(&quatf, vector, *vector3f);
    sead::Vector3f* vector3f3 = &al::getTrans(this);
    appearPopUpForward(*vector3f3, quatf);
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyItemAppearLight");
}

void KinokoOneUp::appearByStageSwitch()
{
    al::LiveActor::appear();
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyItemAppearLight");
}

f32 al::calcSpeedH(al::LiveActor* actor)
{
    sead::Vector3f vector;
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    sead::Vector3f* vector3f = (sead::Vector3f*)vcall<s32>(poseKeeper, 0x8);
    al::verticalizeVec(&vector, al::getGravity(actor), *vector3f);
    f32 x13 = vector.x;
    f32 y = vector.y;
    f32 z = vector.z;
    return __builtin_sqrtf(x13 * x13 + y * y + z * z);
}

bool al::sendMsgKickKouraAttack(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x21, sender, receiver);
}

s32 al::sendMsgKickKouraReflect(al::HitSensor* a1, al::HitSensor* a2)
{
    al::LiveActor* parentActor = a1->mParentActor;
    return parentActor->receiveMsg(0x24, a2, a1);
}

void al::sendMsg34(al::HitSensor* a1, al::HitSensor* a2)
{
    al::LiveActor* parentActor = a1->mParentActor;
    parentActor->receiveMsg(0x22, a2, a1);
}

void rp::appearOneUpPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    sead::Quatf quatf;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(iSceneObj, 0x52) == 0) {
        s32 oneUp = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
        if (oneUp != 0) oneUp += 0x64;
        vcall<void>(oneUp, 0xC, (s32)&trans, (s32)&quat);
        return;
    }
    quatf = quat;
    al::rotateQuatYDirDegree(&quatf, quatf, -30.0f);
    s32 oneUp3 = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
    if (oneUp3 != 0) oneUp3 += 0x64;
    vcall<void>(oneUp3, 0x8, (s32)&trans, (s32)&quatf);
    al::rotateQuatYDirDegree(&quatf, quatf, 60.0f);
    s32 oneUp5 = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
    if (oneUp5 != 0) oneUp5 += 0x64;
    vcall<void>(oneUp5, 0x8, (s32)&trans, (s32)&quatf);
}

KickKoura::KickKoura(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mBaseQuat.x = sead::Quatf::unit.x;
    mBaseQuat.y = x5;
    mBaseQuat.z = x6;
    mBaseQuat.w = x7;
    mKickDir = *&sead::Vector3f::ez;
    mAngle = 0.0f;
    mRotateSpeed = 0.0f;
    mAttackNum = 0;
    unkB8 = 0;
    mReactionNum = 0;
    mOutOfViewStep = 0;
    mKickWaitTimer = 0;
    makeIdentity(&mHitWallMtx);
}

bool KickKoura::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!al::isMsg41(msg)) {
        if (al::isMsgKickKouraReflect(msg) || al::isMsg9(msg)) {
            if (!al::isNerve(this, &sKickKouraNrvAppear)) {
                if (!al::isNerve(this, &sKickKouraNrvWait)) {
                    if (al::isNerve(this, &sKickKouraNrvBlow) && al::isGreaterStep(this, 8)) goto L4A;
                } else if (mKickWaitTimer == 0) {
                    goto L4A;
                }
                if (!al::isSensorKickKoura(other)) goto L52;
            }
        L4A:;
            startMove(msg, other, self, false);
            return true;
        }
    L52:;
        if (al::isMsgPlayerTrample(msg) || (rp::isMsgTrample7Or10(msg) && !al::isMsg10(msg))) {
            if (!al::isNerve(this, &sKickKouraNrvAppear)) {
                if (!al::isNerve(this, &sKickKouraNrvWait)) {
                    if (al::isNerve(this, &sKickKouraNrvBlow) && al::isGreaterStep(this, 8)) goto L89;
                } else if (mKickWaitTimer == 0) {
                    goto L89;
                }
                if ((!al::isNerve(this, &sKickKouraNrvMove) && !al::isNerve(this, &sKickKouraNrvBlow)) || !al::isGreaterStep(this, 8)) return false;
                al::setVelocityZero(this);
                mRotateSpeed = 0.0f;
                al::setNerve(this, &sKickKouraNrvWait);
                mKickWaitTimer = 8;
                rp::startHitReactionAttackerByMsg(msg, self, other);
                al::startHitReaction(this, "\222\342\216\176" /* 停止 */);
                return true;
            }
        L89:;
            rp::startHitReactionAttackerByMsg(msg, self, other);
        } else {
            if (!al::isMsgPlayerKick(msg)) {
                if (!al::isMsgKickStoneAttack(msg) || ((al::isNerve(this, &sKickKouraNrvMove) || al::isNerve(this, &sKickKouraNrvBlow)) && !al::isGreaterStep(this, 8)) || al::isNerve(this, &sKickKouraNrvMove)) {
                    if ((!al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg) && (!al::isMsgPlayerStatueTouch(msg) || !rp::isPlayerSensorOnGround(other))) || ((al::isNerve(this, &sKickKouraNrvMove) || al::isNerve(this, &sKickKouraNrvBlow)) && !al::isGreaterStep(this, 8))) return false;
                    if (!al::isMsgPlayerFireBallAttack(msg)) {
                        al::startHitReaction(this, "\203\212\203\101\203\116\203\126\203\207\203\223[\222\274\220\332]" /* リアクション[直接] */);
                        goto L137;
                    }
                }
                al::startHitReaction(this, "\203\212\203\101\203\116\203\126\203\207\203\223" /* リアクション */);
            L137:;
                startReaction(msg, self, other);
                return true;
            }
            if (!al::isNerve(this, &sKickKouraNrvAppear)) {
                if (!al::isNerve(this, &sKickKouraNrvWait)) {
                    if (!al::isNerve(this, &sKickKouraNrvBlow) || !al::isGreaterStep(this, 8)) return false;
                } else if (mKickWaitTimer != 0) {
                    return false;
                }
            }
        }
        al::startHitReaction(this, "\203\114\203\142\203\116" /* キック */);
        startMove(msg, other, self, true);
        return true;
    }
    if (!al::isSensorPlayerOnly(other) && (al::isNerve(this, &sKickKouraNrvBlow) || al::isNerve(this, &sKickKouraNrvWait))) return al::tryReceiveMsgPushAndAddVelocity(this, msg, other, self, 2.0f);
    return false;
}

void KickKoura::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    if (al::sendMsgKickKouraBreak(other, self) != 0) {
        al::setVelocityZero(this);
        al::startHitReactionBreak(this);
        kill();
        return;
    }
    if (al::isNerve(this, &sKickKouraNrvMove)) {
        if (!al::isSensorPlayer(other)) {
            al::sendMsg23(other, self);
            if (al::sendMsgKickKouraReflect(other, self) != 0) {
                y = sead::Vector3f::zero.y;
                z = sead::Vector3f::zero.z;
                vector5.x = sead::Vector3f::zero.x;
                vector5.y = y;
                vector5.z = z;
                al::calcDirBetweenSensorsH(&vector5, other, self);
                if (!al::isNearZero(vector5, 0.001f)) {
                    sead::Vector3f* vector3f = &al::getVelocity(this);
                    f32 speedToOther = vector5.x * vector3f->x + vector5.y * vector3f->y + vector5.z * vector3f->z;
                    if (speedToOther < 0.0f) {
                        vector.setMul(vector5, speedToOther);
                        vector4 = vector;
                        vector6.setMul(vector4, -2.0f);
                        vector3 = vector6;
                        al::addVelocity(this, vector3);
                        sead::Vector3f* vector3f2 = &al::getTrans(this);
                        f32 x40 = vector3f2->x;
                        f32 y2 = vector3f2->y;
                        vector2.z = vector3f2->z;
                        vector2.x = x40;
                        vector2.y = y2;
                        al::calcPosBetweenSensors(&vector2, other, self, 0.0f);
                        sead::Vector3f* vector3f3 = &al::getGravity(this);
                        f32 x49 = -vector3f3->y;
                        f32 x50 = -vector3f3->z;
                        vector7.x = -vector3f3->x;
                        vector7.y = x49;
                        vector7.z = x50;
                        al::makeMtxFrontUpPos(&mHitWallMtx, vector5, vector7, vector2);
                        al::startHitReaction(this, "\217\325\223\313" /* 衝突 */);
                    }
                } else {
                    sead::Vector3f* vector3f4 = &al::getVelocity(this);
                    f32 x63 = vector3f4->x;
                    f32 y3 = vector3f4->y;
                    f32 z2 = vector3f4->z;
                    vector8.z = z2;
                    vector8.x = x63;
                    vector8.y = y3;
                    vector8.x = -x63;
                    vector8.z = -z2;
                    al::setVelocity(this, vector8);
                }
            }
            if (al::sendMsgKickKouraAttack(other, self)) {
                s32 attackNum = mAttackNum + 1;
                mAttackNum = attackNum;
                if (attackNum > 1) {
                    s32 seIndex = attackNum - 2;
                    if (seIndex < 0) {
                        seIndex = 0;
                    } else if (seIndex > 6) {
                        seIndex = 6;
                    }
                    al::setSeParam(al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyBeatEnemySequentially"), 0, (s16)seIndex);
                }
                if ((u32)mAttackNum >= 5) rp::getOneUp(self->mPosition.x, self->mPosition.y, self->mPosition.z);
            }
        } else if (al::isGreaterStep(this, 0xF)) {
            al::sendMsgEnemyAttack(other, self);
        }
    }
    if ((!al::isNerve(this, &sKickKouraNrvWait) && !al::isNerve(this, &sKickKouraNrvBlow)) || al::isSensorPlayerOnly(other)) return;
    al::sendMsgPushAndKillVelocityToTarget(this, self, other);
}

void KickKoura::startReaction(u32 msg, al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    bool isStatueTouch = al::isMsgPlayerStatueTouch(msg);
    s32 reactionNum = mReactionNum;
    if (!isStatueTouch) {
        reactionNum++;
        mReactionNum = reactionNum;
    }
    if (reactionNum > 1) {
        s32 seIndex = mAttackNum - 2;
        if (seIndex < 0) {
            seIndex = 0;
        } else if (seIndex > 6) {
            seIndex = 6;
        }
        al::setSeParam(al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyBeatEnemySequentially"), 0, (s16)seIndex);
    }
    if ((u32)mReactionNum >= 5) {
        sead::Quatf* quatf = &al::getQuat(this);
        rp::appearOneUpPopUp(this, al::getTrans(this), *quatf);
        al::startHitReactionBreak(this);
        kill();
        return;
    }
    vector6 = *&sead::Vector3f::ez;
    al::calcDirBetweenSensorsH(&vector6, other, self);
    vector.setMul(vector6, 4.0f);
    vector2 = vector;
    al::setVelocity(this, vector2);
    vector4.setMul(sead::Vector3f::ey, 40.0f);
    vector5 = vector4;
    al::addVelocity(this, vector5);
    rp::startHitReactionAttackerByMsg(msg, self, other);
    mRotateSpeed = 20.0f;
    al::invalidateClipping(this);
    al::setNerve(this, &sKickKouraNrvBlow);
}

void KickKoura::appearRotate(const sead::Vector3f& trans, const sead::Quatf& quat, f32 rotateSpeed)
{
    *al::getTransPtr(this) = trans;
    mBaseQuat = quat;
    mRotateSpeed = rotateSpeed;
    appear();
    al::setNerve(this, &sKickKouraNrvAppear);
}

void KickKoura::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "Koura", "KickKoura");
    al::initNerve(this, &sKickKouraNrvWait, 0);
    al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "HitWall", &mHitWallMtx);
    sead::Quatf* quatf = &al::getQuat(this);
    mBaseQuat.x = quatf->x;
    mBaseQuat.y = quatf->y;
    mBaseQuat.z = quatf->z;
    mBaseQuat.w = quatf->w;
    rp::initItemOneUp(this, info, 1);
    makeActorAppeared();
}

void KickKoura::control()
{
    s32 kickWaitTimer = mKickWaitTimer;
    if (kickWaitTimer > 0) mKickWaitTimer = kickWaitTimer - 1;
    f32 x = mAngle + mRotateSpeed;
    mAngle = x;
    f32 x2 = al::modf(x + 360.0f, 360.0f);
    mAngle = x2;
    al::setQuatRotatedYDirDegree(this, mBaseQuat, x2);
    if (!al::isInDeathArea(al::getTrans(this)) && !rp::isCollidedFloorCode2(this) && !rp::isCollidedFloorCode3(this)) return;
    al::setVelocityZero(this);
    al::startHitReactionBreak(this);
    kill();
}

void KickKouraNrvMove::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 y;
    KickKoura* host = (KickKoura*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Move");
        host->unkB8 = 0;
        host->mOutOfViewStep = 0;
    }
    if (al::isCollidedWallVelocity(host)) {
        sead::Vector3f* vector3f = al::getCollidedWallNormal(host);
        f32 x13 = vector3f->x;
        y = vector3f->y;
        vector4.z = vector3f->z;
        vector4.x = x13;
        vector4.y = y;
        sead::Vector3f* vector3f2 = &al::getVelocity(host);
        vector.setMul(vector4, -(vector3f2->z * vector4.z + (vector3f2->x * vector4.x + vector3f2->y * vector4.y)));
        vector3 = vector;
        vector5.setMul(vector3, 2.0f);
        vector2 = vector5;
        al::addVelocity(host, vector2);
        sead::Vector3f* vector3f3 = al::getCollidedWallPos(host);
        sead::Vector3f* vector3f4 = &al::getGravity(host);
        f32 x32 = -vector3f4->x;
        f32 x33 = -vector3f4->y;
        vector6.z = -vector3f4->z;
        vector6.x = x32;
        vector6.y = x33;
        al::makeMtxFrontUpPos(&host->mHitWallMtx, vector4, vector6, *vector3f3);
        al::startHitReaction(host, "\217\325\223\313" /* 衝突 */);
        al::HitSensor* hitSensor = al::tryGetCollidedWallSensor(host);
        if (hitSensor) {
            if (al::sendMsgKickKouraBreak(hitSensor, al::getHitSensor(host, "Body")) != 0) {
                al::setVelocityZero(host);
                al::startHitReactionBreak(host);
                host->kill();
                return;
            }
            al::sendMsg34(hitSensor, al::getHitSensor(host, "Body"));
        }
    }
    al::scaleVelocityHV(host, 1.0f, 0.995f);
    al::reboundVelocityFromCollision(host, 0.0f, 1.0f, 0.0f, 0.0f);
    f32 speedH = al::calcSpeedH(host);
    if ((u32)(bits(speedH) + (s32)(s32)0xC2333332) < 0x45F3332) {
        sead::Vector3f* vector3f5 = &al::getVelocity(host);
        f32 x68 = vector3f5->x;
        f32 y2 = vector3f5->y;
        vector8.z = vector3f5->z;
        vector8.x = x68;
        vector8.y = y2;
        vector8.y = 0.0f;
        vector9.setMul(vector8, 1.0f / speedH);
        vector7 = vector9;
        al::addVelocity(host, vector7);
    }
    if (!al::isCollidedGround(host)) {
        al::addVelocityToGravity(host, 4.0f);
    } else {
        al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeOjLvKickKouraRun", 2);
    }
    if (!al::isOutOfClippingFrustum(host, 600.0f, 300.0f)) {
        host->mOutOfViewStep = 0;
    } else {
        s32 outOfViewStep = host->mOutOfViewStep + 1;
        host->mOutOfViewStep = outOfViewStep;
        if (outOfViewStep > 0x64) host->makeActorDead();
    }
}

void KickKouraNrvWait::execute(al::NerveKeeper* a1)
{
    ((KickKoura*)a1->mHost)->exeWait();
}

void KickKoura::startMove(u32 msg, al::HitSensor* other, al::HitSensor* self, bool isPlayerKick)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (!isPlayerKick) {
        al::calcDirBetweenSensorsH(&mKickDir, other, self);
    } else {
        sead::Vector3f* vector3f = rp::getPlayerFront();
        mKickDir.x = vector3f->x;
        mKickDir.y = vector3f->y;
        mKickDir.z = vector3f->z;
        mKickDir.y = 0.0f;
        al::normalizeOrZero(&mKickDir);
    }
    vector.setMul(mKickDir, 45.0f);
    vector2 = vector;
    al::setVelocity(this, vector2);
    mRotateSpeed = 40.0f;
    al::invalidateClipping(this);
    rp::startHitReactionAttackerByMsg(msg, self, other);
    mAttackNum = 0;
    mReactionNum = 0;
    al::setNerve(this, &sKickKouraNrvMove);
}

bool al::isOutOfClippingFrustum(al::LiveActor* actor, f32 radius, f32 farDistance)
{
    sead::Vector3f* vector3f = &al::getTrans(actor);
    return al::getLiveActorKit()->mClippingDirector->mJudge->isOutOfFrustum(*vector3f, radius, farDistance);
}

void KickKouraNrvBlow::execute(al::NerveKeeper* a1)
{
    KickKoura* host = (KickKoura*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    al::addVelocityToGravity(host, 4.0f);
    al::scaleVelocity(host, 0.995f);
    if (al::isCollidedGround(host) && al::isGreaterStep(host, 2)) {
        al::startHitReaction(host, "\222\205\222\156" /* 着地 */);
        al::setNerve(host, &sKickKouraNrvWait);
        host->mKickWaitTimer = 0;
        host->mReactionNum = 0;
    }
}

void KickKouraNrvAppear::execute(al::NerveKeeper* a1)
{
    KickKoura* host = (KickKoura*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    al::addVelocityToGravity(host, 4.0f);
    al::scaleVelocity(host, 0.995f);
    if (al::isCollidedGround(host) && al::isGreaterStep(host, 2)) {
        al::startHitReaction(host, "\222\205\222\156" /* 着地 */);
        al::setNerve(host, &sKickKouraNrvWait);
        host->mKickWaitTimer = 0;
        host->mReactionNum = 0;
    }
}
