#pragma once

#include "Raw.hpp"

class PlayerModelHolder;

// 0x8 bytes
class PlayerEffect
{
public:
    PlayerEffect(PlayerModelHolder* modelHolder); // 0013DE48
    virtual void emit(const char* name); // 0027BE78 v00
    virtual void tryDelete(const char* name); // 0027969C v04
    virtual bool isAlive(const char* name); // 003274D4 v08

    PlayerModelHolder* mModelHolder; // 4
};
