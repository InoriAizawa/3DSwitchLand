#include "Library/Message/MessageSystemAccess.hpp"

#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Nn/AppletSleep.hpp"
#include "System/GameSystem.hpp"

al::MessageSystem* al::getMessageSystem()
{
    GameSystem* gameSystem = getGameSystem();
    return gameSystem->mMessageSystem;
}
