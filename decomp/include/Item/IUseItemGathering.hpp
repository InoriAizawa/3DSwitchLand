#pragma once


// What an ItemGathering asks of its members.
// 0x4 bytes, as far as is known
class IUseItemGathering
{
public:
    virtual bool isGot() = 0; // v00
    virtual bool isTimeUp() = 0; // v04

};
