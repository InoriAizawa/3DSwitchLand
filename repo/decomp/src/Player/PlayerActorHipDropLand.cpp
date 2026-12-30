#include "Player/PlayerActor.hpp"
#include "Player/PlayerHipDropMsgSender.hpp"

void PlayerActor::onHipDropLand()
{
    PlayerHipDropMsgSender* hipDropMsgSender = mHipDropMsgSender;
    hipDropMsgSender->onLand();
}
