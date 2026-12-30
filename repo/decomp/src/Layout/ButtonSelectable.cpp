#include "Layout/ButtonSelectable.hpp"

void ButtonSelectable::onSelect(bool isKeepAnim, bool isSe)
{

}

void ButtonSelectable::onUnselect()
{

}

ButtonSelectable::ButtonSelectable()
{
    mIsSelected = false;
}

bool ButtonSelectable::isSelectable()
{
    return true;
}
