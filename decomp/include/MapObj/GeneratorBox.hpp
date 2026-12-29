#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GeneratorBoxChild;
class GeneratorBoxChildNrvAppear;
class GeneratorBoxChildNrvBound;
class GeneratorBoxNrvEmpty;
class GeneratorBoxNrvReaction;
class GeneratorBoxNrvRecover;
class GeneratorBoxNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class MtxConnector; }

// A box that lets a row of small boxes grow out of it when it is hit; after a time they are gone and it starts anew.
// 0xcc bytes
class GeneratorBox : public al::MapObjActor
{
public:
    GeneratorBox(const sead::SafeString& name); // 0013A014
    virtual void init(const al::ActorInitInfo& info); // 00139A10 v04
    virtual void initAfterPlacement(); // 00139958 v08
    virtual void kill(); // 00139E9C v14
    virtual void startClipped(); // 00139790 v28
    virtual void endClipped(); // 00139584 v2C
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001395DC v34
    virtual void control(); // 00139EE0 v4C
    void updateChildrenPose(); // 001397E8
    bool isInHurry(); // 0032742C

    GeneratorBoxChild* mChildren[20]; // 60
    s32 mChildNum; // B0
    s32 mAppearNum; // B4
    al::MtxConnector* mMtxConnector; // B8
    s32 unkBC; // BC
    s32 mTimer; // C0
    s32 mLimitTime; // C4
    f32 mChildInterval; // C8
};

extern GeneratorBoxNrvWait sGeneratorBoxNrvWait;
extern GeneratorBoxNrvReaction sGeneratorBoxNrvReaction;
extern GeneratorBoxNrvEmpty sGeneratorBoxNrvEmpty;
extern GeneratorBoxNrvRecover sGeneratorBoxNrvRecover;
extern GeneratorBoxChildNrvAppear sGeneratorBoxChildNrvAppear;
extern GeneratorBoxChildNrvBound sGeneratorBoxChildNrvBound;
