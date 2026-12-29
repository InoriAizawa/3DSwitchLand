#include "Player/PlayerHipDropMsgSender.hpp"

#include "Player/PlayerCollisionMsgSender.hpp"
#include "Player/PlayerStateInfo.hpp"

bool PlayerHipDropMsgSender::send(PlayerCollisionMsgSender* sender)
{
    if (!mIsLanded) return false;
    mIsLanded = false;
    PlayerStateInfo* stateInfo = mStateInfo;
    if (!stateInfo->isStatue()) return sender->sendToGroundParts(5);
    return sender->sendToGroundParts(6);
}

void PlayerHipDropMsgSender::onLand()
{
    mIsLanded = true;
}

PlayerHipDropMsgSender::PlayerHipDropMsgSender(PlayerStateInfo* stateInfo)
{
    mIsLanded = false;
    mStateInfo = stateInfo;
}
