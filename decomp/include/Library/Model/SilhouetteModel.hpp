#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Types.hpp"

struct S_001E9390;
struct S_001E9390_28;
namespace al { class ActorInitInfo; }
namespace al { class SilhouetteModel; }

// 0x2c bytes, as far as is known
struct S_001E9390
{
    u8 unk0[0x28];
    S_001E9390_28* unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_001E9390_28
{
    S_00129470* unk0; // 0
};

// A second model of an actor that is drawn as a flat shape where something hides the actor.
// 0x64 bytes
class al::SilhouetteModel : public al::LiveActor
{
public:
    SilhouetteModel(al::LiveActor* parent, const al::ActorInitInfo& info, const char* archivePath, const char* executorName, s32 isFixedModel); // 0023FB88
    virtual void movement(); // 001CD424 v1C

    al::LiveActor* mParent; // 60
};

namespace al { void initFixedModel(al::LiveActor* actor, const al::ActorInitInfo& info, const char* archivePath, s32 blendAnimMax, const char* silhouettePath, const char* animArchivePath, al::LiveActor* original, const char* silhouetteExecutorName); } // 001E9390
