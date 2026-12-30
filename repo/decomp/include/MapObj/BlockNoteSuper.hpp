#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockNoteSuperNrvJump;
class BlockNoteSuperNrvLand;
class BlockNoteSuperNrvNote;
class BlockStateNote;
class PlayerBindEndParam;
class PlayerBindPuppet;
namespace al { class ActorInitInfo; }
namespace al { class CameraTicket; }
namespace al { class HitSensor; }

// The note block that throws the player up to another place: the screen closes on the way up and opens over the landing point.
// 0xa8 bytes
class BlockNoteSuper : public al::MapObjActor
{
public:
    BlockNoteSuper(const sead::SafeString& name); // 001475F4
    virtual void init(const al::ActorInitInfo& info); // 00147344 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00146FF0 v34
    void startBind(al::HitSensor* other, al::HitSensor* self); // 00147260

    PlayerBindPuppet* mPuppet; // 60
    al::CameraTicket* mJumpCameraTicket; // 64
    al::CameraTicket* mLandCameraTicket; // 68
    sead::Vector3f mLandTrans; // 6C
    sead::Quatf mLandQuat; // 78
    BlockStateNote* mStateNote; // 88
    sead::Vector3f mBindPos; // 8C
    sead::Vector3f mClippingTrans; // 98
    bool mIsKeepVelocity; // A4
    u8 unkA5[0x3];
};

extern BlockNoteSuperNrvNote sBlockNoteSuperNrvNote;
extern BlockNoteSuperNrvJump sBlockNoteSuperNrvJump;
extern BlockNoteSuperNrvLand sBlockNoteSuperNrvLand;
extern PlayerBindEndParam sBlockNoteSuperBindEndParam;
