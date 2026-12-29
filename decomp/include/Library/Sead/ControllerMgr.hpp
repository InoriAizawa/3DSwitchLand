#pragma once

#include "Library/Sead/CalculateTaskTypes.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

namespace sead { class ControlDevice; }
namespace sead { class Controller; }
namespace sead { class ControllerMgr; }
namespace sead { class TaskConstructArg; }

// 0xdc bytes
class sead::ControllerMgr : public sead::CalculateTask
{
public:
    ControllerMgr(sead::TaskConstructArg* arg); // 002DAF68
    ~ControllerMgr(); // 002DAFD0
    virtual void prepare(); // 002DADC4 v24
    virtual void calc(); // 002DAD4C v54
    sead::ControlDevice* getControlDevice(s32 id); // 00223940

    bool mIsInstance; // BC
    u8 unkBD[0x3];
    sead::ListNode mDeviceList; // C0
    s32 mDeviceNum; // C8
    s32 mDeviceListOffset; // CC
    sead::PtrArray<sead::Controller> mControllers; // D0
};
