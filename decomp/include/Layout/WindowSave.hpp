#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "System/SafeString.hpp"

class LuigiSoundReplacer;
class WindowSave;
class WindowSaveNrvAppear;
namespace al { class LayoutInitInfo; }
namespace al { class SimpleLayoutAppearWaitEnd; }

// 0x34 bytes
class WindowSave : public al::LayoutActor
{
public:
    WindowSave(const al::LayoutInitInfo& info); // 00127F10
    virtual void appear(); // 00127EE0 v04
    virtual void kill(); // 00127EC0 v08
    bool isEndTiming(); // 00326740

    al::SimpleLayoutAppearWaitEnd* mGuideAButton; // 30
};

namespace rp { void switchPlayerCharacter(); } // 001A4D68
namespace rp { bool isPlayerCharacterChanged(); } // 001A4DB8
namespace rp { void createPlayerResource(bool isLuigi); } // 001A4DD0
namespace rp { void removePlayerResource(); } // 001A4E0C
namespace al { void removePlayerResourceCategory(const sead::SafeString& category); } // 0025280C
namespace rp { void setPlayerSound(bool isLuigi); } // 0025DCC0
namespace rp { void removePlayerResourceAndSound(); } // 0025DD64

extern WindowSaveNrvAppear sWindowSaveNrvAppear;
extern LuigiSoundReplacer sLuigiSoundReplacer;
