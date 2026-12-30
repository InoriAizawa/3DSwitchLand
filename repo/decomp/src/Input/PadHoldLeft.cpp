#include "Input/PadHoldLeft.hpp"

#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonBase_14.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Types.hpp"

bool al::isPadHoldLeft(s32 port)
{
    return al::isPadHold(port, 0x40000);
}

bool rp::isButtonPushed(ButtonGroup* group, s32 id)
{
    ButtonBase* buttonBase = rp::getButton(group, id);
    if (((ButtonBase_14&)*buttonBase).isDisabled()) return false;
    ButtonBase* buttonBase2 = rp::getButton(group, id);
    return ((ButtonBase_14&)*buttonBase2).isPushed();
}
