#pragma once

#include "Types.hpp"

class PatanBoardNrvClose;
class PatanBoardNrvHide;
class PatanBoardNrvOpen;
class PatanBoardNrvOpenStart;
class PatanBoardNrvWait;
class PatanBoardStarterNrvOnToOff;
class PatanBoardStarterNrvOnWait;
class PatanBoxNrvClose;
class PatanBoxNrvOpenWait;
struct S_00120750_0;
namespace al { class FunctorBase; }
namespace al { class IUseStageSwitch; }

// 0x1c bytes, as far as is known
struct S_00120750_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

namespace al { bool listenStageSwitchOnB(al::IUseStageSwitch* user, const al::FunctorBase& onSwitchOn); } // 002787E0
namespace al { void tryOffStageSwitchA(al::IUseStageSwitch* user); } // 002788B0

extern PatanBoardNrvHide sPatanBoardNrvHide;
extern PatanBoardNrvOpenStart sPatanBoardNrvOpenStart;
extern PatanBoardNrvOpen sPatanBoardNrvOpen;
extern PatanBoardNrvWait sPatanBoardNrvWait;
extern PatanBoardNrvClose sPatanBoardNrvClose;
extern PatanBoardStarterNrvOnWait sPatanBoardStarterNrvOnWait;
extern PatanBoardStarterNrvOnToOff sPatanBoardStarterNrvOnToOff;
extern PatanBoxNrvOpenWait sPatanBoxNrvOpenWait;
extern PatanBoxNrvClose sPatanBoxNrvClose;
