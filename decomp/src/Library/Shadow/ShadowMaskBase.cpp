#include "Library/Shadow/ShadowMaskBase.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::ShadowMaskBase::initShadowMask(const al::ActorInitInfo& info, const char* executorName)
{

}

void al::ShadowMaskBase::updateShadowMask()
{

}

al::ShadowMaskBase::ShadowMaskBase(const char* name)
    : al::LiveActor(name)
{
    mShapeType = 0;
    mBaseMtx = NULL;
    mTransPtr = NULL;
    mScalePtr = NULL;
    mShadowName = NULL;
    unk74 = 0;
    unk78 = 0;
    mSize.x = 1.0f;
    mSize.y = 1.0f;
    mSize.z = 1.0f;
    mOffset.x = 0.0f;
    mOffset.y = 0.0f;
    mOffset.z = 0.0f;
    mRotateDegree.x = 0.0f;
    mRotateDegree.y = 0.0f;
    mRotateDegree.z = 0.0f;
    mSizeRate.x = 1.0f;
    mSizeRate.y = 1.0f;
    mSizeRate.z = 1.0f;
    mRotateQuat.w = 0.0f;
    mRotateQuat.x = 0.0f;
    mRotateQuat.y = 0.0f;
    mRotateQuat.z = 1.0f;
    mDropLength = 0.0f;
    mIsInvalid = false;
    al::initActorPoseTQSV(this);
}

void al::ShadowMaskBase::calcShadowDirection(sead::Vector3f* direction, const sead::Vector3f& position)
{
    direction->x = 0.0f;
    direction->y = -1.0f;
    direction->z = 0.0f;
}
