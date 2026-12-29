#pragma once

#include "Library/Scene/ISceneObjTypes.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

struct S_C_003CE344_20;
struct S_C_003CE344_20_8;
namespace al { class ActorInitInfo; }
namespace al { class BgmDirector; }
namespace al { class SceneAudio; }
namespace al { class SoundListenerTarget; }
namespace al { class SoundListenerUpdater; }
namespace al { class StageSe; }
namespace al { class WaterSoundModifier; }

// 0x39 bytes, as far as is known
struct S_C_003CE344_20_8
{
    u8 unk0[0x38];
    u8 unk38; // 38
};

// 0xc bytes, as far as is known
struct S_C_003CE344_20
{
    u8 unk0[0x8];
    S_C_003CE344_20_8* unk8; // 8
};

// 0x24 bytes
class al::SceneAudio : public al::ISceneObj, public sead::IDisposer
{
public:
    SceneAudio(); // 0018B374
    virtual const char* getSceneObjName(); // 0032C470 v00
    virtual void initAfterPlacementSceneObj(const al::ActorInitInfo& info); // 002558A4 v04
    virtual ~SceneAudio() {} // v0C
    void init(const char* stageName, s32 scenario); // 0018B290
    void finalize(); // 0018B348
    void initListenerUpdater(al::SoundListenerTarget* target); // 001BAAFC
    void update(); // 001D5C9C
    void initStageSe(const char* stageName); // 0018B248
    void initWaterSoundModifier(); // 001DE05C
    void update_001D58E0(); // 001D58E0

    al::SoundListenerUpdater* mListenerUpdater; // 14
    al::StageSe* mStageSe; // 18
    al::WaterSoundModifier* mSoundModifier; // 1C
    al::BgmDirector* mBgmDirector; // 20
};

namespace al { bool isExistAreaObjDirector(); } // 001E2858
namespace rp { bool isMuteBgm(); } // 00255890
