#pragma once

#include "Types.hpp"

class ButtonGroup;

namespace al { bool isPadHoldLeft(s32 port); } // 0027DF30
namespace rp { bool isButtonPushed(ButtonGroup* group, s32 id); } // 0027DF38
