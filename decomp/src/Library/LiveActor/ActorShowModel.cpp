#include "Library/LiveActor/ActorShowModel.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "System/GetPlayerActor.hpp"
#include "Types.hpp"

bool rp::isPlayerStatueOnGround()
{
    s32 isOnGround;
    al::LiveActor* playerActor = getPlayerActor();
    s32 stateInfo = field<s32>(playerActor, 0x98);
    if (vcall<s32>(stateInfo, 0x2C) != 0) {
        al::LiveActor* statuePlayer = getPlayerActor();
        s32 statueStateInfo = field<s32>(statuePlayer, 0x98);
        if (vcall<s32>(statueStateInfo, 0x0) != 0) {
            isOnGround = 1;
            return isOnGround;
        }
    }
    isOnGround = 0;
    return isOnGround;
}

void CourseSelectPlayer::show()
{
    al::showModelIfHide(mActor);
}

void al::showModelIfHide(al::LiveActor* actor)
{
    if (actor->mFlags.mIsHideModel) {
        if (!actor->mFlags.mIsDead && !actor->mFlags.mIsClipped) {
            al::ModelKeeper* modelKeeper = actor->mModelKeeper;
            if (modelKeeper) modelKeeper->show();
            if (actor->mShadowKeeper && !actor->mFlags.mIsHideShadow) al::validateShadow(actor);
            alActorSystemFunction::addToExecutorDraw(actor);
        }
        actor->mFlags.mIsHideModel = false;
    }
}
