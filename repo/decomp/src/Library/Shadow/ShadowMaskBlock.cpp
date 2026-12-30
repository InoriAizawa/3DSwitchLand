#include "Library/Shadow/ShadowMaskBlock.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Shadow/ShadowShapeType.hpp"
#include "Library/Shadow/ShadowVolumeDraw.hpp"
#include "MapObj/FireBar.hpp"
#include "MapObj/ShadowObj.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

al::ShadowMask* al::createShadowMaskBlock(const char* name, const al::ActorInitInfo& info, sead::Vector3f* size, sead::Matrix34f* baseMtx, f32 dropLength, sead::Vector3f* transPtr, sead::Vector3f* scalePtr, sead::Vector3f* offset, sead::Vector3f* rotateDegree)
{
    al::ShadowMaskInfo maskInfo;
    maskInfo.mShapeType = cShadowShapeType_Block;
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

al::ShadowMask* al::createShadowMaskModel(const char* name, const al::ActorInitInfo& info, const char* archivePath, sead::Vector3f* size, f32 dropLength, sead::Matrix34f* baseMtx, sead::Vector3f* transPtr, sead::Vector3f* scalePtr, sead::Vector3f* offset, sead::Vector3f* rotateDegree)
{
    s32 maskInfo[16];
    al::ShadowMaskInfo shadowMaskInfo;
    ((al::ShadowMaskInfo*)maskInfo)->mShapeType = cShadowShapeType_Model;
    ((al::ShadowMaskInfo*)maskInfo)->mSize.x = size->x;
    ((al::ShadowMaskInfo*)maskInfo)->mSize.y = size->y;
    ((al::ShadowMaskInfo*)maskInfo)->mSize.z = size->z;
    ((al::ShadowMaskInfo*)maskInfo)->mOffset.x = offset->x;
    ((al::ShadowMaskInfo*)maskInfo)->mOffset.y = offset->y;
    ((al::ShadowMaskInfo*)maskInfo)->mOffset.z = offset->z;
    ((al::ShadowMaskInfo*)maskInfo)->mRotateDegree.x = rotateDegree->x;
    ((al::ShadowMaskInfo*)maskInfo)->mRotateDegree.y = rotateDegree->y;
    ((al::ShadowMaskInfo*)maskInfo)->mRotateDegree.z = rotateDegree->z;
    ((al::ShadowMaskInfo*)maskInfo)->mShadowName = name;
    ((al::ShadowMaskInfo*)maskInfo)->mArchivePath = archivePath;
    ((al::ShadowMaskInfo*)maskInfo)->mDropLength = dropLength;
    ((al::ShadowMaskInfo*)maskInfo)->mBaseMtx = baseMtx;
    ((al::ShadowMaskInfo*)maskInfo)->mTransPtr = transPtr;
    ((al::ShadowMaskInfo*)maskInfo)->mScalePtr = scalePtr;
    return al::createShadowVolume((*(al::ShadowMaskInfo*)maskInfo), info);
}
