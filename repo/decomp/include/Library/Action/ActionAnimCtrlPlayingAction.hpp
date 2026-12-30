#pragma once

#include "Types.hpp"

struct S_00331A6C_;
namespace al { class ActionAnimCtrl; }
namespace al { class ActionAnimInfo; }
namespace al { class LiveActor; }

// 0x18 bytes, as far as is known
class al::ActionAnimCtrl
{
public:
    ActionAnimCtrl(al::LiveActor* actor, const char* modelName, const char* suffix); // 001C86FC
    static al::ActionAnimCtrl* tryCreate(al::LiveActor* actor, const char* modelName, const char* suffix); // 001C85EC
    bool start(const char* actionName); // 001C8314
    f32 getActionFrameMax(const char* actionName); // 00331788
    bool isExistAction(const char* actionName); // 00331724
    const char* getPlayingActionName(); // 00331A6C
    f32 getActionFrame(); // 00331A7C
    f32 getActionFrameRate(); // 00331704

    al::LiveActor* mActor; // 0
    const char* mModelName; // 4
    const char* mSuffix; // 8
    s32 mInfoNum; // C
    al::ActionAnimInfo** mInfos; // 10
    al::ActionAnimInfo* mCurrentInfo; // 14
};

// 0x4 bytes, as far as is known
struct S_00331A6C_
{
    S_00331A6C_* unk0; // 0
};
