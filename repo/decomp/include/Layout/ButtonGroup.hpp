#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class ButtonBase;
class ButtonCursor;
class ButtonGroupEntry;
class ButtonInitInfo;
namespace al { class LayoutActor; }
namespace al { class LayoutInitInfo; }

// 0x40 bytes
class ButtonGroup : public al::NerveExecutor
{
public:
    ButtonGroup(al::LayoutInitInfo* info, bool isUseCursor, bool isCursorTop); // 0015F7EC
    void resume(); // 0015F5D0
    void start(); // 0015F5DC
    void startFromFirst(); // 0027E734
    void reset(); // 0027E904
    void resetButtons(); // 0027E928
    ButtonGroupEntry* findEntry(s32 id); // 0025F17C
    ButtonBase* addHoldButton(al::LayoutActor* layout, const ButtonInitInfo& info); // 0015F6DC
    ButtonBase* addButton(al::LayoutActor* layout, const ButtonInitInfo& info); // 00273340
    void moveCursor(s32 id, s32 isMoved); // 0025F0D4
    void updatePadSelect(); // 0025ED8C
    s32 findNeighborId(s32 id, s32 direction); // 0025EBE8
    s32 findNextEnabledId(s32 id); // 00328AFC
    s32 findPrevEnabledId(s32 id); // 00328B50
    void updateSelect(); // 00189FC8
    void invalidateButtons(); // 0027E8B8
    void kill(); // 0026C0B0
    void select(s32 id); // 002647FC
    void validateButtons(); // 0026C110
    void pause(); // 00217598

    sead::PtrArray<ButtonGroupEntry> mEntries; // 8
    u8 unk14[0x20];
    s32 mSelectedId; // 34
    ButtonCursor* mCursor; // 38
    bool mIsCursorDisabled; // 3C
    bool mIsCursorTop; // 3D
    bool mIsUseCursor; // 3E
    u8 unk3F[0x1];
};
