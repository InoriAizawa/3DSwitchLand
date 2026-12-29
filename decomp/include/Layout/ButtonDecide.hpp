#pragma once

#include "Layout/ButtonBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class ButtonDecideNrvDecide;
class ButtonDecideNrvDecideEnd;
class ButtonDecideNrvDisable;
class ButtonDecideNrvPush;
class ButtonDecideNrvPushOut;
class ButtonDecideNrvWait;
class ButtonPaneAnim;
class ButtonTouch;

// A button that decides when the pen is lifted on it; when the pen leaves it first, nothing happens.
// 0x28 bytes
class ButtonDecide : public ButtonBase
{
public:
    ButtonDecide(ButtonTouch* touch, ButtonPaneAnim* anim, const char* name); // 001962A8
    virtual void start(); // 00196298 v0C
    virtual void enable(); // 0019629C v14
    virtual void disable(); // 00196218 v18
    virtual void release(); // 0019628C v1C
    virtual void decide(); // 00196254 v20
    virtual bool isSelectable(); // v28
    virtual void onSelect(bool isKeepAnim, bool isSe); // v2C
    virtual void onUnselect(); // v30
    virtual bool isDecided(); // v34
    virtual bool isWait(); // v38
    virtual bool isDeciding(); // v3C
    virtual bool isReleased(); // v40
    virtual bool isDisabled(); // 0032C908 v44
    virtual bool isPushed(); // v48
    virtual bool isPushOut(); // v4C
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    virtual s32 vf54() { return 0; } // never called: not in the game, v54

};

extern ButtonDecideNrvWait sButtonDecideNrvWait;
extern ButtonDecideNrvPush sButtonDecideNrvPush;
extern ButtonDecideNrvPushOut sButtonDecideNrvPushOut;
extern ButtonDecideNrvDecide sButtonDecideNrvDecide;
extern ButtonDecideNrvDecideEnd sButtonDecideNrvDecideEnd;
extern ButtonDecideNrvDisable sButtonDecideNrvDisable;
