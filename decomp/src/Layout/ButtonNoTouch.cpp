#include "Layout/ButtonNoTouch.hpp"


bool ButtonNoTouch::isRelease()
{
    return false;
}

bool ButtonNoTouch::isHold()
{
    return false;
}

bool ButtonNoTouch::isHoldInPane()
{
    return false;
}

bool ButtonNoTouch::isTriggerInPane()
{
    return false;
}
