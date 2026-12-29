#include "Boss/KoopaBeam.hpp"

#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/SeEmitterFind.hpp"
#include "Library/Sound/SeEmitterName.hpp"
#include "Library/Sound/SePositionReset.hpp"
#include "Library/Sound/SeStop.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/LavaGeyser.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPropertyFront.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool KoopaBeam::isHitRing(al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f diff;
    sead::Vector3f ringPoint;
    sead::Vector3f vector;
    sead::Vector3f toOther;
    sead::Vector3f upDir;
    vector.setSub(other->mPosition, self->mPosition);
    toOther = vector;
    al::calcUpDir(&upDir, this);
    al::verticalizeVec(&ringPoint, upDir, toOther);
    f32 radius = self->mRadius;
    f32 x13 = ringPoint.x;
    f32 y = ringPoint.y;
    f32 z = ringPoint.z;
    f32 distance = __builtin_sqrtf(x13 * x13 + y * y + z * z);
    if (distance > 0.0f) {
        f32 scale = radius / distance;
        ringPoint.x = x13 * scale;
        ringPoint.y = y * scale;
        ringPoint.z = z * scale;
    }
    diff.setSub(ringPoint, toOther);
    f32 x20 = diff.x;
    f32 y2 = diff.y;
    f32 z2 = diff.z;
    return __builtin_sqrtf(x20 * x20 + y2 * y2 + z2 * z2) < other->mRadius ? 1 : 0;
}

void KoopaBeam::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorPlayer(other)) {
        if (al::isSensorEnemy(other) && isHitRing(self, other) && al::sendMsg50(other, self)) goto L26;
    } else if (isHitRing(self, other) && al::sendMsgEnemyAttack(other, self)) {
        goto L26;
    }
    return;
L26:;
    al::startHitReactionHit(this);
}

void KoopaBeam::shoot(const sead::Vector3f& trans)
{
    al::setTrans(this, trans);
    al::tryStartAction(this, "Expand");
    al::setSklAnimFrame(this, 0, 20.0f);
    al::setSklAnimFrameRate(this, 0, al::getSklAnimFrameMax(this, 0) * 0.011111111f);
    appear();
}

void KoopaBeam::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "KoopaBeam", NULL);
    makeActorDead();
    al::getSeEmitter(&((al::IUseAudioKeeper&)*this), "Default")->unk1C = (s32)&mRadius;
}

void KoopaBeam::kill()
{
    al::setSensorRadius(this, "Beam", 0.0f);
    al::LiveActor::kill();
}

void KoopaBeam::appear()
{
    mStep = 0x14;
    mStepMax = 0x5A;
    al::LiveActor::appear();
    al::hideModelIfShow(this);
    al::startLevelSeByName(&((al::IUseAudioKeeper&)*this), "SeBmLvKoopaBeamExpand");
    mRadius = 0.0f;
}

void KoopaBeam::control()
{
    f32 x = (f32)mStep * 1600.0f * 0.011111111f;
    mRadius = x;
    al::setSensorRadius(this, "Beam", x);
    s32 step = mStep;
    if (step < mStepMax) {
        mStep = step + 1;
    } else {
        al::stopSeByName(&((al::IUseAudioKeeper&)*this), "SeBmLvKoopaBeamExpand", 0);
        al::startHitReactionDisappear(this);
        kill();
    }
}

KoopaBeam::KoopaBeam(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mStepMax = 0x5A;
    mStep = 0x14;
    mRadius = 0.0f;
}

S_001E5720* al::getSeEmitter(al::IUseAudioKeeper* user, const sead::SafeString& name)
{
    const char* p = name.cstr();
    al::AudioKeeper* audioKeeper = user->getAudioKeeper();
    al::SeEmitter* seEmitter = al::tryFindSeEmitter(&audioKeeper->mEmitterHolder->mEmitters, p);
    return (S_001E5720*)seEmitter->mSource;
}
