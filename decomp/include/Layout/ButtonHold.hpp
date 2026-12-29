#pragma once

#include "Layout/ButtonBase.hpp"
#include "Raw.hpp"

class ButtonPaneAnim;
class ButtonTouch;

// 0x28 bytes
class ButtonHold : public ButtonBase
{
public:
    ButtonHold(ButtonTouch* touch, ButtonPaneAnim* anim, const char* name); // 001961D0
    virtual void enable(); // 001961C4 v14
    virtual void disable(); // 0019608C v18
    virtual void release(); // 001960D4 v1C
    virtual void push(); // 001960C8 v24
    virtual bool isDisabled(); // v28
    virtual bool isWait(); // v2C
    virtual bool isDeciding(); // v30
    virtual bool isPushed(); // v34
    void exePush(); // 001960E8

};
