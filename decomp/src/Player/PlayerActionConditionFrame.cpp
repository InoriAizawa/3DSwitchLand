#include "Player/PlayerActionConditionFrame.hpp"

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

bool PlayerActionConditionFrame::isMet()
{
    u32 frame;
    PlayerActionCondition* condition = mCondition;
    if (condition) {
        frame = condition->isMet();
        if ((s32)frame == 0) goto LF;
    }
    frame = mFrame;
    if (frame >= mFrameMax) return (s32)frame == (s32)mFrameMax ? 1 : 0;
    frame = (s32)frame + 1;
LF:;
    mFrame = frame;
    return (s32)frame == (s32)mFrameMax ? 1 : 0;
}

void PlayerActionConditionFrame::setup()
{
    PlayerActionCondition* condition = mCondition;
    if (condition) condition->setup();
    mFrame = 0;
}

PlayerActionConditionFrame::PlayerActionConditionFrame(u32 frameMax, PlayerActionCondition* condition)
{
    mFrameMax = frameMax;
    mFrame = 0;
    mCondition = condition;
}
