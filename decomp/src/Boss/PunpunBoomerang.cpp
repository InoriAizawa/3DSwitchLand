#include "Boss/PunpunBoomerangParts.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunBoomerang.hpp"
#include "Boss/PunpunBoomerangParam.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/CoinPopUp.hpp"
#include "Item/CountUpCoin.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunBoomerangNrvBrake.hpp"
#include "Library/Nerve/PunpunBoomerangNrvCatch.hpp"
#include "Library/Nerve/PunpunBoomerangNrvHold.hpp"
#include "Library/Nerve/PunpunBoomerangNrvReturn.hpp"
#include "Library/Nerve/PunpunBoomerangNrvSpin.hpp"
#include "Library/Nerve/PunpunBoomerangNrvStop.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBoomerangGravity.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool PunpunBoomerang::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f up2;
    sead::Vector3f up;
    const char* reactionName;
    if (!al::isSensorName(self, "Body")) {
        bool isReceived = isThrown();
        if (isReceived) {
            if (!rp::isMsgPlayerTrample(msg, other, self) && !rp::isMsgPlayerHipDropAll(msg)) {
                if (!al::isMsgPlayerFireBallAttack(msg)) {
                    if (!al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerInvincibleAttack(msg)) {
                        isReceived = al::isMsgPlayerBoomerangAttack(msg);
                        if (!isReceived) return isReceived;
                    }
                    if (mPunpun->tryAddCoinNum()) {
                        sead::Vector3f* vector3f = &al::getGravity(this);
                        f32 x13 = -vector3f->y;
                        f32 x14 = -vector3f->z;
                        up.x = -vector3f->x;
                        up.y = x13;
                        up.z = x14;
                        sead::Vector3f* vector3f2 = &al::getTrans(this);
                        rp::tryAppearPopCoin((al::LiveActor*)mBoomerangs, *vector3f2, up);
                    }
                    al::setVelocityZero(this);
                    al::startHitReaction(this, "\224\152\211\363" /* 破壊 */);
                    kill();
                    if (al::isMsgPlayerInvincibleAttack(msg)) return false;
                    isReceived = true;
                    return isReceived;
                }
                reactionName = "\217\301\226\305[\211\212\203\161\203\142\203\147]" /* 消滅[炎ヒット] */;
                if (mPunpun->tryAddCoinNum()) {
                    sead::Vector3f* vector3f3 = &al::getGravity(this);
                    f32 x35 = -vector3f3->z;
                    f32 x36 = -vector3f3->y;
                    up2.x = -vector3f3->x;
                    up2.y = x36;
                    up2.z = x35;
                    sead::Vector3f* vector3f4 = &al::getTrans(this);
                    rp::tryAppearPopCoin((al::LiveActor*)mBoomerangs, *vector3f4, up2);
                }
            } else {
                if (mPunpun->tryAddCoinNum()) {
                    sead::Vector3f* vector3f5 = &al::getTrans(this);
                    rp::appearCountUpCoinAt((al::LiveActor*)mBoomerangs, *vector3f5);
                }
                reactionName = "\224\152\211\363" /* 破壊 */;
            }
            al::setVelocityZero(this);
            al::startHitReaction(this, reactionName);
            kill();
            isReceived = true;
        }
        return isReceived;
    }
    return false;
}

void PunpunBoomerang::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorPlayer(other) || !al::isSensorName(self, "Attack") || !isThrown() || !al::isSensorHeightNear(this, other, self, 15.0f) || !al::sendMsgEnemyAttack(other, self)) return;
    al::setVelocityZero(this);
    al::startHitReaction(this, "\217\301\226\305[\203\166\203\214\203\103\203\204\201\133\203\161\203\142\203\147]" /* 消滅[プレイヤーヒット] */);
    kill();
}

void PunpunBoomerang::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "PunpunBoomerang", NULL);
    void* p = operator new(16);
    if (p) {
        Punpun* punpun = mPunpun;
        void* param = p;
        field<s32>(param, 0x0) = (s32)al::getActorParamF32(punpun, "\203\165\201\133\203\201\203\211\203\223[\203\165\203\214\201\133\203\114\213\255\202\263]" /* ブーメラン[ブレーキ強さ] */);
        field<s32>(param, 0x4) = (s32)al::getActorParamS32(punpun, "\203\165\201\133\203\201\203\211\203\223[\222\133\223\137\222\342\216\176\216\236\212\324]" /* ブーメラン[端点停止時間] */);
        field<s32>(param, 0x8) = (s32)al::getActorParamF32(punpun, "\203\165\201\133\203\201\203\211\203\223[\224\275\216\313\227\246]" /* ブーメラン[反射率] */);
        p = param;
        field<s32>(param, 0xC) = (s32)al::getActorParamF32(punpun, "\215\305\222\341\202\305\202\340\224\362\202\324\213\227\227\243" /* 最低でも飛ぶ距離 */);
    }
    mParam = (PunpunBoomerangParam*)p;
    mColliderRadius = al::getColliderRadius(this);
    al::initNerve(this, &sPunpunBoomerangNrvHold, 0);
    makeActorDead();
}

void PunpunBoomerang::appear()
{
    al::LiveActor::appear();
    al::setColliderRadius(this, mColliderRadius);
    al::setVelocityZero(this);
    al::offCollide(this);
    mReflectTimer = -1;
    al::tryStartAction(this, "Wait");
    al::tryStartAction(al::getShadow(this, "Body"), "Wait");
    al::setNerve(this, &sPunpunBoomerangNrvHold);
}

