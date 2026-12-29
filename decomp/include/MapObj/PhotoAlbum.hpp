#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PhotoAlbumNrvOpenEnd;
class PhotoAlbumNrvWait;
class PlayerBindPuppet;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// The album of photos on the course map: the player who touches it turns to it and opens it.
// 0x84 bytes
class PhotoAlbum : public al::MapObjActor
{
public:
    PhotoAlbum(const sead::SafeString& name); // 00120DC0
    virtual void init(const al::ActorInitInfo& info); // 00120D58 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00120D28 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001209F4 v34
    bool isOpenEnd(); // 003265A0

    PlayerBindPuppet* mPlayerPuppet; // 60
    sead::Quatf mPuppetQuat; // 64
    sead::Vector3f mPuppetFront; // 74
    f32 mRotateY; // 80
};

extern PhotoAlbumNrvWait sPhotoAlbumNrvWait;
extern PhotoAlbumNrvOpenEnd sPhotoAlbumNrvOpenEnd;
