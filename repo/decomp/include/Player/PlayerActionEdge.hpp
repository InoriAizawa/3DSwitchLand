#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

class PlayerActionCondition;
class PlayerActionNode;

// Leads from one node to the next when its condition is met.
// 0x18 bytes, as far as is known
class PlayerActionEdge
{
public:
    sead::ListNode mListNode; // 0
    u8 unk8[0x8];
    PlayerActionCondition* mCondition; // 10
    PlayerActionNode* mNextNode; // 14
};
