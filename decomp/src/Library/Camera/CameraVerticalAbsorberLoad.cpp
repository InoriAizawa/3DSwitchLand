#include "Library/Camera/CameraVerticalAbsorberLoad.hpp"

#include "Item/ItemAppear.hpp"
#include "Item/ItemStateScale.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Camera/CameraVerticalAbsorber.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__CameraVerticalAbsorberNrvAbsorb.hpp"
#include "Library/Nerve/al__CameraVerticalAbsorberNrvFollow.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

void al::CameraVerticalAbsorber::load(const al::ByamlIter& iter)
{
    al::ByamlIter byamlIter;
    ((al::ByamlIter&)iter).tryGetIterByKey(&byamlIter, "VerticalAbsorber");
    byamlIter.tryGetBoolByKey(&mIsInvalid, "IsInvalidate");
}

bool al::tryGetByamlV3f(sead::Vector3f* out, const al::ByamlIter& iter, const char* key)
{
    f32 readX;
    f32 readY;
    s32 readZ[2];
    al::ByamlIter vecIter;
    s32 isFound = ((al::ByamlIter&)iter).tryGetIterByKey(&vecIter, key);
    if (isFound != 0) {
        readX = 0.0f;
        s32 isRead = 0;
        if (vecIter.tryGetFloatByKey(&readX, (const char*)data_003A274C)) isRead = 1;
        readY = 0.0f;
        if (vecIter.tryGetFloatByKey(&readY, (const char*)data_003A2750)) isRead = 1;
        field<f32>(readZ, 0x0) = 0.0f;
        bool isReadZ = vecIter.tryGetFloatByKey((f32*)readZ, (const char*)data_003A2754);
        f32 readX2 = readX;
        f32 readY2 = readY;
        f32 x = field<f32>(readZ, 0x0);
        if (isReadZ) isRead = 1;
        out->x = readX2;
        out->y = readY2;
        out->z = x;
        isFound = isRead;
    }
    return isFound;
}

void al::CameraVerticalAbsorber::update(sead::Vector3f* lookAt, sead::Vector3f* position)
{
    sead::Vector3f lookAtMove2;
    sead::Vector3f verticalDir;
    sead::Vector3f absorbOffset;
    sead::Vector3f lookAtMove;
    s32 airFrame;
    if (!mIsInvalid) {
        if (al::isCameraStarted()) {
            mPrevLookAt = *lookAt;
            sead::Vector3f* playerTrans = &rp::getPlayerPos();
            mPlayerHeight = playerTrans->y;
            if (!isNeedFollow()) {
                al::setNerve((al::LiveActor*)this, &sCameraVerticalAbsorberNrvAbsorb);
                return;
            }
            al::setNerve((al::LiveActor*)this, &sCameraVerticalAbsorberNrvFollow);
            return;
        }
        updateNerve();
        if (!rp::isPlayerOnGround()) {
            airFrame = mPlayerAirFrame + 1;
        } else {
            sead::Vector3f* groundTrans = &rp::getPlayerPos();
            airFrame = 0;
            mPlayerHeight = groundTrans->y;
        }
        mPlayerAirFrame = airFrame;
        updateAbsorbHeight(*lookAt);
        lookAtMove.setSub(*lookAt, mPrevLookAt);
        verticalDir = lookAtMove;
        al::parallelizeVec(&verticalDir, sead::Vector3f::ey, verticalDir);
        if (!al::normalizeOrZero(&verticalDir)) {
            lookAtMove2.setMul(verticalDir, mAbsorbHeight);
            absorbOffset = lookAtMove2;
            al::parallelizeVec(&absorbOffset, sead::Vector3f::ey, absorbOffset);
            lookAt->setSub(*lookAt, absorbOffset);
            position->setSub(*position, absorbOffset);
        }
        mPrevLookAt = *lookAt;
    }
}

void ItemStateScale::update()
{
    updateNerve();
}
