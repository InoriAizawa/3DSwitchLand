#pragma once


// 0x4 bytes, as far as is known
class IUsePlayerModelHide
{
public:
    virtual void showModel() = 0; // v00
    virtual void hideModel() = 0; // v04
    virtual bool isHideModel() = 0; // v08

};
