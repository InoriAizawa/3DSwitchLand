#pragma once


class PlayerRollingAttackChecker;

// Made with the player's message senders; has no function of its own and nobody reads it.
// 0x8 bytes
class PlayerRollingCheckerHolder
{
public:
    virtual void vf00() {}
    PlayerRollingCheckerHolder(PlayerRollingAttackChecker* rollingChecker); // 001A4954

    PlayerRollingAttackChecker* mRollingChecker; // 4
};
