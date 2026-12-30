#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BeatBlockNrvWait;
namespace al { class ActorInitInfo; }

// 0x68 bytes
class BeatBlock : public al::MapObjActor
{
public:
    BeatBlock(const sead::SafeString& name); // 0031A44C
    virtual void init(const al::ActorInitInfo& info); // 0031A398 v04
    void startAppear(); // 002623B4
    void startDisappear(); // 00262334

    s32 mOrder; // 60
    bool mIsExistDisappearAction; // 64
    u8 unk65[0x3];
};

extern BeatBlockNrvWait sBeatBlockNrvWait;
