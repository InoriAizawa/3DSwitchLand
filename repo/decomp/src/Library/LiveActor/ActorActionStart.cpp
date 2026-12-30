#include "Library/LiveActor/ActorActionStart.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"

bool al::tryStartAction(al::LiveActor* actor, const char* actionName)
{
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) {
        bool v = actorActionKeeper->startActionWithAnim(actionName);
        if (v) return v;
    }
    al::tryStartSklAnimIfExist(actor, actionName, 0);
    al::tryStartMatAnimIfExist(actor, actionName, 0);
    al::tryStartMclAnimIfExist(actor, actionName);
    al::tryStartMtpAnimIfExist(actor, actionName);
    al::tryStartMtsAnimIfExist(actor, actionName);
    return al::tryStartVisAnimIfExist(actor, actionName);
}
