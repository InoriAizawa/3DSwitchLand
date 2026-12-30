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
