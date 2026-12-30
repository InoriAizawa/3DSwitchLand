#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class ResSceneEnvironmentSetting; } }

// 0x30 bytes, as far as is known
class nw::gfx::ResSceneEnvironmentSetting
{
public:
    u32 mTypeInfo; // 0
    u8 unk4[0x14];
    s32 mCameraNum; // 18
    s32 mCamerasOffset; // 1C
    s32 mLightSetNum; // 20
    s32 mLightSetsOffset; // 24
    s32 mFogNum; // 28
    s32 mFogsOffset; // 2C
};
