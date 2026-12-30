#pragma once


class PlayerCollisionMsgSender;

// 0x4 bytes, as far as is known
class IPlayerHipDropMsgSender
{
public:
    virtual bool send(PlayerCollisionMsgSender* sender) = 0; // v00

};
