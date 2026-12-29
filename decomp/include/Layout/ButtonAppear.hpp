#pragma once

#include "Layout/ButtonDecide.hpp"

class ButtonAppearNrvAppear;
class ButtonPaneAnim;
class ButtonTouch;

// A button that comes in with an animation of its own before it can be pushed.
// 0x28 bytes
class ButtonAppear : public ButtonDecide
{
public:
    ButtonAppear(ButtonTouch* touch, ButtonPaneAnim* anim, const char* waitAnimName); // 0019D728
    virtual void start(); // 0019D71C v0C

};

extern ButtonAppearNrvAppear sButtonAppearNrvAppear;
