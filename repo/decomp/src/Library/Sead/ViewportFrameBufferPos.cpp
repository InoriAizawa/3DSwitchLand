#include "Library/Sead/ViewportFrameBufferPos.hpp"

#include "Library/Cfl/MiiTexture.hpp"
#include "Library/LiveActor/ActorMclAnimIfNotPlaying.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Sead/FrameBufferCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/Viewport.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/GroundRiserAttachment.hpp"
#include "MapObj/Plant.hpp"
#include "Math/Vector.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Types.hpp"

// The arguments are only passed on; nothing seems to need them.
void rp::drawMiiTextures(al::Nerve* nerve, al::NerveKeeper* nerveKeeper, s32 a2, s32 a3)
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    if (!systemKit->mMiiSystem) return;
    al::SystemKit* systemKit2 = alProjectInterface::getSystemKit();
    systemKit2->mMiiSystem->mTextureHolder->drawAll((s32)nerveKeeper, a2, a3);
}

void sead::Viewport::getOnFrameBufferPos(sead::Vector2f* position, const sead::FrameBufferCtr& frameBuffer)
{
    f32 x;
    f32 y;
    f32 x2;
    f32 y2;
    f32 x3;
    f32 minX = mMinX;
    position->x = minX;
    f32 minY = mMinY;
    position->y = minY;
    switch (mDevicePosture) {
    case 1:
        x = mMaxX - mMinX;
        y = frameBuffer.mVirtualSize.y;
        position->x = minY;
        x2 = y - x - minX;
        break;
    case 2:
        position->x = frameBuffer.mVirtualSize.x - (mMaxY - mMinY) - minY;
        position->y = minX;
        goto L40;
    case 3:
        x3 = mMaxY - mMinY;
        y2 = frameBuffer.mVirtualSize.y;
        position->x = frameBuffer.mVirtualSize.x - (mMaxX - mMinX) - minX;
        x2 = y2 - x3 - minY;
        break;
    case 4:
        position->x = frameBuffer.mVirtualSize.x - (mMaxX - mMinX) - minX;
        goto L40;
    case 5:
        position->y = frameBuffer.mVirtualSize.y - (mMaxY - mMinY) - minY;
        goto L40;
    case 0: default:
        goto L40;
    }
    position->y = x2;
L40:;
    f32 x4 = position->x / frameBuffer.mVirtualSize.x;
    position->x = x4;
    f32 x5 = position->y / frameBuffer.mVirtualSize.y;
    position->y = x5;
    f32 x6 = (frameBuffer.mMaxX - frameBuffer.mMinX) * x4;
    position->x = x6;
    f32 x7 = (frameBuffer.mMaxY - frameBuffer.mMinY) * x5;
    position->y = x7;
    position->x = x6 + frameBuffer.mMinX;
    position->y = x7 + frameBuffer.mMinY;
}

// Moves the ground and keeps it between its two heights; false when it has come down.
bool GroundRiserAttachment::updateGround()
{
    s32 isMoving;
    f32* p = &al::getTransPtr(mGround)->y;
    *p += mRiseSpeed;
    sead::Vector3f* groundTrans = &al::getTrans(mGround);
    f32 nextPosY = groundTrans->y + mRiseSpeed;
    f32 initPosY = mInitPosY;
    f32 maxPosY = initPosY + mRiseHeight;
    if (nextPosY < initPosY) {
        nextPosY = initPosY;
    } else if (nextPosY > maxPosY) {
        nextPosY = maxPosY;
    }
    al::getTransPtr(mGround)->y = nextPosY;
    if (mIsFirstLift) {
        al::tryStartMclAnimIfNotPlaying(mGround, "UpDown");
        sead::Vector3f* vector3f2 = &al::getTrans(mGround);
        f32 riseRate = (vector3f2->y - mInitPosY) / mRiseHeight;
        if (riseRate < 0.0f) {
            riseRate = 0.0f;
        } else if (riseRate > 1.0f) {
            riseRate = 1.0f;
        }
        f32 frameMax = al::getMclAnimFrameMax(mGround);
        al::startMclAnimAndSetFrameAndStop(mGround, "UpDown", frameMax * riseRate);
    }
    if (!(mRiseSpeed >= 0.0f)) {
        sead::Vector3f* vector3f3 = &al::getTrans(mGround);
        if (!(mInitPosY < vector3f3->y)) {
            isMoving = 0;
            return isMoving;
        }
    }
    isMoving = 1;
    return isMoving;
}
