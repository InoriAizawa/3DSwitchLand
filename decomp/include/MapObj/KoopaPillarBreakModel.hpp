#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"

class KoopaPillarBreakModelNrvBreak;
class KoopaPillarBreakModelNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// The pieces of a broken pillar, which fly about in a random direction.
// 0x68 bytes
class KoopaPillarBreakModel : public al::MapObjActor
{
public:
    KoopaPillarBreakModel(al::LiveActor* pillar, const char* name, const char* archiveName); // 0016E798
    virtual void init(const al::ActorInitInfo& info); // 0016E6C0 v04
    virtual void appear(); // 0016E71C v0C

    al::LiveActor* mPillar; // 60
    const char* mArchiveName; // 64
};

extern KoopaPillarBreakModelNrvWait sKoopaPillarBreakModelNrvWait;
extern KoopaPillarBreakModelNrvBreak sKoopaPillarBreakModelNrvBreak;
