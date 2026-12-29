#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EntranceCameraObj;
namespace al { class ActorInitInfo; }
namespace al { class CameraTicket; }
namespace al { class LiveActor; }

// Shows the place where the player starts until the player moves or lands.
// 0x70 bytes
class EntranceCameraObj : public al::MapObjActor
{
public:
    EntranceCameraObj(const sead::SafeString& name); // 0017E288
    virtual void init(const al::ActorInitInfo& info); // 0017E1CC v04
    virtual void initAfterPlacement(); // 0017E1A8 v08

    al::CameraTicket* mCameraTicket; // 60
    sead::Vector3f mPlayerStartPos; // 64
};

namespace al { s32 isAlive(al::LiveActor* a1); } // 00264148
namespace rp { al::CameraTicket* initEntranceCamera(s32 id, const sead::Vector3f& trans); } // 002CD3DC
