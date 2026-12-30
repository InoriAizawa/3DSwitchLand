#include "Player/PlayerDeadStarter.hpp"

#include "Player/PlayerActionGraphCurrent.hpp"
#include "Player/PlayerParts.hpp"

void PlayerDeadStarter::start()
{
    mActionGraph->mNextNode = mDeadNode;
}
