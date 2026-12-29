#include "Enemy/Gorori.hpp"
#include "Enemy/GororiGenerator.hpp"
#include "Enemy/GororiParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/SwitchOnAreaGroupUpdate.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorOnGroundStep.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Nerve/GororiNrvDisappear.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

// A big rock breaks when it was thrown back for more than 5 frames in a row.
void Gorori::exeMove()
{
    sead::Vector3f startVelocity;
    sead::Vector3f fallVelocity;
    f32 y;
    f32 z;
    bool v = al::isFirstStep(this);
    if (v) {
        al::validateHitSensors(this);
        al::tryStartAction(this, "Wait");
        al::calcFrontDirByQuat(&startVelocity, this);
        startVelocity.setMul(startVelocity, mSpeed);
        al::setVelocity(this, startVelocity);
        al::onCollide(this);
        if (mIsStartLaunchReaction) al::startHitReaction(this, "\224\255\216\313" /* 発射 */);
    }
    bool v15 = al::isStep(this, mFilterStep);
    if (v15) al::setColliderFilterTriangle(this, NULL);
    if (!mFlags.mIsDead && al::isInDeathArea(al::getTrans(this))) {
        al::setNerve(this, &sGororiNrvDisappear);
        return;
    }
    sead::Vector3f* vector3f = &rp::getPlayerTrans();
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    f32 x32 = vector3f->x - vector3f2->x;
    f32 x33 = vector3f->y - vector3f2->y;
    f32 x34 = vector3f->z - vector3f2->z;
    GororiGenerator* generator = mGenerator;
    f32 playerDistanceSquared = x32 * x32 + x33 * x33 + x34 * x34;
    f32 shadowDistance = generator ? generator->mShadowDistance : 1000.0f;
    if (!(shadowDistance * shadowDistance > playerDistanceSquared)) {
        al::hideShadow(this);
    } else {
        al::showShadow(this);
    }
    bool isOnGround = al::isOnGround_002684F8(this, 0);
    updateVelocity(isOnGround);
    updateRoll(isOnGround);
    updateEffect(isOnGround, playerDistanceSquared);
    if (isOnGround) {
        if (!mIsOnGround) {
            sead::Vector3f* vector3f3 = &al::getVelocity(this);
            al::parallelizeVec(&fallVelocity, al::getGravity(this), *vector3f3);
            f32 x70 = fallVelocity.x;
            y = fallVelocity.y;
            z = fallVelocity.z;
            f32 landVolume = __builtin_sqrtf(x70 * x70 + y * y + z * z) * 0.083333336f;
            if (landVolume > 0.2f) {
                al::startSeByNameWithVolume(&((al::IUseAudioKeeper&)*this), "SeEmGororiLand", landVolume);
                if (playerDistanceSquared < 1000000.0f) al::startHitReaction(this, "\222\205\222\156" /* 着地 */);
            }
        }
        al::holdSeByName(&((al::IUseAudioKeeper&)*this), "SeEmLvGororiMove", 2);
    }
    if (isOnGround) {
        mTimeInAir = 0;
    } else {
        mTimeInAir++;
    }
    s32 reflectTimer = mReflectTimer;
    if (reflectTimer > 0) mReflectTimer = reflectTimer - 1;
    bool isReflected = mIsReflected;
    mIsOnGround = isOnGround;
    if (!isReflected) {
        mReflectCount = 0;
    } else {
        mReflectCount++;
    }
    mIsReflected = false;
    bool isBig = al::isEqualString(al::getModelName(this), "GororiBig");
    if (!isBig || mReflectCount <= 5) return;
    startBreak();
}
