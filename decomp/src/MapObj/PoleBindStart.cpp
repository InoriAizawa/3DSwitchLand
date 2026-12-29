#include "Item/ItemAppear.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/PoleNrvBindWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "MapObj/Pole.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void Pole::exeBindStart()
{
    sead::Vector3f zeroVelocity;
    if (al::isFirstStep(this)) {
        rp::startPuppetSe(mPuppet, "SePvCatchPole");
        rp::enablePuppetWearBox(mPuppet);
        rp::startPuppetAction(mPuppet, sead::SafeString("SquarePoleWait"));
        zeroVelocity.x = 0.0f;
        zeroVelocity.y = 0.0f;
        zeroVelocity.z = 0.0f;
        rp::setPuppetVelocity(mPuppet, zeroVelocity);
        catchNearestFace();
        al::CameraTicket* camera = mCamera;
        if (camera) al::startCamera(camera);
        if (al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this))) al::onStageSwitchA(&((al::IUseStageSwitch&)*this));
        if (al::isValidStageSwitchB(&((al::IUseStageSwitch&)*this))) al::onStageSwitchB(&((al::IUseStageSwitch&)*this));
    }
    if (!al::isStep(this, 3)) return;
    al::setNerve(this, &sPoleNrvBindWait);
}

// Moves the player onto the pole at the height of the catch and turns the player to the face that is nearest.
void Pole::catchNearestFace()
{
    s32 b88[25];
    sead::Vector3f* puppetTrans = &rp::getPuppetTrans(mPuppet);
    ((sead::Vector3f*)((s32)b88 + 0x58))->setSub(*puppetTrans, al::getTrans(this));
    f32 offsetX = field<f32>(b88, 0x58);
    f32 offsetY = field<f32>(b88, 0x5C);
    f32 offsetZ = field<f32>(b88, 0x60);
    sead::Matrix34f* baseMtx = getBaseMtx();
    f32 m = baseMtx->m[2][0];
    f32 m2 = baseMtx->m[2][1];
    f32 m3 = baseMtx->m[2][2];
    f32 localXPart = baseMtx->m[0][0] * offsetX + baseMtx->m[1][0] * offsetY;
    f32 localYPart = baseMtx->m[0][1] * offsetX + baseMtx->m[1][1] * offsetY;
    f32 localZPart = baseMtx->m[0][2] * offsetX + baseMtx->m[1][2] * offsetY;
    copy<3>((void*)((s32)b88 + 64), (void*)&sead::Vector3f::ey);
    f32 localY = localYPart + m2 * offsetZ;
    al::calcUpDirByQuat((sead::Vector3f*)((s32)b88 + 64), this);
    mPuppetHeight = localY;
    sead::Vector3f* trans = &al::getTrans(this);
    ((sead::Vector3f*)((s32)b88 + 0x58))->setMul(*(sead::Vector3f*)((s32)b88 + 64), mPuppetHeight);
    copy<3>((void*)((s32)b88 + 0x30), (void*)((s32)b88 + 0x58));
    ((sead::Vector3f*)((s32)b88 + 0x58))->setAdd(*trans, *(sead::Vector3f*)((s32)b88 + 0x30));
    copy<3>((void*)((s32)b88 + 0x4C), (void*)((s32)b88 + 0x58));
    rp::setPuppetTrans(mPuppet, *(sead::Vector3f*)((s32)b88 + 0x4C));
    field<f32>(b88, 0x24) = localXPart + m * offsetZ;
    field<f32>(b88, 0x28) = localY;
    field<f32>(b88, 0x2C) = localZPart + m3 * offsetZ;
    field<f32>(b88, 0x28) = 0.0f;
    al::normalizeOrDirZ((sead::Vector3f*)((s32)b88 + 0x24));
    f32 faceNum = (f32)mFaceNum;
    f32 maxDot = -1.0f;
    s32 frontX = bits(sead::Vector3f::ez.x);
    s32 y = bits(sead::Vector3f::ez.y);
    s32 frontZ = bits(sead::Vector3f::ez.z);
    s32 i = 0;
    field<s32>(b88, 0x0) = frontX;
    field<s32>(b88, 0x4) = y;
    field<s32>(b88, 0x8) = frontZ;
    field<f32>(b88, 0x18) = -flt(frontX);
    field<f32>(b88, 0x1C) = -flt(y);
    field<f32>(b88, 0x20) = -flt(frontZ);
    mFaceIndex = 0;
    if (mFaceNum > 0) {
        for (;;) {
            f32 dirX = field<f32>(b88, 0x0);
            f32 dot = field<f32>(b88, 0x24) * dirX + field<f32>(b88, 0x28) * field<f32>(b88, 0x4) + field<f32>(b88, 0x2C) * field<f32>(b88, 0x8);
            if (maxDot < dot) {
                mFaceIndex = i;
                f32 oppositeY = -field<f32>(b88, 0x4);
                f32 oppositeZ = -field<f32>(b88, 0x8);
                maxDot = dot;
                field<f32>(b88, 0x18) = -dirX;
                field<f32>(b88, 0x1C) = oppositeY;
                field<f32>(b88, 0x20) = oppositeZ;
            }
            i++;
            if (mFaceNum <= i) break;
            if (i != 0) al::rotateVectorDegree((sead::Vector3f*)b88, sead::Vector3f::ey, 360.0f / faceNum);
        }
    }
    rotateVector((sead::Vector3f*)((s32)b88 + 0x18), getBaseMtx(), (sead::Vector3f*)((s32)b88 + 0x18));
    rp::setPuppetFront(mPuppet, *(sead::Vector3f*)((s32)b88 + 0x18));
}
