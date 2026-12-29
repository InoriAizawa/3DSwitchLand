#include "Player/PlayerHeadPos.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "System/GetPlayerActor.hpp"
#include "Types.hpp"

void al::getLayoutCameraPlayerPos(sead::Vector3f* outPos)
{
    rp::getPlayerHeadPos(outPos);
}

void rp::getPlayerHeadPos(sead::Vector3f* outPos)
{
    *outPos = al::getHitSensor(getPlayerActor(), "Head")->mPosition;
}

void al::LiveActorGroup::killAll()
{
    for (s32 i = 0; mActorNum > i; i++) {
        al::LiveActor* actors = mActors[i];
        actors->kill();
    }
}
