#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class ButtonGroup;
struct S_00146420_0;
struct S_00146420_4C;
class WindowConfirm;
class WindowConfirmNrvAppear;
class WindowConfirmNrvDecide;
namespace al { class LayoutInitInfo; }

// 0xc bytes, as far as is known
struct S_00146420_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x3c bytes, as far as is known
struct S_00146420_4C
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

// A window with a question and two buttons, yes (0) and no (1).
// 0x34 bytes
class WindowConfirm : public al::LayoutActor
{
public:
    WindowConfirm(const char* name, al::LayoutInitInfo* info); // 00266DFC
    virtual void appear(); // 001463D4 v04
    void exeEnd(); // 00146420
    bool isCanceled(); // 00264928
    bool isDecided(); // 00264948

    ButtonGroup* mButtonGroup; // 30
};

extern WindowConfirmNrvAppear sWindowConfirmNrvAppear;
extern WindowConfirmNrvDecide sWindowConfirmNrvDecide;
