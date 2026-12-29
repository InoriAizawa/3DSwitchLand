#include "Layout/ButtonGroupUtil.hpp"

#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Types.hpp"

void rp::updateButtonGroup(ButtonGroup* group)
{
    group->updateNerve();
}

void rp::enableButton(ButtonGroup* group, s32 id)
{
    ButtonBase* buttonBase = rp::getButton(group, id);
    buttonBase->enable();
}

void rp::disableButton(ButtonGroup* group, s32 id)
{
    ButtonBase* buttonBase = rp::getButton(group, id);
    buttonBase->disable();
}
