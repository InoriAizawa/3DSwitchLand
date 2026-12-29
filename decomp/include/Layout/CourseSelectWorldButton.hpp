#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

class ButtonGroup;
namespace al { class LayoutInitInfo; }

// The buttons on the lower screen that jump to another world. The special worlds have a layout of their own.
// 0x40 bytes
class CourseSelectWorldButton : public al::LayoutActor
{
public:
    CourseSelectWorldButton(const al::LayoutInitInfo& info, bool isSpecial); // 001A2A90
    virtual void appear(); // 001A2A38 v04
    virtual void kill(); // 001A2A1C v08
    void updateWorlds(); // 0025638C
    void setWorld(s32 worldIndex); // 00256384
    void validateButtons(bool isValid); // 001A29D8
    bool isDecided(); // 001A2A08

    ButtonGroup* mButtonGroup; // 30
    s32 mWorldIndex; // 34
    s32 mDecidedWorld; // 38
    u8 unk3C; // 3C
    u8 unk3D[0x3];
};
