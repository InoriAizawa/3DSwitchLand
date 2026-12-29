#include "Library/Switch/StageSwitchIsOn.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Crt/WideString.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nn/SndOutputMode.hpp"
#include "Library/Nw/HardwareManager.hpp"
#include "Library/Nw/LinkListConstruct.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sound/SeParts.hpp"
#include "Library/Sound/SoundPlayerHandle.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/GetPlayerActor.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);

bool rp::isPlayerFlyPropeller()
{
    al::LiveActor* playerActor = getPlayerActor();
    s32 v = field<s32>(field<s32>(playerActor, 0x74), 0xD8);
    return vcall<bool>(v, 0x0);
}

void al::clampVec3f(sead::Vector3f* vec, const sead::Vector3f& min, const sead::Vector3f& max)
{
    f32 x = vec->x;
    f32 minX = min.x;
    f32 maxX = max.x;
    if (x < minX) {
        x = minX;
    } else if (x > maxX) {
        x = maxX;
    }
    vec->x = x;
    f32 y = vec->y;
    f32 minY = min.y;
    f32 maxY = max.y;
    if (y < minY) {
        y = minY;
    } else if (y > maxY) {
        y = maxY;
    }
    vec->y = y;
    f32 z = vec->z;
    f32 minZ = min.z;
    f32 maxZ = max.z;
    if (z < minZ) {
        z = minZ;
    } else if (z > maxZ) {
        z = maxZ;
    }
    vec->z = z;
}

bool al::isOnStageSwitchB(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_B);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return false;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    al::StageSwitchAccesser* stageSwitchAccesser3 = stageSwitchAccesser;
    if (stageSwitchAccesser3) return stageSwitchAccesser3->isOnSwitch();
    return false;
}

bool al::isOnStageSwitchA(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_A);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return false;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    al::StageSwitchAccesser* stageSwitchAccesser3 = stageSwitchAccesser;
    if (stageSwitchAccesser3) return stageSwitchAccesser3->isOnSwitch();
    return false;
}

nw::snd::internal::driver::HardwareManager::HardwareManager()
{
    mIsInitialized = false;
    mOutputMode = cSndOutputMode_Stereo;
    mInterpolationType = 2;
    mMasterVolume.mOrigin = 0.0f;
    mMasterVolume.mTarget = 0.0f;
    mMasterVolume.mFrame = 0;
    mMasterVolume.mCounter = 0;
    mResetVolume.mOrigin = 0.0f;
    mResetVolume.mTarget = 0.0f;
    mResetVolume.mFrame = 0;
    mResetVolume.mCounter = 0;
    constructArray((void*)mEffects, (void*)&nw::snd::internal::driver::constructEffectList, 0xC, 2);
    constructArray((void*)mEffectTicks, (void*)&construct<S_0010CAB0>, 8, 2);
    s32 i = 0;
    mMasterVolume.mOrigin = 1.0f;
    mMasterVolume.mTarget = 1.0f;
    mMasterVolume.mFrame = 0;
    mMasterVolume.mCounter = 0;
    mResetVolume.mOrigin = 1.0f;
    mResetVolume.mTarget = 1.0f;
    mResetVolume.mFrame = 0;
    mResetVolume.mCounter = 0;
    do {
        s32 v5 = (s32)((u8*)this + i * 16);
        s32 v6 = (s32)((u8*)this + i * 4);
        field<f32>(v5, 0x24) = 1.0f;
        field<f32>(v5, 0x28) = 1.0f;
        field<s32>(v5, 0x2C) = 0;
        field<s32>(v5, 0x30) = 0;
        field<f32>(v5, 0x44) = 1.0f;
        field<f32>(v5, 0x48) = 1.0f;
        field<s32>(v5, 0x4C) = 0;
        field<s32>(v5, 0x50) = 0;
        field<s32>(v6, 0x7C) = 0;
        field<s32>(v6, 0x284) = 0;
        s32 v7 = (s32)((u8*)this + i * 8);
        i++;
        field<s32>(v7, 0x290) = 0;
        field<s32>(v7, 0x294) = 0;
    } while (i < 2);
}

sead::SoundPlayerHandle* sead::AudioPlayer::getPlayerHandle(sead::SoundPlayerHandle* handle, s32 index)
{
    new (handle) sead::SoundPlayerHandle(((nw::snd::SoundArchivePlayer&)*this).getSoundPlayer(index | 0x4000000), index | 0x4000000);
    return handle;
}

sead::SoundPlayerHandle::SoundPlayerHandle()
{
    mSoundPlayer = NULL;
    mPlayerId = cInvalidSoundPlayerId;
}
