#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

class ButtonGroup;
namespace al { class LayoutInitInfo; }

// 0x40 bytes
class PhotoAlbumMenu : public al::LayoutActor
{
public:
    PhotoAlbumMenu(s32 photoNum); // 0014EF34
    virtual void appear(); // 0014ECE8 v04
    virtual void init(const al::LayoutInitInfo& info); // 0014EB54 v28
    void updatePage(); // 002638B0
    void startSelect(); // 0014EB10
    void restartSelect(); // 0014EED4
    void invalidateSave(s32 index); // 0014EB44
    bool isDecidedSave(); // 00327EA4
    bool isDecidedBack(); // 00327EB0

    ButtonGroup* mButtonGroup; // 30
    s32 mPhotoNum; // 34
    s32 mSelectIndex; // 38
    bool* mIsSavable; // 3C
};
