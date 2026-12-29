#include "Library/Message/MessageSystemLayoutMessage.hpp"

#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Message/MessageSystemAccess.hpp"

al::MessageHolder* al::getLayoutMessage(const char* layoutName)
{
    return al::getMessageSystem()->findLayoutMessage(layoutName);
}

al::MessageHolder* al::MessageSystem::findLayoutMessage(const char* layoutName)
{
    void** r0_2 = mLayoutMessages.find(layoutName);
    if (r0_2) r0_2 = (void**)*r0_2;
    return (al::MessageHolder*)r0_2;
}
