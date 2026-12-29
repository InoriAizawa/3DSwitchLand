#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneEnvironmentSetting.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

nw::gfx::SceneEnvironmentSetting::~SceneEnvironmentSetting()
{
    void* fogsBegin = mFogsBegin;
    void* fogsEnd = mFogsEnd;
    s32 i = 1;
    s32 v = i;
    if (i + ((s32)((u8*)fogsEnd + -(s32)fogsBegin) >> 3) > 1) {
        do {
            i++;
        } while (v + ((s32)((u8*)fogsEnd + -(s32)fogsBegin) >> 3) > i);
    }
    mFogsEnd = fogsBegin;
    nw::os::IAllocator* fogAllocator = mFogAllocator;
    if (fogAllocator && fogsBegin) vcall<void>(fogAllocator, 0xC, (s32)fogsBegin);
    void* camerasBegin = mCamerasBegin;
    void* camerasEnd = mCamerasEnd;
    for (s32 j = 1; v + ((s32)((u8*)camerasEnd + -(s32)camerasBegin) >> 3) > j; j++) {
    }
    mCamerasEnd = camerasBegin;
    nw::os::IAllocator* cameraAllocator = mCameraAllocator;
    if (cameraAllocator && camerasBegin) vcall<void>(cameraAllocator, 0xC, (s32)camerasBegin);
    void* lightSetsBegin = mLightSetsBegin;
    void* lightSetsEnd = mLightSetsEnd;
    void* entry = lightSetsBegin;
    if (lightSetsBegin != lightSetsEnd) {
        do {
            s32 lightSet = field<s32>(entry, 0x4);
            s32 lightSetHolder = (s32)((u8*)entry + 0x4);
            if (lightSet != 0 && field<u8>(lightSetHolder, 0x4) != 0) {
                vcall<void>(lightSet, 0x0);
                s32 entryAllocator = field<s32>(lightSet, 0x4);
                vcall<void>(entryAllocator, 0xC, lightSet);
            }
            entry = (u8*)entry + 0xC;
        } while (entry != lightSetsEnd);
    }
    mLightSetsEnd = lightSetsBegin;
    nw::os::IAllocator* lightSetAllocator = mLightSetAllocator;
    if (lightSetAllocator) {
        void* lightSetsBegin2 = mLightSetsBegin;
        if (lightSetsBegin2) vcall<void>(lightSetAllocator, 0xC, (s32)lightSetsBegin2);
    }
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::SceneEnvironmentSetting::getRuntimeTypeInfo()
{
    return &sSceneEnvironmentSettingTypeInfo;
}
