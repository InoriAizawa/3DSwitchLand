#pragma once

#include "Layout/ButtonTouch.hpp"

// 0x20 bytes, as far as is known
class ButtonNoTouch : public ButtonTouch
{
public:
    ButtonNoTouch();
    virtual bool isHold(); // 0032C8F0 v00
    virtual bool isTriggerInPane(); // 0032C900 v04
    virtual bool isRelease(); // 0032C8E8 v08
    virtual bool isHoldInPane(); // 0032C8F8 v0C

};
