#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

class ButtonGroup;
namespace al { class LayoutInitInfo; }

// The bottom screen of the title: the button for StreetPass and, once the demo is over, a picture of the controls that lights up what is pushed.
// 0x44 bytes
class TitleMenu : public al::LayoutActor
{
public:
    TitleMenu(const al::LayoutInitInfo& info); // 00127008
    virtual void appear(); // 00126EDC v04
    virtual void kill(); // 00126EB8 v08
    void end(); // 00126EAC
    void appearBegin(); // 001268F4
    bool updateInput(); // 00126968
    void setLoadEnd(); // 00126D5C
    void setType(s32 type); // 00126D68
    bool isStarted(); // 00126DFC
    bool isDecidedStreetPassConfig(); // 00126E4C
    bool isDecidedStartBack(); // 00126E7C
    bool isAppeared(); // 00126FEC
    void setActive(bool isActive); // 0027396C
    bool isStartBackButtonDecided(); // 002734E0
    void setStreetPassConfigValid(bool isValid); // 0027B8F4

    ButtonGroup* mButtons; // 30
    s32 mDecidedId; // 34
    s32 mPushedFlags; // 38
    bool mIsAppeared; // 3C
    bool mIsActive; // 3D
    u8 unk3E; // 3E
    bool mIsLoadEnd; // 3F
    bool mIsDecidedWhileLoading; // 40
    u8 unk41[0x3];
};
