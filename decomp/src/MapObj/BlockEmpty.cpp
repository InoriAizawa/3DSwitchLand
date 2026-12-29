#include "MapObj/BlockEmpty.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool BlockEmpty::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (al::isInWater(al::getTrans(this)) || mHitSeTimer > 0 || (!al::isMsgUpperPunch(msg) && !al::isMsgPlayerRollingAttack(msg))) return false;
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeOjBlockHittedHeadSolid");
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SePvDummyForVoiceStop");
    mHitSeTimer = 3;
    return false;
}

void BlockEmpty::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    al::tryStartAction(this, "Wait");
}

void BlockEmpty::init(const al::ActorInitInfo& info)
{
    if (!al::isObjectName(info, "BlockEmpty2x2")) {
        if (!al::isObjectName(info, "BlockEmptyTrickArt")) {
            al::initActorWithArchiveName(this, info, "BlockEmpty", NULL);
            al::setScaleAll(this, 1.0f);
            rp::initShadowByArg4AndArg5(this, info, &mClippingTrans);
        } else {
            al::initActorWithArchiveName(this, info, "BlockEmpty", "TrickArt");
            sead::Vector3f* vector3f = &al::getScale(this);
            al::setScaleAll(this, vector3f->x * 2.0f);
            sead::Vector3f* vector3f2 = &al::getScale(this);
            f32 scaleX = vector3f2->x;
            al::setClippingInfo(this, NULL, scaleX * (al::getClippingRadius(this) * 2.0f));
            rp::initShadowByArg4AndArg5(this, info, &mClippingTrans);
        }
    } else {
        al::initActorWithArchiveName(this, info, "BlockEmpty", "2x2");
        al::setScaleAll(this, 2.0f);
        rp::initShadowByArg4AndArg5(this, info, &mClippingTrans);
    }
    makeActorAppeared();
}

void BlockEmpty::control()
{
    s32 hitSeTimer = mHitSeTimer;
    if (hitSeTimer > 0) mHitSeTimer = hitSeTimer - 1;
}

BlockEmpty::BlockEmpty(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mHitSeTimer = 0;
    mClippingTrans.x = 0.0f;
    mClippingTrans.y = 0.0f;
    mClippingTrans.z = 0.0f;
}
