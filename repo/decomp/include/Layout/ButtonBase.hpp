#pragma once

#include "Layout/ButtonBase_14.hpp"
#include "Layout/ButtonSelectable.hpp"
#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ButtonPaneAnim;
class ButtonTouch;
namespace al { class AudioKeeper; }

// 0x28 bytes, as far as is known
class ButtonBase : public al::NerveExecutor, public al::IUseAudioKeeper, public ButtonSelectable, public ButtonBase_14
{
public:
    ButtonBase(ButtonTouch* touch, ButtonPaneAnim* anim, const char* name); // 00253AD0
    virtual void start(); // 00170EF4 v0C
    virtual al::AudioKeeper* getAudioKeeper(); // v10
    virtual void enable(); // 00170EF8 v14
    virtual void disable(); // 00170E70 v18
    virtual void release(); // 00170EF0 v1C
    virtual void decide(); // 00170E74 v20
    virtual void push(); // 00170E78 v24
    void initAudioKeeper(const sead::SafeString& name, s32 seMax); // 00170EFC
    void validateTouch(); // 00260768
    F2 getCenter(); // 0025ED20
    F2 getSize(); // 0025ED30
    void invalidate(); // 00170E7C
    void invalidateTouch(); // 002607DC
    void setWaitAnim(const char* animName); // 0027BE24

    ButtonTouch* mTouch; // 18
    ButtonPaneAnim* mAnim; // 1C
    al::AudioKeeper* mAudioKeeper; // 20
    const char* mWaitAnimName; // 24
};
