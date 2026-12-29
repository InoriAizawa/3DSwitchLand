#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class KoopaDoorLastNrvOpen;
class PlayerBindPuppet;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// The door at the end of the last castle: it opens as the player comes near and takes them through.
// 0x64 bytes
class KoopaDoorLast : public al::MapObjActor
{
public:
    KoopaDoorLast(const sead::SafeString& name); // 00141C98
    virtual void init(const al::ActorInitInfo& info); // 00141AB8 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001418F8 v34
    bool isEntered(); // 00327680
    void exeEnter(); // 00141B2C

    PlayerBindPuppet* mPuppet; // 60
};

extern KoopaDoorLastNrvOpen sKoopaDoorLastNrvOpen;
