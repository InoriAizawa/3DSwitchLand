#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class CameraTicket; }
namespace al { class HitSensor; }

// 0x68 bytes
class TrickHintPanel : public al::MapObjActor
{
public:
    TrickHintPanel(const sead::SafeString& a1); // 001551EC
    virtual void init(const al::ActorInitInfo& info); // 001551A4 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00155124 v34

    al::CameraTicket* mCamera; // 60
    bool mIsStarted; // 64
    u8 unk65[0x3];
};
