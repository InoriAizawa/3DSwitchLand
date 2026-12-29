#pragma once


// 0x4 bytes, as far as is known
class IPlayerFallSlowlyState
{
public:
    virtual void start() = 0; // v00
    virtual bool isFirst() = 0; // v04
    virtual bool isBrake() = 0; // v08
    virtual void endBrake() = 0; // v0C

};
