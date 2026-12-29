#include "Library/Shadow/ShadowMaskConeCube.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Joint/JointLookAtAppend.hpp"
#include "Library/LiveActor/JointLookAtAppend.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Shadow/ShadowShapeType.hpp"
#include "Library/Shadow/ShadowVolumeDraw.hpp"
#include "MapObj/FireBar.hpp"
#include "MapObj/ShadowObj.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::appendJointLookAt(al::JointLookAtController* controller, al::LiveActor* actor, const char* jointName, sead::Vector2f* rangeYaw, f32 rate, sead::Vector2f* rangePitch, sead::Vector3f* jointFront, sead::Vector3f* jointUp)
{
    controller->appendJoint(actor->mModelKeeper->findJointIndex(jointName), rangeYaw, rangePitch, rate, jointFront, jointUp);
}

// Like its sisters called only by al::ShadowKeeper::init, for the shadow masks of an actor's file.
al::ShadowMask* al::createShadowMaskCone(const char* name, const al::ActorInitInfo& info, sead::Vector3f* size, sead::Matrix34f* baseMtx, f32 dropLength, sead::Vector3f* transPtr, sead::Vector3f* scalePtr, sead::Vector3f* offset, sead::Vector3f* rotateDegree)
{
    al::ShadowMaskInfo maskInfo;
    maskInfo.mShapeType = cShadowShapeType_Cone;
    maskInfo.mSize.x = size->x;
    maskInfo.mSize.y = size->y;
    maskInfo.mSize.z = size->z;
    maskInfo.mOffset.x = offset->x;
    maskInfo.mOffset.y = offset->y;
    maskInfo.mOffset.z = offset->z;
    maskInfo.mRotateDegree.x = rotateDegree->x;
    maskInfo.mRotateDegree.y = rotateDegree->y;
    f32 rotateZ = rotateDegree->z;
    maskInfo.mShadowName = name;
    maskInfo.mBaseMtx = baseMtx;
    maskInfo.mRotateDegree.z = rotateZ;
    maskInfo.mDropLength = dropLength;
    maskInfo.mTransPtr = transPtr;
    maskInfo.mScalePtr = scalePtr;
    return al::createShadowVolume(maskInfo, info);
}

al::ShadowMask* al::createShadowMaskCube(const char* name, const al::ActorInitInfo& info, sead::Matrix34f* baseMtx, sead::Vector3f* transPtr, f32 sizeX, f32 sizeZ, f32 sizeY, f32 dropLength, sead::Vector3f* scalePtr, sead::Vector3f* offset, sead::Vector3f* rotateDegree)
{
    al::ShadowMaskInfo maskInfo;
    maskInfo.mShapeType = cShadowShapeType_Cube;
    maskInfo.mSize.x = sizeX;
    maskInfo.mSize.y = sizeY;
    maskInfo.mSize.z = sizeZ;
    maskInfo.mOffset.x = offset->x;
    maskInfo.mOffset.y = offset->y;
    maskInfo.mOffset.z = offset->z;
    maskInfo.mRotateDegree.x = rotateDegree->x;
    maskInfo.mRotateDegree.y = rotateDegree->y;
    f32 rotateZ = rotateDegree->z;
    maskInfo.mShadowName = name;
    maskInfo.mRotateDegree.z = rotateZ;
    maskInfo.mBaseMtx = baseMtx;
    maskInfo.mTransPtr = transPtr;
    maskInfo.mScalePtr = scalePtr;
    maskInfo.mDropLength = dropLength;
    return al::createShadowVolume(maskInfo, info);
}
