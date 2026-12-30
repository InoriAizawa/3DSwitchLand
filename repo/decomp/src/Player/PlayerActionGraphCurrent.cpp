#include "Player/PlayerActionGraphCurrent.hpp"

#include "Player/PlayerActionNode.hpp"
#include "Player/PlayerParts.hpp"

PlayerAction* PlayerActionGraph::getCurrentAction()
{
    return mCurrentNode->mAction;
}