void PunpunBoomerang::startCatch()
{
    al::offCollide(this);
    al::setNerve(this, &sPunpunBoomerangNrvCatch);
}

void PunpunBoomerang::breakBoomerang()
{
    al::setVelocityZero(this);
    al::startHitReaction(this, "\224\152\211\363" /* 破壊 */);
    kill();
    kill();
}

PunpunBoomerang::PunpunBoomerang(Punpun* punpun, const char* name, f32 reach)
    : al::LiveActor(name)
{
    mHost = punpun;
    mParam = NULL;
    mPunpun = punpun;
    mBoomerangs = NULL;
    f32 z = sead::Vector3f::ez.z;
    copy<2>(&mMoveDir, (void*)&sead::Vector3f::ez);
    mMoveDir.z = z;
    mSpeed = 0.0f;
    mFlyStep = 0;
    mReach = reach;
    mReflectTimer = -1;
    nn::math::MTX34Copy(&mWallHitEffectMtx, &sIdentityMatrix34);
}

void rp::tryAppearPopCoin(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Vector3f& dir)
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(iSceneObj, 0x50) == 0 || !((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->isRemainPopCoin(actor)) return;
    (((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPopCoin(actor))->appearPopUp(trans, dir, false);
}

void rp::appearCountUpCoinAt(al::LiveActor* actor, const sead::Vector3f& trans)
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(iSceneObj, 0x50) == 0) return;
    CountUpCoin* countUpCoin = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpCoin(actor);
    al::setTrans(countUpCoin, trans);
    al::resetPosition(countUpCoin);
    countUpCoin->appearCountUp(0);
}

bool Punpun::tryAddCoinNum()
{
    s32 v;
    s32 coinNum = mCoinNum;
    if (coinNum < 3) {
        mCoinNum = coinNum + 1;
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

void PunpunBoomerangNrvHold::execute(al::NerveKeeper* a1)
{
    PunpunBoomerang* host = (PunpunBoomerang*)a1->mHost;
    al::attachToJointAndUpdate(host, host->mHost, "WristR");
}

void PunpunBoomerangNrvSpin::execute(al::NerveKeeper* a1)
{
    PunpunBoomerang* host = (PunpunBoomerang*)a1->mHost;
    if (al::isFirstStep(host)) {
        alLiveActorFunction::calcAnimDirect(host);
        al::tryStartAction(host, "Spin");
        al::tryStartAction(al::getShadow(host, "Body"), "Spin");
    }
    s32 reflectTimer = host->mReflectTimer;
    if (reflectTimer > 0) host->mReflectTimer = reflectTimer - 1;
    if (!al::isGreaterStep(host, host->mFlyStep)) return;
    al::setNerve(host, &sPunpunBoomerangNrvBrake);
}

void PunpunBoomerangNrvReturn::execute(al::NerveKeeper* a1)
{
    sead::Vector3f returnAccel;
    sead::Vector3f vector;
    PunpunBoomerang* host = (PunpunBoomerang*)a1->mHost;
    vector.setMul(host->mMoveDir, *host->mParam->mBrakeStrength);
    returnAccel = vector;
    al::addVelocityLimit(host, returnAccel, host->mSpeed);
    if (al::isGreaterStep(host, 0x96)) host->kill();
}

void PunpunBoomerangNrvStop::execute(al::NerveKeeper* a1)
{
    sead::Vector3f dirToHost;
    sead::Vector3f vector;
    PunpunBoomerang* host = (PunpunBoomerang*)a1->mHost;
    if (al::isGreaterStep(host, *host->mParam->mStopStep)) {
        sead::Vector3f* vector3f = &al::getTrans(host->mHost);
        vector.setSub(*vector3f, al::getTrans(host));
        f32 z = vector.z;
        dirToHost.x = vector.x;
        dirToHost.z = z;
        dirToHost.y = 0.0f;
        if (!al::normalizeOrZero(&dirToHost)) host->mMoveDir = dirToHost;
        al::setNerve(host, &sPunpunBoomerangNrvReturn);
    }
}

void PunpunBoomerangNrvBrake::execute(al::NerveKeeper* a1)
{
    s32 b30[10];
    PunpunBoomerang* host = (PunpunBoomerang*)a1->mHost;
    if (al::isFirstStep(host)) al::setColliderRadius(host, 85.0f);
    f32 brakeStrength = *host->mParam->mBrakeStrength;
    f32 y = host->mMoveDir.y;
    f32 z = host->mMoveDir.z;
    field<f32>(b30, 0xC) = -host->mMoveDir.x;
    field<f32>(b30, 0x10) = -y;
    field<f32>(b30, 0x14) = -z;
    ((sead::Vector3f*)((s32)b30 + 0x18))->setMul(*(sead::Vector3f*)((s32)b30 + 0xC), brakeStrength);
    copy<3>(b30, (void*)((s32)b30 + 0x18));
    al::addVelocity(host, *(sead::Vector3f*)b30);
    if (al::isNearZero(al::getVelocity(host), 0.001f) || al::isReverseDirection(al::getVelocity(host), host->mMoveDir, 0.01f)) {
        al::setVelocityZero(host);
        al::setNerve(host, &sPunpunBoomerangNrvStop);
    }
}
