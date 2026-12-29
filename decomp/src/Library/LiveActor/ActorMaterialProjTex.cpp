#include "Library/LiveActor/ActorMaterialProjTex.hpp"

#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/ProjTex1dCtrlFollowTransY.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::initMaterialProjTex1dFollowTransY(al::LiveActor* actor, f32 offset, f32 heightScale)
{
    al::ActorMaterialCtrl* actorMaterialCtrl = actor->mActorMaterialCtrl;
    if (!actorMaterialCtrl) {
        void* newMaterialCtrl = operator new(4);
        if (!newMaterialCtrl) {
            actorMaterialCtrl = NULL;
        } else {
            new (newMaterialCtrl) al::ActorMaterialCtrl();
            actorMaterialCtrl = (al::ActorMaterialCtrl*)newMaterialCtrl;
        }
    }
    void* projTexCtrl = operator new(16);
    void* newProjTexCtrl = projTexCtrl;
    if (newProjTexCtrl) {
        projTexCtrl = newProjTexCtrl;
        new (projTexCtrl) al::ProjTex1dCtrlFollowTransY(&al::getTransPtr(actor)->y, offset, heightScale);
    }
    field<s32>(actorMaterialCtrl, 0x0) = (s32)projTexCtrl;
    actor->initActorMaterialCtrl(actorMaterialCtrl);
}
