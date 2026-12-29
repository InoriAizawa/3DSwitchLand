#include "Boss/BunbunDamageTrack.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/BunbunDamageTrackNrvBurn.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void BunbunDamageTrack::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorPlayer(other)) return;
    al::sendMsgEnemyAttack(other, self);
}

void BunbunDamageTrack::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "BunbunDamageTrack", NULL);
    al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "BunbunDamageTrack", &mEffectMtx);
    al::invalidateClipping(this);
    al::initNerve(this, &sBunbunDamageTrackNrvBurn, 0);
    makeActorDead();
}

void BunbunDamageTrack::kill()
{
    al::tryDeleteEffect(&((al::IUseEffectKeeper&)*this), "BunbunDamageTrack");
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeBmBunbunFireOut");
    al::LiveActor::kill();
}

void BunbunDamageTrack::appear()
{
    al::LiveActor::appear();
}

BunbunDamageTrack::BunbunDamageTrack(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    nn::math::MTX34Copy(&mEffectMtx, &sIdentityMatrix34);
}

sead::Matrix34f* BunbunDamageTrack::getBaseMtx()
{
    return &mEffectMtx;
}

void BunbunDamageTrackNrvBurn::execute(al::NerveKeeper* a1)
{
    BunbunDamageTrack* host = (BunbunDamageTrack*)a1->mHost;
    al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeBmLvBunbunFireBurn", 2);
    if (al::isStep(host, 0xB4)) host->kill();
}
