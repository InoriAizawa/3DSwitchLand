#pragma once


class IUseItemPose;

// 0x4 bytes, as far as is known
class CoinRedStarter_60
{
public:
    virtual void onCoinGot(IUseItemPose* coin) = 0; // v00
    virtual void onCoinTimeUp() = 0; // v04

};
