#include "Boss/KoopaFireParts.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Boss/KoopaFire.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/CameraLookDir.hpp"
#include "Library/Camera/SceneCameraFovy.hpp"
#include "Library/Clipping/ViewFrustumIsInFrustum.hpp"
#include "Library/Collision/CollidedCeiling.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorHitReactionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/KoopaFireNrvFly.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Screen/TopScreenAspect.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void KoopaFire::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isSensorPlayer(other) && mHitPlayerTimer == 0) {
        if (al::sendMsgEnemyAttack(other, self)) {
            mHitPlayerTimer = 0xA;
            al::startHitReactionHit(this);
        }
    } else if (al::isSensorEnemy(other) && mTime > 6 && mHitEnemyTimer == 0 && al::sendMsgPlayerFireBallAttack(other, self)) {
        mHitEnemyTimer = 0xA;
        al::startHitReactionHit(this);
    }
}

void KoopaFire::setNear()
{
    mIsCheckBreak = true;
    mIsKillOnCollide = true;
}

void KoopaFire::setLong()
{
    mIsCheckBreak = true;
    mIsKillOnCollide = false;
}

void KoopaFire::shoot(const sead::Vector3f& trans, const sead::Vector3f& velocity, s32 lifeTime, f32 scaleRate, const char* effectName)
{
    al::setScaleAll(this, scaleRate);
    al::setTrans(this, trans);
    al::setVelocity(this, velocity);
    al::normalize(al::getFrontPtr(this), velocity);
    sead::Vector3f* front = &al::getFront(this);
    if (al::isParallelDirection(al::getGravity(this), *front, 0.01f)) {
        sead::Vector3f* curFront = &al::getFront(this);
        al::turnRandomVector(al::getFrontPtr(this), *curFront, 0.01f);
    }
    mTime = 0;
    mLifeTime = lifeTime;
    mHitPlayerTimer = 0;
    mHitEnemyTimer = 0;
    mIsCheckBreak = false;
    mIsBreakOnce = false;
    mIsKillOnCollide = false;
    appear();
    al::emitEffect(&((al::IUseEffectKeeper&)*this), effectName, NULL);
}

void KoopaFire::init(const al::ActorInitInfo& info)
{
    al::initNerve(this, &sKoopaFireNrvFly, 0);
    al::initActorWithArchiveName(this, info, mActorName, NULL);
    if (al::isEqualString(mActorName, "KoopaFireLong")) {
        mIsLong = true;
        mViewFrustum = new al::ViewFrustum();
    }
    al::onDrawClipping(this);
    makeActorDead();
}

void KoopaFire::kill()
{
    al::startHitReactionDisappear(this);
    al::LiveActor::kill();
}

void KoopaFire::appear()
{
    al::LiveActor::appear();
    al::setNerve(this, &sKoopaFireNrvFly);
}

void KoopaFireNrvFly::execute(al::NerveKeeper* a1)
{
    s32 b48[12];
    KoopaFire* host = (KoopaFire*)a1->mHost;
    if (host->mIsCheckBreak) {
        if (!host->mIsLong) {
            copy<3>((void*)((s32)b48 + 0x14), (void*)&sKoopaFireCheckOffset);
        } else {
            copy<3>((void*)((s32)b48 + 0x14), (void*)&sead::Vector3f::zero);
        }
        f32 radius = al::getSensorRadius(host);
        ((sead::Vector3f*)((s32)b48 + 32))->setAdd(al::getTrans(host), *(sead::Vector3f*)((s32)b48 + 0x14));
        copy<3>((void*)((s32)b48 + 8), (void*)((s32)b48 + 32));
        if (al::checkStrikeSphere_002673A8(*(sead::Vector3f*)((s32)b48 + 8), NULL, NULL, radius) != 0) {
            al::HitSensor* wallSensor = al::getConnectedSensor(*al::getStrikeSphereInfo(0));
            if (wallSensor) {
                if (!al::sendMsg53(wallSensor, al::getHitSensor(host, NULL))) {
                    if (host->mIsKillOnCollide) host->kill();
                } else if (host->mIsBreakOnce) {
                    host->mIsCheckBreak = false;
                }
            }
        }
    }
    al::calcCameraLookDir((sead::Vector3f*)b48);
    sead::Vector3f* trans = &al::getTrans(host);
    ((sead::Vector3f*)((s32)b48 + 16))->setSub(*trans, *al::getSceneCameraPos());
    if (field<f32>(b48, 0x0) * field<f32>(b48, 0x10) + field<f32>(b48, 0x4) * field<f32>(b48, 0x14) + field<f32>(b48, 0x8) * field<f32>(b48, 0x18) >= -300.0f) {
        if (host->mViewFrustum && host->mIsCheckBreak) {
            f32 aspect = al::getTopScreenAspect();
            f32 fovy = al::getSceneCameraFovyDegree();
            sead::Matrix34f* viewMtx = al::getSceneCameraViewMtxPtr();
            host->mViewFrustum->set(viewMtx, fovy, aspect, 0.0f, 10000.0f);
            if (!host->mViewFrustum->isInsideTop(al::getTrans(host), 200.0f)) host->mIsCheckBreak = false;
        }
        s32 time = host->mTime;
        if (host->mLifeTime <= time) {
            host->kill();
            return;
        }
        host->mTime = time + 1;
        s32 hitPlayerTimer = host->mHitPlayerTimer;
        if (hitPlayerTimer > 0) host->mHitPlayerTimer = hitPlayerTimer - 1;
        s32 hitEnemyTimer = host->mHitEnemyTimer;
        if (hitEnemyTimer > 0) host->mHitEnemyTimer = hitEnemyTimer - 1;
        if (!host->mIsLong) {
            if (al::isValidAudioKeeper(&((al::IUseAudioKeeper&)*host))) al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeBmLvKoopaFireFlying", 2);
        } else if (al::isValidAudioKeeper(&((al::IUseAudioKeeper&)*host))) {
            al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeBmLvKoopaLastFireLongFly", 2);
        }
    } else {
        host->makeActorDead();
    }
}

KoopaFire::KoopaFire(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mTime = 0;
    mLifeTime = 0;
    mHitPlayerTimer = 0;
    mHitEnemyTimer = 0;
    mIsLong = false;
    mIsCheckBreak = false;
    mIsBreakOnce = false;
    mIsKillOnCollide = false;
    mViewFrustum = NULL;
}

bool al::ViewFrustum::isInsideTop(const sead::Vector3f& pos, f32 radius)
{
    sead::Vector3f offset;
    offset.setSub(pos, mPosition);
    f32 offsetX = offset.x;
    f32 offsetY = offset.y;
    f32 offsetZ = offset.z;
    return mTanY * (mFrontDir.x * offsetX + mFrontDir.y * offsetY + mFrontDir.z * offsetZ) + mSecantY * radius < mUpDir.x * offsetX + mUpDir.y * offsetY + mUpDir.z * offsetZ ? 0 : 1;
}
