#pragma once

#include "Types.hpp"

class ButtonBase;
class ButtonGroup;
namespace al { class MiiSystem; }

al::MiiSystem* getMiiSystem(); // 0027BAA4
bool isAssistBlockUnused(); // 0027BAB4
s32 calcStarNum(); // 0027BAF4
namespace rp { ButtonBase* getButton(ButtonGroup* group, s32 id); } // 0027BE68
