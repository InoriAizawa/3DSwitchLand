#include "Player/PlayerHandControlJoint.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/Skeleton.hpp"
#include "Library/Nw/TransformPose.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

PlayerHandControlJoint::PlayerHandControlJoint(al::LiveActor* model, const char* jointName, s32 side)
{
    mModel = model;
    mJointName = jointName;
    mSide = side;
}

void al::calcJointLocalTrans(sead::Vector3f* trans, al::LiveActor* actor, const char* jointName)
{
    al::ModelKeeper* modelKeeper = actor->mModelKeeper;
    s32 v = modelKeeper->findJointIndex(jointName);
    nw::gfx::Model* gfxModel = modelKeeper->mModelCtr->mGfxModel;
    if (v < 0) {
        *trans = *&sead::Vector3f::zero;
        return;
    }
    nw::gfx::Skeleton* skeleton = al::getModelSkeleton(gfxModel);
    nw::gfx::CalculatedTransform** p = &skeleton->getLocalTransformPose()->mBegin;
    nw::gfx::CalculatedTransform* p2 = *p;
    if (v < (s32)((u8*)p[1] + -(s32)p2) >> 6) modelKeeper = (al::ModelKeeper*)&p2[v];
    trans->x = flt((s32)modelKeeper->mSilhouetteModel);
    trans->y = field<f32>(modelKeeper, 0x1C);
    trans->z = field<f32>(modelKeeper, 0x2C);
}

f32 PlayerHandControlJoint::getFrame()
{
    sead::Vector3f vector;
    al::calcJointLocalTrans(&vector, mModel, "PartsControl");
    s32 side = mSide;
    return side == 0x4C ? vector.x : (side != 0x52 ? 0.0f : vector.y);
}
