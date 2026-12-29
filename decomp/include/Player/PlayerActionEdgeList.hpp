#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

class PlayerActionCondition;
class PlayerActionNode;

// 0x10 bytes, as far as is known
class PlayerActionEdgeList
{
public:
    PlayerActionEdgeList(s32 capacity) { mConditions = new PlayerActionCondition*[capacity]; mNextNodes = new PlayerActionNode*[capacity]; mCapacity = capacity; mNum = 0; }
    void append(PlayerActionCondition* condition, PlayerActionNode* nextNode) { mConditions[mNum] = condition; mNextNodes[mNum] = nextNode; mNum++; }
    PlayerActionCondition** mConditions; // 0
    PlayerActionNode** mNextNodes; // 4
    s32 mCapacity; // 8
    u32 mNum; // C
};
