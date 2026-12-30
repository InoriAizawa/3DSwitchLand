#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorSeInfo; }
namespace al { class AudioKeeper; }
namespace al { class IUseAudioKeeper; }
namespace al { class JointMtxFinder; }
namespace al { class MapSoundCode; }
namespace al { class Se; }
namespace al { class SeActionHolder; }
namespace al { class SeEmitterHolder; }
namespace al { class SeEmitterSourceFactory; }
namespace al { class SeList; }
namespace al { class SoundProperty; }
namespace al { class SoundVolumeControl; }

// 0x40 bytes, as far as is known
class al::AudioKeeper
{
public:
    AudioKeeper(const sead::SafeString& name, s32 maxSeNum); // 002507C4
    void initSource3D(const al::ActorSeInfo& info); // 001BF02C
    void init(const al::ActorSeInfo& info, al::SeEmitterSourceFactory* sourceSetting); // 001BF538
    void stopSeByAction(const sead::SafeString& actionName, s32 fadeFrames); // 001BF0D4
    void validate(); // 001BF12C
    void startSeByAction(const sead::SafeString& actionName); // 001BF268
    void setMapSoundCode(const char* codeName); // 001BF2DC
    s32 holdSeByAction(const sead::SafeString& actionName, s32 param); // 001BF30C
    s32 tryStartSeByAction(const sead::SafeString& actionName); // 001BF400
    void initSource2D(const al::ActorSeInfo& info); // 0025076C
    al::Se* holdSe(s32 seId, al::SoundProperty* property, const char* emitterName, s32 param, s32 a5); // 001BF47C
    al::Se* startSe(s32 seId, al::SoundProperty* property, const char* emitterName, s32 a4); // 001BF518
    al::Se* startSeCore(s32 seId, al::SoundProperty* property, s32 param, const char* emitterName, s32 a5); // 0024FEE4
    void invalidate(); // 0024AD8C
    void update(); // 00268E78
    void stopSe(s32 seId, s32 fadeFrames); // 00242EEC
    al::Se* startSeByName(const sead::SafeString& soundName, s32 param); // 002710B8
    void stopAllSe(s32 fadeFrames); // 001D9EB0
    void resetEmitterPosition(); // 001D9D6C
    al::Se* holdSeByName(const sead::SafeString& name, const char* emitterName, s32 holdFrames); // 0024EA1C
    void stopSe(const sead::SafeString& seName, s32 fadeFrames); // 0025012C
    bool isPlayingSe(const sead::SafeString& name); // 0032FFD8

    bool mIsValid; // 0
    u8 unk1[0x3];
    al::SeActionHolder* mActionHolder; // 4
    al::SeEmitterHolder* mEmitterHolder; // 8
    al::SeList* mSeList; // C
    sead::BufferedSafeString mName; // 10
    sead::SafeString mUserName; // 1C
    sead::SafeString mActionGroupName; // 24
    s32 unk2C; // 2C
    al::JointMtxFinder* mJointMtxFinder; // 30
    al::MapSoundCode* mMapSoundCode; // 34
    s32 unk38; // 38
    al::SoundVolumeControl* mVolumeControl; // 3C
};

namespace al { al::Se* tryFindPlayingSe(al::IUseAudioKeeper* user, const sead::SafeString& name); } // 00330018
