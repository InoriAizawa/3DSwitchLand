#include "Input/GyroInputReset.hpp"

#include "Area/AudioVolumeSettingAreaHolder.hpp"
#include "Enemy/GhostPlayerRecorder.hpp"
#include "Input/GyroInput.hpp"
#include "Item/CoinRotaterTypes.hpp"
#include "Item/ItemAppearPopUp.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Library/Area/SwitchAreaDirectorTypes.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Nn/Direction.hpp"
#include "Library/Nn/GyroscopeReaderDirection.hpp"
#include "Library/Nn/GyroscopeStatus.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "MapObj/BlockRailHolder.hpp"
#include "MapObj/WaterFlowHolder.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerHolder.hpp"
#include "Raw.hpp"
#include "Scene/PatapataWingWarper.hpp"
#include "Scene/SceneObjId.hpp"
#include "Sound/SoundEmitAreaHolder.hpp"
#include "Sound/TimerSePlayer.hpp"
#include "Stage/StageInfo.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"
#include "Util/PadHoldUtil.hpp"

// Starts the gyro sensor's reader over with the settings that are kept here.
void GyroInput::reset()
{
    mReader->Initialize();
    mReader->DisableAccRevise();
    mReader->EnableZeroPlay();
    mReader->SetZeroPlayParam(0.01f);
    mReader->SetZeroDriftMode(mZeroDriftMode);
    mReader->SetMagnification(mMagnification);
    mReader->EnableAxisRotation();
    mReader->SetAxisRotationMatrix(mBaseMtx);
}

bool GyroInput::update()
{
    s32 gyroscopeStatus[15];
    f32 y;
    s32 isRead = mReader->ReadLatest(((nn::hid::GyroscopeStatus*)gyroscopeStatus));
    if (isRead != 0) {
        f32 x5 = ((nn::hid::GyroscopeStatus*)gyroscopeStatus)->angle.y * 360.0f;
        f32 x6 = ((nn::hid::GyroscopeStatus*)gyroscopeStatus)->angle.z * 360.0f;
        mAngle.x = ((nn::hid::GyroscopeStatus*)gyroscopeStatus)->angle.x * 360.0f;
        mAngle.y = x5;
        mAngle.z = x6;
        f32 x7 = ((nn::hid::GyroscopeStatus*)gyroscopeStatus)->speed.y * 360.0f * 0.033333335f;
        f32 x8 = ((nn::hid::GyroscopeStatus*)gyroscopeStatus)->speed.z * 360.0f * 0.033333335f;
        mAngularVelocity.x = ((nn::hid::GyroscopeStatus*)gyroscopeStatus)->speed.x * 360.0f * 0.033333335f;
        mAngularVelocity.y = x7;
        mAngularVelocity.z = x8;
        mSideDir = ((nn::hid::GyroscopeStatus*)gyroscopeStatus)->direction.x;
        mUpDir = ((nn::hid::GyroscopeStatus*)gyroscopeStatus)->direction.y;
        mFrontDir = ((nn::hid::GyroscopeStatus*)gyroscopeStatus)->direction.z;
    }
    if (mStickSpeed > 0.0f) {
        sead::Vector2f* stick = &al::getPadLeftStick(0);
        f32 x13 = stick->x;
        if (!(x13 > 0.0f)) x13 = -x13;
        if (x13 <= 0.1f) {
            y = stick->y;
            if (!(y > 0.0f)) y = -y;
            if (y <= 0.1f) return isRead;
        }
        f32 stickY = stick->y;
        f32 stickYAbs = stickY;
        if (!(stickY > 0.0f)) stickYAbs = -stickYAbs;
        if (stickYAbs > 0.1f) al::rotateVectorDegree(&mFrontDir, mSideDir, -(mStickSpeed * stickY));
        f32 stickX = stick->x;
        f32 stickXAbs = stickX;
        if (!(stickX > 0.0f)) stickXAbs = -stickXAbs;
        if (stickXAbs > 0.1f) al::rotateVectorDegreeY(&mFrontDir, -(mStickSpeed * stickX));
        setFrontDir(mFrontDir);
    }
    return isRead;
}

void GyroInput::setFrontDir(const sead::Vector3f& dir)
{
    s32 b70[25];
    sead::Vector3f* up;
    sead::Matrix34f* mtx;
    nn::math::MTX34Copy((sead::Matrix34f*)((s32)b70 + 0x28), &sIdentityMatrix34);
    if (!al::isParallelDirection(dir, sead::Vector3f::ey, 0.01f)) {
        up = &sead::Vector3f::ey;
        mtx = (sead::Matrix34f*)((s32)b70 + 0x28);
    } else {
        up = (sead::Vector3f*)((s32)b70 + 0x58);
        mtx = (sead::Matrix34f*)((s32)b70 + 0x28);
        f32 x8 = -sead::Vector3f::ez.y;
        f32 x9 = -sead::Vector3f::ez.z;
        field<f32>(b70, 0x58) = -sead::Vector3f::ez.x;
        field<f32>(b70, 0x5C) = x8;
        field<f32>(b70, 0x60) = x9;
    }
    al::makeMtxFrontUp(mtx, dir, *up);
    f32 x14 = field<f32>(b70, 0x38);
    f32 x15 = field<f32>(b70, 0x48);
    f32 x16 = field<f32>(b70, 0x2C);
    f32 x17 = field<f32>(b70, 0x3C);
    f32 x18 = field<f32>(b70, 0x4C);
    f32 x19 = field<f32>(b70, 0x30);
    f32 x20 = field<f32>(b70, 0x40);
    f32 x21 = field<f32>(b70, 0x50);
    field<f32>(b70, 0x0) = field<f32>(b70, 0x28);
    field<f32>(b70, 0x4) = x14;
    field<f32>(b70, 0x8) = x15;
    field<f32>(b70, 0xC) = x16;
    field<f32>(b70, 0x10) = x17;
    field<f32>(b70, 0x14) = x18;
    field<f32>(b70, 0x18) = x19;
    field<f32>(b70, 0x1C) = x20;
    field<f32>(b70, 0x20) = x21;
    mReader->SetDirection(*(nn::hid::Direction*)b70);
}

