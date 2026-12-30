#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

namespace al { class LayoutInitInfo; }

// The game's title; its part "Title" stays when the menu for the save files comes.
// 0x30 bytes
class TitleLogo : public al::LayoutActor
{
public:
    TitleLogo(const al::LayoutInitInfo& info); // 003251E4
    virtual void appear(); // 0032516C v04
    virtual void kill(); // 00325154 v08
    void appearLogo(s32 isHideTitle); // 003250D8
    bool isEndLogo(); // 0032511C
    void endLogo(); // 003251BC
    bool isAppeared(); // 003251C8
    void startBegin(); // 00325090

};
