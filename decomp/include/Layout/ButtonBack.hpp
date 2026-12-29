#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

class ButtonBack;
class ButtonBackNrvAppear;
class ButtonGroup;
namespace al { class EffectSystem; }
namespace al { class ExecuteDirector; }
namespace al { class LayoutInitInfo; }

// 0x10 bytes, as far as is known
class al::LayoutInitInfo
{
public:
    LayoutInitInfo(); // 0027B314
    void init(al::ExecuteDirector* executeDirector, al::EffectSystem* effectSystem); // 00243FFC

    al::ExecuteDirector* mExecuteDirector; // 0
    s32 unk4; // 4
    al::EffectSystem* mEffectSystem; // 8
    s32 unkC; // C
};

// 0x38 bytes
class ButtonBack : public al::LayoutActor
{
public:
    ButtonBack(al::LayoutInitInfo* a1); // 00118674
    virtual void appear(); // 00118624 v04
    virtual void kill(); // 0027E838 v08
    void end(); // 00213644
    void setActive(bool isActive); // 0027E894

    ButtonGroup* mButton; // 30
    bool mIsEnableB; // 34
    bool mIsDecided; // 35
    bool mIsTouched; // 36
    u8 unk37[0x1];
};

extern ButtonBackNrvAppear sButtonBackNrvAppear;
