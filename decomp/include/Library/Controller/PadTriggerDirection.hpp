#pragma once

#include "Types.hpp"

class ButtonGroup;

namespace al { bool isPadTriggerRight(s32 port); } // 00263840
namespace al { bool isPadTriggerLeftStickRight(s32 port); } // 00263848
namespace al { bool isPadTriggerLeft(s32 port); } // 00263850
namespace al { bool isPadTriggerLeftStickLeft(s32 port); } // 00263858
namespace rp { bool isButtonReleased(ButtonGroup* group, s32 id); } // 00263860
namespace al { bool isPadTriggerB(s32 port); } // 002638A8
