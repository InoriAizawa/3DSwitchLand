#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class ButtonGroup;
class WindowConfirm;
namespace al { class LayoutAppearWait; }
namespace al { class LayoutInitInfo; }
namespace al { class Nerve; }

// 0x40 bytes
class PauseMenu : public al::LayoutActor
{
public:
    PauseMenu(const char* name, const al::LayoutInitInfo& info); // 003218AC
    virtual void appear(); // 003214BC v04
    virtual void kill(); // 00321490 v08
    void setKinopioHouse(); // 002CD3FC
    bool updateConfirm(al::Nerve* nextNerve); // 00321310
    bool isEndTitle(); // 00375B6C
    bool isEnd(); // 00375BA8
    bool isEndCourseSelect(); // 00375BD8

    ButtonGroup* mButtonGroup; // 30
    al::LayoutAppearWait* mUpperLayout; // 34
    WindowConfirm* mConfirmWindow; // 38
    bool mIsDisableCourseSelect; // 3C
    bool mIsDisableTitle; // 3D
    u8 unk3E[0x2];
};
