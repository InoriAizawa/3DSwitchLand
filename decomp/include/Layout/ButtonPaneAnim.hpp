#pragma once

#include "Types.hpp"

namespace al { class LayoutActor; }

// 0xc bytes
class ButtonPaneAnim
{
public:
    ButtonPaneAnim(al::LayoutActor* layout, const char* groupName); // 00170F64
    virtual al::LayoutActor* getLayout(); // 003299DC v00
    virtual void start(const char* animName, s32 animIndex); // 0027E68C v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual bool isEnd(); // 003299B4 v0C
    virtual void show(); // 001C824C v10
    virtual void hide(); // 001C7FB4 v14

    al::LayoutActor* mLayout; // 4
    const char* mGroupName; // 8
};
