#include "Player/PlayerActionMultiCondition.hpp"

#include "Player/PlayerActionMultiConditionTypes.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

bool PlayerActionMultiCondition::isMet()
{
    s32 isAllMet = 1;
    sead::ListNode* next = mConditionList.mNext;
    s32 nodeOffset = mNodeOffset;
    for (;;) {
        s32 node = (s32)((u8*)next + -nodeOffset);
        if (node == (s32)((u8*)this + -mNodeOffset + 0x4)) break;
        s32 condition = field<s32>(node, 0x0);
        s32 isConditionMet = vcall<s32>(condition, 0x8);
        next = (sead::ListNode*)field<s32>(node, nodeOffset + 0x4);
        isAllMet = (isConditionMet & isAllMet) != 0 ? 1 : 0;
    }
    return isAllMet;
}

void PlayerActionMultiCondition::setup()
{
    sead::ListNode* next = mConditionList.mNext;
    s32 nodeOffset = mNodeOffset;
    for (;;) {
        s32 node = (s32)((u8*)next + -nodeOffset);
        if (node == (s32)((u8*)this + -mNodeOffset + 0x4)) break;
        s32 condition = field<s32>(node, 0x0);
        vcall<void>(condition, 0xC);
        next = (sead::ListNode*)field<s32>(node, nodeOffset + 0x4);
    }
}

PlayerActionMultiCondition::PlayerActionMultiCondition()
{
    mConditionList.mNext = &mConditionList;
    mConditionNum = 0;
    mConditionList.mPrev = &mConditionList;
    mNodeOffset = 4;
}
