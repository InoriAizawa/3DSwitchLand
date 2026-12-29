#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class NoteObjGenerator;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A musical note, placed or left behind by a NoteObjGenerator.
// 0x88 bytes
class NoteObj : public al::MapObjActor
{
public:
    NoteObj(NoteObjGenerator* generator); // 003127B8
    NoteObj(const char* name); // 00312868
    virtual void init(const al::ActorInitInfo& info); // 0031265C v04
    virtual void initAfterPlacement(); // 00312658 v08
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 003125B4 v34
    virtual void control(); // 00312788 v4C
    void appearAt(const sead::Vector3f& trans); // 00312730

    sead::Quatf mStartQuat; // 60
    bool mIsGot; // 70
    bool mIsFloat; // 71
    u8 unk72[0x2];
    s32 unk74; // 74
    sead::Vector3f mStartTrans; // 78
    NoteObjGenerator* mGenerator; // 84
};
