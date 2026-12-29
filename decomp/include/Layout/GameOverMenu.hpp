#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

class ButtonGroup;
namespace al { class LayoutInitInfo; }
namespace al { class SimpleLayoutAppearWaitEnd; }

// Asks after a game over whether to go on or to go back to the title.
// 0x3c bytes
class GameOverMenu : public al::LayoutActor
{
public:
    GameOverMenu(const al::LayoutInitInfo& info); // 001393BC
    virtual void appear(); // 00139358 v04
    virtual void kill(); // 0013933C v08
    bool isDecideTitle(); // 003273CC
    bool isDecideContinue(); // 003273FC

    al::SimpleLayoutAppearWaitEnd* mHeader; // 30
    ButtonGroup* mButtonGroup; // 34
    bool mIsTitleDisabled; // 38
    bool mIsEnd; // 39
    u8 unk3A[0x2];
};
