#pragma once

#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class MapSoundCode; }
namespace al { class SoundActionInfo; }
namespace al { class SoundEmitterInfo; }
namespace al { class SoundResourceLoader; }
namespace al { class SoundUserInfo; }

// The sounds of one kind of actor: which actions play what, and where on it they come from.
// 0x28 bytes
class al::SoundUserInfo
{
public:
    virtual void vf00() {}
    SoundUserInfo(); // 001D7538
    al::MapSoundCode* tryFindMapSoundCode(const sead::SafeString& codeName); // 00334594
    void loadSounds(al::SoundResourceLoader* loader, const char* actionGroupName); // 00260350
    void requestSounds(const char* actionGroupName); // 0025FBBC
    void clear(); // 001D7524
    void allocEmitterInfos(s32 num); // 001D73A8
    void allocActionInfos(s32 num); // 001D7398
    void initMapSoundCodes(); // 001D73B8
    void addMapSoundCode(s32 soundId); // 001D6F70
    al::SoundActionInfo* getActionInfo(s32 index); // 00334588

    const char* mName; // 4
    sead::PtrArray<al::SoundEmitterInfo> mEmitterInfos; // 8
    sead::PtrArray<al::SoundActionInfo> mActionInfos; // 14
    bool mIsUseMapSoundCode; // 20
    u8 unk21[0x3];
    sead::PtrArray<al::MapSoundCode>* mMapSoundCodes; // 24
};
