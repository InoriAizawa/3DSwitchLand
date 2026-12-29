#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class PlayerBindEndParam;
class PlayerBindPuppet;
class TreeA;
class TreeAPlayerBinderNrvWait;
namespace al { class HitSensor; }
namespace al { class Nerve; }

// Holds the player on the trunk of a TreeA; the place is a height and an angle around it.
// 0x24 bytes
class TreeAPlayerBinder : public al::NerveStateBase
{
public:
    TreeAPlayerBinder(TreeA* tree); // 00177D90
    virtual void init(); // 001779E0 v0C
    bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00177238
    bool isClimbing(); // 0032AF30
    void exeCatch(); // 0017753C
    void exeTurn(const char* actionName, al::Nerve* waitNerve, al::Nerve* jumpNerve); // 001776B4
    void endBindByJump(PlayerBindEndParam* param, bool isBack); // 001779F0
    void exeSlideDown(); // 0017734C

    TreeA* mTree; // C
    PlayerBindPuppet* mPuppet; // 10
    f32 mCatchHeight; // 14
    f32 mHeight; // 18
    f32 mAngle; // 1C
    f32 mSlideSpeed; // 20
};

extern TreeAPlayerBinderNrvWait sTreeAPlayerBinderNrvWait;
