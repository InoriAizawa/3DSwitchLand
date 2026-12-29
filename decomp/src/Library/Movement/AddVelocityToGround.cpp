#include "Library/Movement/AddVelocityToGround.hpp"

#include "Library/Collision/ColliderCheckPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Shadow/ShadowVolume.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::addVelocityToGround(al::LiveActor* actor, s32 step, f32 accel)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    sead::Vector3f* velocityPtr = (sead::Vector3f*)vcall<s32>(poseKeeper, 0x20);
    velocityPtr->setMulAdd(-accel, al::getOnGroundNormal(actor, step), *velocityPtr);
}

void al::ShadowVolume::initModel(const al::ActorInitInfo& info, const char* archivePath)
{
    sead::Matrix34f baseMtx;
    al::ModelKeeper* modelKeeper;
    modelKeeper = new al::ModelKeeper();
    (modelKeeper)->initResource(archivePath, NULL, false);
    al::initShadowVolumeMaterial(modelKeeper);
    (modelKeeper)->createModel(1, NULL);
    mModelKeeper = modelKeeper;
    al::ActorPoseKeeperBase* poseKeeper = mPoseKeeper;
    vcall<void>(poseKeeper, 0x40, (s32)&baseMtx);
    al::ActorPoseKeeperBase* poseKeeper2 = mPoseKeeper;
    al::setModelMtxAndScale(this, baseMtx, *(sead::Vector3f*)vcall<s32>(poseKeeper2, 0x4));
}
