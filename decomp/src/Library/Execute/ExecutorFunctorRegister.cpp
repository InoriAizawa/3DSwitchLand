#include "Library/Execute/ExecutorFunctorRegister.hpp"

#include "Library/Execute/ExecuteTableHolderDrawRegisterUser.hpp"
#include "Library/Execute/ExecuteTableHolderUpdateRegister.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void al::registerExecutorFunctor(const char* listName, const al::FunctorBase& functor)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mExecuteDirector->registerFunctor(functor, listName);
}

void al::ExecuteDirector::registerFunctor(const al::FunctorBase& functor, const char* listName)
{
    mUpdateTable->tryRegisterFunctor(functor, listName);
    for (s32 i = 0; mDrawTableNum > i; i++) {
        mDrawTables[i]->tryRegisterFunctor(functor, listName);
    }
}
