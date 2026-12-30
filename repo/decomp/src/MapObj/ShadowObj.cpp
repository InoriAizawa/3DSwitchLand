#include "MapObj/ShadowObj.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Shadow/ShadowMaskBase.hpp"
#include "Library/Shadow/ShadowShapeType.hpp"
#include "Library/Shadow/ShadowVolume.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchInitKill.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::ShadowMaskBase::updateRotateQuat()
{
    makeQuat(&mRotateQuat, mRotateDegree.x * 0.017453292f, mRotateDegree.y * 0.017453292f, mRotateDegree.z * 0.017453292f);
}

void al::ShadowVolume::initShadowVolume(const al::ShadowMaskInfo& info, const al::ActorInitInfo& initInfo)
{
    mShapeType = info.mShapeType;
    mOffset = info.mOffset;
    mRotateDegree = info.mRotateDegree;
    updateRotateQuat();
    mShadowName = info.mShadowName;
    if (info.mBaseMtx != NULL) {
        mTransPtr = NULL;
        mBaseMtx = info.mBaseMtx;
    } else {
        mBaseMtx = NULL;
        mTransPtr = info.mTransPtr;
    }
    mScalePtr = info.mScalePtr;
    mSize = info.mSize;
    mDropLength = info.mDropLength;

    const char* archivePath = "ObjectData/ShadowVolumeCone";
    if (info.mShapeType == cShadowShapeType_Cone) {
        archivePath = "ObjectData/ShadowVolumeCone";
    } else if (info.mShapeType == cShadowShapeType_Pyramid) {
        archivePath = "ObjectData/ShadowVolumePyramid";
    } else if (info.mShapeType == cShadowShapeType_Sphere) {
        archivePath = "ObjectData/ShadowVolumeSphere";
    } else if (info.mShapeType == cShadowShapeType_Cylinder) {
        archivePath = "ObjectData/ShadowVolumeCylinder";
    } else if (info.mShapeType == cShadowShapeType_Cube) {
        archivePath = "ObjectData/ShadowVolumeCube";
    } else if (info.mShapeType == cShadowShapeType_Block) {
        archivePath = "ObjectData/ShadowVolumeBlock";
    } else if (info.mShapeType == cShadowShapeType_Model && info.mArchivePath != NULL) {
        archivePath = info.mArchivePath;
    }
    initModel(initInfo, archivePath);
}

void ShadowObj::control()
{
    sead::Quatf* quatf = &al::getQuat(this);
    f32 x5 = quatf->x;
    f32 y = quatf->y;
    f32 z = quatf->z;
    mRotateQuat.w = quatf->w;
    mRotateQuat.x = x5;
    mRotateQuat.y = y;
    mRotateQuat.z = z;
    al::ShadowVolume::control();
}

void ShadowObj::init(const al::ActorInitInfo& info)
{
    s32 shadowMaskInfo[16];
    s32 sizeX;
    s32 sizeY;
    s32 shapeArg;
    s32 sizeZ[2];
    s32 shapeType;
    al::initActorSRT(this, info);
    al::initActorClipping(this, info);
    al::initGroupClipping(this, info, 6);
    al::initStageSwitchKill(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchKill(this);
    sizeX = 0x64;
    sizeY = 0x64;
    shapeArg = -1;
    field<s32>(sizeZ, 0x0) = 0x64;
    al::tryGetArg0(&shapeArg, info);
    al::tryGetArg1(&sizeX, info);
    al::tryGetArg2(&sizeY, info);
    al::tryGetArg3((s32*)sizeZ, info);
    al::getScalePtr(this)->x = (f32)sizeX;
    al::getScalePtr(this)->y = (f32)sizeY;
    sead::Vector3f* vector3f = al::getScalePtr(this);
    s32 clippingRadius = field<s32>(sizeZ, 0x0);
    vector3f->z = (f32)clippingRadius;
    s32 sizeY2 = sizeY;
    s32 sizeX2 = sizeX;
    if (sizeX2 >= sizeY2) {
        clippingRadius = sizeX2;
    } else if (sizeY2 >= clippingRadius) {
        clippingRadius = sizeY2;
    }
    al::setClippingInfo(this, al::getTransPtr(this), (f32)clippingRadius);
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mShapeType = (ShadowShapeType)0;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mSize.x = 1.0f;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mSize.y = 1.0f;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mSize.z = 1.0f;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mOffset.x = 0.0f;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mOffset.y = 0.0f;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mOffset.z = 0.0f;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mRotateDegree.x = 0.0f;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mRotateDegree.y = 0.0f;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mRotateDegree.z = 0.0f;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mDropLength = 0.0f;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mShadowName = NULL;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mArchivePath = NULL;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mBaseMtx = NULL;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mTransPtr = NULL;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mScalePtr = NULL;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mScalePtr = al::getScalePtr(this);
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mTransPtr = al::getTransPtr(this);
    s32 shapeArg2 = shapeArg;
    ((al::ShadowMaskInfo*)shadowMaskInfo)->mShadowName = "ShadowObj";
    if (shapeArg2 <= 0) {
        ((al::ShadowMaskInfo*)shadowMaskInfo)->mShapeType = cShadowShapeType_Cube;
    } else {
        if (shapeArg2 == 1) {
            shapeType = 4;
        } else if (shapeArg2 == 2) {
            shapeType = 5;
        } else if (shapeArg2 == 3) {
            shapeType = 6;
        } else {
            if (shapeArg2 != 4) goto L6D;
            shapeType = 3;
        }
        ((al::ShadowMaskInfo*)shadowMaskInfo)->mShapeType = (ShadowShapeType)shapeType;
    }
L6D:;
    initShadowVolume((*(al::ShadowMaskInfo*)shadowMaskInfo), info);
    al::ShadowVolume::initShadowMask(info, "\211\145\203\173\203\212\203\205\201\133\203\200" /* 影ボリューム */);
    al::validateClipping(this);
    makeActorAppeared();
}

ShadowObj::ShadowObj(const char* name)
    : al::ShadowVolume(name)
{

}
