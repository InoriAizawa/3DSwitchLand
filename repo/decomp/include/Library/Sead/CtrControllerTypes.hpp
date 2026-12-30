#pragma once

#include "Library/Sead/Controller.hpp"

namespace sead { class ControllerMgr; }
namespace sead { class CtrController; }

// The console's own buttons, Circle Pad and touch screen as a sead controller.
// 0x15c bytes
class sead::CtrController : public sead::Controller
{
public:
    CtrController(sead::ControllerMgr* mgr); // 002DB264
    virtual void calcImpl(); // 002DB000 v14

};
