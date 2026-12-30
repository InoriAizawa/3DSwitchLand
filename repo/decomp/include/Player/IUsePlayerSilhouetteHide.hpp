#pragma once


// 0x4 bytes, as far as is known
class IUsePlayerSilhouetteHide
{
public:
    virtual void showSilhouette() = 0; // v00
    virtual void hideSilhouette() = 0; // v04
    virtual bool isHideSilhouette() = 0; // v08

};
