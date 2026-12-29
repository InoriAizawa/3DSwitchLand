#pragma once

#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class SeadAudioPlayer; }
namespace al { class SoundDataBase; }
namespace al { class SoundHeapLevel; }
namespace al { class SoundResourceLoader; }

// 0x18 bytes
class al::SoundResourceLoader
{
public:
    SoundResourceLoader(s32 maxLevelNum, s32 maxItemNum, al::SeadAudioPlayer* audioPlayer, s32 soundHeapCtrl); // 002519E4
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool loadItem(s32 itemId, s32 loadFlag); // 001DF520 v08
    void popLevel(); // 001DF5B4
    s32 pushLevel(const sead::SafeString& name); // 002602EC
    void loadStationed(al::SoundDataBase* dataBase); // 0024AA7C
    bool isExistLevel(const sead::SafeString& levelName); // 0033537C

    sead::PtrArray<al::SoundHeapLevel> mLevels; // 4
    s32 mLevel; // 10
    s32 mSoundHeapCtrl; // 14
};
