#pragma once

#include "System/Container.hpp"

// 0x4 bytes, as far as is known
class IUsePlayerGroundParts
{
public:
    virtual sead::PtrArrayImpl* getGroundParts() = 0; // v00
    virtual sead::PtrArrayImpl* getCeilingParts() = 0; // v04
    virtual sead::PtrArrayImpl* getFrontWallParts() = 0; // v08
    virtual sead::PtrArrayImpl* getWallParts() = 0; // v0C

};
