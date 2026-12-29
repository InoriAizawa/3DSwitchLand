#include "Player/PlayerActionNode.hpp"
#include "Player/PlayerParts.hpp"

PlayerActionNode::PlayerActionNode(PlayerAction* action)
{
    mAction = action;
    mEdgeList.mNext = &mEdgeList;
    mEdgeNum = 0;
    mEdgeList.mPrev = &mEdgeList;
}
