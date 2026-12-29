#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

class PlayerAction;
class PlayerActionCondition;

// An action and the conditions under which another node follows it.
// 0x14 bytes, as far as is known
class PlayerActionNode
{
public:
    virtual void vf00() {}
    PlayerActionNode(PlayerAction* action); // 00252134
    void appendEdge(PlayerActionCondition* condition, PlayerActionNode* nextNode); // 00251E20

    PlayerAction* mAction; // 4
    sead::ListNode mEdgeList; // 8
    s32 mEdgeNum; // 10
};
