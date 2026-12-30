#include "Library/Model/SilhouetteModel.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::SilhouetteModel::movement()
{

}

void al::initFixedModel(al::LiveActor* actor, const al::ActorInitInfo& info, const char* archivePath, s32 blendAnimMax, const char* silhouettePath, const char* animArchivePath, al::LiveActor* original, const char* silhouetteExecutorName)
{
    sead::Matrix34f baseMtx;
    al::ModelKeeper* modelKeeper;
    modelKeeper = new al::ModelKeeper();
    (modelKeeper)->initResource(archivePath, animArchivePath, false);
    (modelKeeper)->createModel(blendAnimMax, original ? original->mModelKeeper->mModelCtr : NULL);
    actor->mModelKeeper = modelKeeper;
    if (!original) {
        (modelKeeper)->enableMaterialFog();
        void* silhouetteModel = operator new(0x64);
        if (silhouetteModel) {
            baseMtx.m[0][0] = flt((s32)silhouetteExecutorName);
            (s32&)baseMtx.m[0][1] = 1;
            new (silhouetteModel) al::SilhouetteModel(actor, info, silhouettePath, (const char*)bits(baseMtx.m[0][0]), bits(baseMtx.m[0][1]));
        }
        field<s32>(modelKeeper, 0xC) = (s32)silhouetteModel;
        al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
        vcall<void>(poseKeeper, 0x40, (s32)&baseMtx);
        al::ActorPoseKeeperBase* poseKeeper2 = actor->mPoseKeeper;
        al::setModelMtxAndScale(actor, baseMtx, *(sead::Vector3f*)vcall<s32>(poseKeeper2, 0x4));
    }
}

al::SilhouetteModel::SilhouetteModel(al::LiveActor* parent, const al::ActorInitInfo& info, const char* archivePath, const char* executorName, s32 isFixedModel)
    : al::LiveActor("\203\126\203\213\203\107\203\142\203\147\203\202\203\146\203\213" /* シルエットモデル */)
{
    mParent = parent;
    mPoseKeeper = parent->mPoseKeeper;
    if (isFixedModel == 0) {
        al::initActorModelSilhouette(this, info, archivePath, 0, NULL, NULL, parent);
    } else {
        al::initFixedModel(this, info, archivePath, 0, NULL, NULL, parent, executorName);
    }
    al::initExecutor(this, info, executorName);
    al::LiveActor::makeActorAppeared();
}
