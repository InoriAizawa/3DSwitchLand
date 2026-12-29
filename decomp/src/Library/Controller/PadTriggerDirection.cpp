#include "Library/Controller/PadTriggerDirection.hpp"

#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonBase_14.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Library/Area/AreaObjFind.hpp"
#include "Library/Nw/ParticleModel.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Types.hpp"

bool al::isPadTriggerRight(s32 port)
{
    return al::isPadTrigger(port, 0x80000);
}

bool al::isPadTriggerLeftStickRight(s32 port)
{
    return al::isPadTrigger(port, 0x800000);
}

bool al::isPadTriggerLeft(s32 port)
{
    return al::isPadTrigger(port, 0x40000);
}

bool al::isPadTriggerLeftStickLeft(s32 port)
{
    return al::isPadTrigger(port, (s32)data_00400000);
}

bool rp::isButtonReleased(ButtonGroup* group, s32 id)
{
    ButtonBase* button = rp::getButton(group, id);
    if (((ButtonBase_14&)*button).isDisabled()) return false;
    ButtonBase* releasedButton = rp::getButton(group, id);
    return ((ButtonBase_14&)*releasedButton).isReleased();
}

bool al::isPadTriggerB(s32 port)
{
    return al::isPadTrigger(port, 2);
}
