#include "Library/Rail/BezierRailPartLength.hpp"

#include "Layout/ButtonTouchParts.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Controller/PadReplayInput.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Nw/SoundUtil.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Rail/BezierRailPartCalc.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/Controller.hpp"
#include "Library/Sead/ControllerBase.hpp"
#include "Library/Sead/ControllerMgr.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchDirector.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void al::BgmLinePlayer::stop(s32 fadeFrames)
{
    mSoundHandle->stop(fadeFrames);
    mIsStopped = true;
}

f32 al::BezierRailPart::calcLength(s32 divideNum, f32 startRate, f32 endRate)
{
    sead::Vector3f speed;
    f32 startSpeed = calcSpeed(startRate);
    f32 oddSum = 0.0f;
    f32 evenSum = oddSum;
    f32 endAverage = (startSpeed + calcSpeed(endRate)) * 0.5f;
    f32 step = (endRate - startRate) * (1.0f / ((f32)divideNum * 2.0f));
    for (s32 i = 1; i <= divideNum; i++) {
        f32 oddRate = startRate + step * ((f32)i * 2.0f - 1.0f);
        f32 evenRate = startRate + step * ((f32)i * 2.0f);
        speed.setMulAdd(oddRate * 2.0f, mCoefficient2, mCoefficient1);
        speed.setMulAdd(oddRate * 3.0f * oddRate, mCoefficient3, speed);
        f32 oddX = speed.x;
        f32 oddY = speed.y;
        f32 oddZ = speed.z;
        oddSum = __builtin_sqrtf(oddX * oddX + oddY * oddY + oddZ * oddZ) + oddSum;
        if (i != divideNum) {
            speed.setMulAdd(evenRate * 2.0f, mCoefficient2, mCoefficient1);
            speed.setMulAdd(evenRate * 3.0f * evenRate, mCoefficient3, speed);
            f32 evenX = speed.x;
            f32 evenY = speed.y;
            f32 evenZ = speed.z;
            evenSum = __builtin_sqrtf(evenX * evenX + evenY * evenY + evenZ * evenZ) + evenSum;
        }
    }
    return floorF((endAverage + evenSum * 2.0f + oddSum * 4.0f) * (step * 0.33333334f) * 1024.0f) * 0.0009765625f;
}

bool al::tryGetQuat(sead::Quatf* out, const al::ActorInitInfo& info)
{
    return al::tryGetQuat(out, *info.mPlacementInfo);
}

bool al::tryGetQuat(sead::Quatf* quat, const al::ByamlIter& iter)
{
    sead::Vector3f rotate;
    rotate = *&sead::Vector3f::zero;
    if (al::tryGetRotate(&rotate, iter)) {
        makeQuat(quat, rotate.x * 0.017453292f, rotate.y * 0.017453292f, rotate.z * 0.017453292f);
        return true;
    }
    quat->x = sead::Quatf::unit.x;
    quat->y = flt((s32)data_00430504);
    quat->z = data_00430508;
    quat->w = flt((s32)data_0043050C);
    return false;
}

bool al::tryGetArgF32(f32* arg, const al::ByamlIter& iter, const char* key)
{
    s32 argInt;
    if (((al::ByamlIter&)iter).isValid() && ((al::ByamlIter&)iter).tryGetIntByKey(&argInt, key)) {
        s32 value = argInt;
        if (value != -1) {
            *arg = (f32)value;
            return true;
        }
    }
    return false;
}

bool al::tryGetArgBool(bool* out, const al::ByamlIter& iter, const char* key)
{
    s32 argInt;
    if (((al::ByamlIter&)iter).isValid() && ((al::ByamlIter&)iter).tryGetIntByKey(&argInt, key)) {
        s32 value = argInt;
        if (value != -1) {
            if (value == 0) {
                *out = false;
            } else {
                *out = true;
            }
            return true;
        }
    }
    return false;
}

void al::StageSwitchAccesser::offSwitch()
{
    if (-1 == mSwitchId >> 0x1F) return;
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mStageSwitchDirector->offSwitch(this);
}

s32 al::StageSwitchAccesser::isTypeKillDeadOn()
{
    s32 mode = mMode;
    return mode == 1 || mode == 2 ? 1 : 0;
}

al::StageSwitchAccesser* al::StageSwitchKeeper::getStageSwitchAccesser(StageSwitchKind kind)
{
    return &mAccessers[kind];
}

bool al::isPadHoldUp(s32 port)
{
    return al::isPadHold(port, 0x10000);
}

bool al::isPadHold(s32 port, u32 mask)
{
    sead::ControllerBase* controllerBase = al::getPadReplayInput(port);
    sead::ControllerBase* controllerBase2 = controllerBase;
    s32 v2 = 0;
    if ((u32)(s32)controllerBase2 == (u32)v2) {
        sead::ControllerMgr* controllerMgr = sControllerMgr;
        controllerBase2 = (sead::ControllerBase*)controllerMgr->mControllers.mPtrNum;
        v2 = port;
        if ((u32)(s32)controllerBase2 > (u32)v2) {
            sead::Controller* controller = controllerMgr->mControllers.unsafeAt(port);
            controllerBase2 = (sead::ControllerBase*)controller;
            v2 = 0;
            if ((u32)(s32)controllerBase2 != (u32)v2) {
                controllerBase = &controller->mBase;
                goto L11;
            }
        }
        controllerBase = NULL;
    }
L11:;
    s32 isHold = controllerBase->mPadHold & mask;
    if (isHold != 0) isHold = 1;
    return isHold;
}
