#pragma once


// 0x4 bytes, as far as is known
class IUseGoal
{
public:
    virtual bool isCaught() = 0; // v00
    virtual bool isShowClear() = 0; // v04
    virtual bool isDemoEnd() = 0; // v08

};
