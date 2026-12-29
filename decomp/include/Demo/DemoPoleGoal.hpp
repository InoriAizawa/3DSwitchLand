#pragma once

#include "Demo/DemoSceneObj.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoPoleGoal;
namespace al { class ActorInitInfo; }

// The goal pole in the scenes with Mario, Peach and Bowser; its flag shows how the last course was finished.
// 0xa0 bytes, as far as is known
class DemoPoleGoal : public al::MapObjActor, public DemoSceneObj
{
public:
    DemoPoleGoal(const sead::SafeString& name); // 0017E160
    virtual void init(const al::ActorInitInfo& info); // 0017DE70 v04
    virtual void startCut(s32 cut); // v60
    virtual void setBaseMtx(sead::Matrix34f* mtx); // 0017E02C v64
    virtual void init(const al::ActorInitInfo& info, const al::ActorInitInfo& parentInfo); // v68
    virtual void end(); // v6C

    bool mIsSuper; // 9C
    u8 unk9D[0x3];
};

namespace rp { const char* getLastCourseGoalFlagAnimName(); } // 0025AF54
namespace rp { s32 getLastCourseGoalHeightRate(); } // 0025B6A4
