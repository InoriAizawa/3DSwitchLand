#include "Library/Execute/ExecuteRequestKeeper.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/ExecuteTableHolderUpdateRegister.hpp"
#include "Library/Execute/ExecutorActorExecuteBaseActors.hpp"
#include "Library/Execute/ExecutorActorModelDrawBase.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Types.hpp"

void al::ExecuteRequestKeeper::executeAddDraw()
{
    al::ExecuteRequestInfo* addDraw = mAddDraw;
    for (s32 i = 0; addDraw->mActorNum > i; i++) {
        al::LiveActor* actors = addDraw->mActors[i];
        al::ExecutorActorModelDrawBase* drawer = actors->mActorExecuteInfo->mDrawer;
        drawer->addModel(actors->mModelKeeper->mModelCtr->mGfxModel, actors->mActorLightCtrl, actors->mActorMaterialCtrl);
    }
    addDraw->mActorNum = 0;
}

void al::ExecuteDirector::execute()
{
    mRequestKeeper->executeAddMovement();
    mRequestKeeper->executeAddDraw();
    mUpdateTable->execute();
    mRequestKeeper->executeRemoveMovement();
    mRequestKeeper->executeRemoveDraw();
}

void al::ExecuteRequestKeeper::executeRemoveDraw()
{
    al::ExecuteRequestInfo* removeDraw = mRemoveDraw;
    for (s32 i = 0; removeDraw->mActorNum > i; i++) {
        al::LiveActor* actors = removeDraw->mActors[i];
        al::ExecutorActorModelDrawBase* drawer = actors->mActorExecuteInfo->mDrawer;
        drawer->removeModel(actors->mModelKeeper->mModelCtr->mGfxModel);
    }
    removeDraw->mActorNum = 0;
}

void al::ExecuteRequestKeeper::executeAddMovement()
{
    al::ExecuteRequestInfo* addMovement = mAddMovement;
    for (s32 i = 0; addMovement->mActorNum > i; i++) {
        al::LiveActor* actors = addMovement->mActors[i];
        al::ActorExecuteInfo* actorExecuteInfo = actors->mActorExecuteInfo;
        for (s32 j = 0; actorExecuteInfo->mUpdaterNum > j; j++) {
            actorExecuteInfo->mUpdaters[j]->addActor(actors);
        }
    }
    addMovement->mActorNum = 0;
}

void al::ExecuteRequestKeeper::executeRemoveMovement()
{
    al::ExecuteRequestInfo* removeMovement = mRemoveMovement;
    for (s32 i = 0; removeMovement->mActorNum > i; i++) {
        al::LiveActor* actors = removeMovement->mActors[i];
        al::ActorExecuteInfo* actorExecuteInfo = actors->mActorExecuteInfo;
        for (s32 j = 0; actorExecuteInfo->mUpdaterNum > j; j++) {
            actorExecuteInfo->mUpdaters[j]->removeActor(actors);
        }
    }
    removeMovement->mActorNum = 0;
}