al::ISceneObj* createSceneObjByIndex(SceneObjId index)
{
    void* p;
    void* p10;
    void* p11;
    void* p12;
    void* p2;
    void* p4;
    void* p6;
    void* p7;
    void* p8;
    void* p9;
    switch (index) {
    case cSceneObjId_CameraDirector:
        p = operator new(0x44);
        if (!p) return (al::ISceneObj*)p;
        new (p) al::CameraDirector();
        return (al::ISceneObj*)p;
    case cSceneObjId_PlayerHolder:
        p = operator new(0xC);
        if (!p) return (al::ISceneObj*)p;
        new (p) PlayerHolder();
        return (al::ISceneObj*)p;
    case cSceneObjId_SwitchAreaDirector:
        p2 = operator new(0x6C);
        if (!p2) return NULL;
        new (p2) al::SwitchAreaDirector();
        p4 = p2;
        if (!p4) return NULL;
        break;
    case cSceneObjId_SceneAudio:
        p = operator new(0x24);
        if (!p) return (al::ISceneObj*)p;
        new (p) al::SceneAudio();
        return (al::ISceneObj*)p;
    case cSceneObjId_SoundEmitAreaHolder:
        p6 = operator new(0x68);
        if (!p6) return NULL;
        new (p6) SoundEmitAreaHolder();
        p4 = p6;
        if (!p4) return NULL;
        break;
    case cSceneObjId_AudioVolumeSettingAreaHolder:
        p7 = operator new(0x68);
        if (!p7) return NULL;
        new (p7) AudioVolumeSettingAreaHolder();
        p4 = p7;
        if (!p4) return NULL;
        break;
    case cSceneObjId_CoinRotater:
        p8 = operator new(0xCC);
        if (!p8) return NULL;
        new (p8) CoinRotater();
        p4 = p8;
        if (!p4) return NULL;
        break;
    case cSceneObjId_TimerSePlayer:
        p9 = operator new(0x14);
        if (!p9) return NULL;
        new (p9) TimerSePlayer();
        if (!p9) return NULL;
        p = (u8*)p9 + 0x4;
        return (al::ISceneObj*)p;
    case cSceneObjId_StageInfo:
        p = operator new(0xC);
        if (!p) return (al::ISceneObj*)p;
        new (p) StageInfo();
        return (al::ISceneObj*)p;
    case cSceneObjId_BlockRailHolder:
        p = operator new(16);
        if (!p) return (al::ISceneObj*)p;
        new (p) BlockRailHolder();
        return (al::ISceneObj*)p;
    case cSceneObjId_PatapataWingWarper:
        p10 = operator new(0x30);
        if (!p10) return NULL;
        new (p10) PatapataWingWarper();
        p11 = p10;
        if (p11) return (al::ISceneObj*)((u8*)p11 + 0x8);
        return NULL;
    case cSceneObjId_ItemStockDirector:
        p12 = operator new(0x30);
        if (!p12) return NULL;
        new (p12) ItemStockDirector();
        p11 = p12;
        if (!p11) return NULL;
        return (al::ISceneObj*)((u8*)p11 + 0x8);
    case cSceneObjId_WaterFlowHolder:
        p = operator new(8);
        if (!p) return (al::ISceneObj*)p;
        new (p) WaterFlowHolder();
        return (al::ISceneObj*)p;
    case cSceneObjId_GhostPlayerRecorder:
        p = operator new(32);
        if (!p) return (al::ISceneObj*)p;
        new (p) GhostPlayerRecorder();
        return (al::ISceneObj*)p;
    case cSceneObjId_GyroInput:
        p = operator new(128);
        if (!p) return (al::ISceneObj*)p;
        new (p) GyroInput();
        return (al::ISceneObj*)p;
    case cSceneObjId_CameraShaker: case cSceneObjId_CommonLayoutHolder: case cSceneObjId_CounterHolder: case cSceneObjId_ItemDirector: case cSceneObjId_GororiHolder: case cSceneObjId_GororiBigHolder: case cSceneObjId_CounterTimeLimit: case cSceneObjId_CourseSelectWorldIndex: default:
        return NULL;
    }
    p = (u8*)p4 + 0x60;
    return (al::ISceneObj*)p;
}
