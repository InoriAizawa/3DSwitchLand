#pragma once


// 0x4 bytes, as far as is known
class IUsePlayerDamage
{
public:
    virtual void onDamage() = 0; // v00
    virtual void onLastDamage() = 0; // v04

};
