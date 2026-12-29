#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class PlayerPuppet;
namespace al { class LayoutInitInfo; }
namespace al { class MessageHolder; }
namespace al { class SimpleLayoutAppearWaitEnd; }
namespace al { class WipeSimple; }
namespace cfl { class StoreData; }

// The window with the texts of the game, page by page, with a Mii beside it if there is one; the player stands still for it.
// 0x4c bytes
class WindowMessage : public al::LayoutActor
{
public:
    WindowMessage(const char* name, al::LayoutInitInfo* info); // 001467F4
    virtual void appear(); // 001467AC v04
    virtual void kill(); // 001466C0 v08
    void startMessage(const char* category, const char* label, bool isWaitPuppet); // 001466F4
    void startMessageWithMii(const char* category, const char* label, cfl::StoreData* mii, s32 color, bool isWaitPuppet); // 001464F4
    void startTextWithMii(const char16* text, cfl::StoreData* mii, s32 color, bool isWaitPuppet); // 001465F4

    al::SimpleLayoutAppearWaitEnd* mGuideAButton; // 30
    al::WipeSimple* mWipeDark; // 34
    PlayerPuppet* mPuppet; // 38
    al::MessageHolder* mMessageHolder; // 3C
    const char* mLabel; // 40
    const char16* mText; // 44
    bool mIsShowMii; // 48
    u8 unk49[0x3];
};
