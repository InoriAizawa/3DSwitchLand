#pragma once


// 0x4 bytes, as far as is known
class IUsePlayerTailAttack
{
public:
    virtual void startTailAttack() = 0; // v00
    virtual void validateTailAttackSensor() = 0; // v04
    virtual void invalidateTailAttackSensor() = 0; // v08

};
