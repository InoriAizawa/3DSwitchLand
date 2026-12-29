#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class ButtonBase;
class ButtonGroup;
class ButtonGroupEntry;
class ButtonGroupNrvActive;
class ButtonIdSet;
class ButtonInitInfo;
class CameraMenu;
struct S_0015F6DC_10;
struct S_0015F6DC_8;
namespace al { class LayoutInitInfo; }

// 0x1c bytes, as far as is known
class ButtonInitInfo
{
public:
    void set(const char* paneName, const char* name, s32 id, const char* seName); // 00273320
    void set(const char* paneName, const char* name, ButtonIdSet* idSet, const char* seName); // 00196068

    const char* mPaneName; // 0
    const char* mName; // 4
    s32 mId; // 8
    ButtonIdSet* mIdSet; // C
    bool mIsNoTouch; // 10
    bool mIsStartAppear; // 11
    u8 unk12[0x2];
    const char* mSeName; // 14
    s32 mSeMax; // 18
};

// 0x4 bytes, as far as is known
struct S_0015F6DC_10
{
    ButtonGroupEntry* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0015F6DC_8
{
    u8 unk0[0x4];
};

// The touch screen's two buttons that turn the camera; left and right on the +Control Pad push them as well.
// 0x38 bytes
class CameraMenu : public al::LayoutActor
{
public:
    CameraMenu(al::LayoutInitInfo* a1); // 00118B30
    void exeRotate(); // 001187F4

    ButtonGroup* mButtons; // 30
    bool mIsEnabled; // 34
    bool mIsPadUsed; // 35
    u8 unk36[0x2];
};

namespace rp { void addHoldButton(ButtonGroup* group, al::LayoutActor* layout, const char* paneName, const char* name, s32 id, const char* seName); } // 00195EBC
namespace rp { ButtonBase* createHoldButton(al::LayoutActor* layout, const char* paneName, const char* name, bool isNoTouch); } // 00195F58

extern ButtonGroupNrvActive sButtonGroupNrvActive;
