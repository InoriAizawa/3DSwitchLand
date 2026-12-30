#include "Library/Shadow/ShadowMaskPyramid.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Shadow/ShadowShapeType.hpp"
#include "Library/Shadow/ShadowVolumeDraw.hpp"
#include "MapObj/FireBar.hpp"
#include "MapObj/ShadowObj.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

al::ShadowMask* al::createShadowMaskPyramid(const char* name, const al::ActorInitInfo& info, sead::Vector3f* size, sead::Matrix34f* baseMtx, f32 dropLength, sead::Vector3f* transPtr, sead::Vector3f* scalePtr, sead::Vector3f* offset, sead::Vector3f* rotateDegree)
{
    al::ShadowMaskInfo maskInfo;
    maskInfo.mShapeType = cShadowShapeType_Pyramid;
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
