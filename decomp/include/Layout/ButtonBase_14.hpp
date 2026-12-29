#pragma once


// 0x4 bytes, as far as is known
class ButtonBase_14
{
public:
    virtual bool isDisabled() { return false; } // v00
    virtual bool isDecided(); // 00328994 v04
    virtual bool isWait(); // 003289A4 v08
    virtual bool isDeciding(); // 0032897C v0C
    virtual bool isReleased(); // 003289AC v10
    virtual void sf14_14() {} // v14
    virtual bool isPushed(); // 0032898C v18
    virtual bool isPushOut(); // 0032899C v1C

};
