#pragma once

#include "Raw.hpp"
#include "Types.hpp"

class DemoSceneObjHolder;
class GameOverMenuNrvDecideContinue;
class GameOverMenuNrvDecideTitle;
struct S_003273CC_0;

// 0x8 bytes, as far as is known
struct S_003273CC_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

namespace rp { void startGameOverBgm(); } // 0015C964
namespace al { void setSpecialLight(const char* name); } // 001E1678
namespace rp { bool tryStartGameOverDemo(DemoSceneObjHolder* demoObjHolder); } // 002D1194

extern GameOverMenuNrvDecideContinue sGameOverMenuNrvDecideContinue;
extern GameOverMenuNrvDecideTitle sGameOverMenuNrvDecideTitle;
