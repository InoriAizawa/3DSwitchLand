#pragma once


// 0x4 bytes, as far as is known
class IPlayerPropellerFlownFlag
{
public:
    virtual void setFlown() = 0; // v00
    virtual bool isFlown() = 0; // v04

};
