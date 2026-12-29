#pragma once

#include "Types.hpp"

// 0x24 bytes, as far as is known
class StartEventBattleShipInfo
{
public:
    const char* mObjectName; // 0
    const char* mDemoStageName; // 4
    const char* mActorName; // 8
    s32 mIsUseWipeUpper; // C
    s32 mBgmType; // 10
    s32 mStageSeType; // 14
    const char* mSoundListenerName; // 18
    s32 mIsDrawPlayerShadowFirst; // 1C
    s32 mIsUseFog; // 20
};
