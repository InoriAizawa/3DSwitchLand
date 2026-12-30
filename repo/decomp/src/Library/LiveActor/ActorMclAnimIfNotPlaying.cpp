#include "Library/LiveActor/ActorMclAnimIfNotPlaying.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/ExecutorListIUseExecutorBase.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Types.hpp"

bool al::tryStartMclAnimIfNotPlaying(al::LiveActor* actor, const char* animName)
{
    s32 isStarted;
    if (al::isEqualString(animName, actor->mModelKeeper->mModelCtr->mMclAnim->getPlayingAnimName())) {
        isStarted = 0;
    } else {
        actor->mModelKeeper->mModelCtr->mMclAnim->startAnim(animName);
        isStarted = 1;
    }
    return isStarted;
}

void al::ExecutorListIUseExecutorBase::registerUser(void* user)
{
    mUsers[mUserNum] = user;
    mUserNum++;
}
