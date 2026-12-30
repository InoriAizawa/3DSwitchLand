#include "Library/Execute/ExecutorUserRegister.hpp"

#include "Library/Execute/ExecuteTableHolderDrawRegisterUser.hpp"
#include "Library/Execute/ExecuteTableHolderUpdateRegister.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

al::EffectObjectInfo::EffectObjectInfo()
{
    mObjectName = NULL;
    mEffectNum = 0;
    mEffectInfos = NULL;
}

// The user has two virtual functions: the first for its turn among the updates, the second for its turn among the drawing.
void al::registerExecutorUser(void* user, const char* listName)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mExecuteDirector->registerUser(user, listName);
}

void al::ExecuteDirector::registerUser(void* user, const char* listName)
{
    mUpdateTable->tryRegisterUser(user, listName);
    for (s32 i = 0; mDrawTableNum > i; i++) {
        mDrawTables[i]->tryRegisterUser(user, listName);
    }
}
