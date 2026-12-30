#pragma once

#include "Types.hpp"

// 0x8 bytes, as far as is known
class ButtonSelectable
{
public:
    ButtonSelectable(); // 0016CBBC
    virtual bool isSelectable(); // 00329904 v00
    virtual void onSelect(bool isKeepAnim, bool isSe); // 0016CBB4 v04
    virtual void onUnselect(); // 0016CBB8 v08
    void tryUnselect(); // 0025EBAC
    void trySelect(bool isKeepAnim, bool isSe); // 0025ED40

    bool mIsSelected; // 4
    u8 unk5[0x3];
};
