#pragma once

#include "Types.hpp"

class ButtonGroup;

namespace rp { bool isPadHoldRight(s32 port); } // 00273480
namespace al { bool isPadHoldLeftStickRight(s32 port); } // 00273484
namespace rp { bool isPadHoldLeft(s32 port); } // 0027348C
namespace al { bool isPadHoldLeftStickLeft(s32 port); } // 00273490
namespace al { bool isPadHoldR(s32 port); } // 00273498
namespace al { bool isPadHoldL(s32 port); } // 002734A0
namespace al { bool isPadHoldY(s32 port); } // 002734A8
namespace al { bool isPadHoldX(s32 port); } // 002734B0
namespace al { bool isPadHoldB(s32 port); } // 002734B8
namespace al { bool isPadHoldA(s32 port); } // 002734C0
namespace rp { void decideButton(ButtonGroup* group, s32 id); } // 002734C8
namespace rp { bool isButtonDecided(ButtonGroup* group, s32 id); } // 002734EC
