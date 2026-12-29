#pragma once

#include "Types.hpp"

class ButtonGroup;
class ButtonLuigiNrvAppear;

namespace rp { void releaseButton(ButtonGroup* group, s32 id); } // 0027DF80
namespace al { bool isPadHoldRight(s32 port); } // 0027DF98

extern ButtonLuigiNrvAppear sButtonLuigiNrvAppear;
