#pragma once


// 0x4 bytes, as far as is known
class IUseCoinObserver
{
public:
    virtual void onGetCoin() = 0; // v00
    virtual void onDisappearCoin() = 0; // v04

};
