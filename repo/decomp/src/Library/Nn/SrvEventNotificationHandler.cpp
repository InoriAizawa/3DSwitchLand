#include "Library/Nn/SrvEventNotificationHandler.hpp"

#include "Library/Nn/DspComponent.hpp"

void nn::srv::EventNotificationHandler::handleNotification()
{
    mEvent->signal();
}
