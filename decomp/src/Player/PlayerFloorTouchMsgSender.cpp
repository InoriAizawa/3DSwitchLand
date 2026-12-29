#include "Player/PlayerFloorTouchMsgSender.hpp"

#include "Player/PlayerCollisionMsgSender.hpp"

bool PlayerFloorTouchMsgSender::send(PlayerCollisionMsgSender* sender)
{
    if (sender->sendToGroundParts(2)) return true;
    return sender->sendToGroundParts(1);
}

PlayerFloorTouchMsgSender::PlayerFloorTouchMsgSender()
{

}
