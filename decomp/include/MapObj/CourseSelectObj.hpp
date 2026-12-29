#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CourseSelectObj;
namespace al { class ActorInitInfo; }

// 0x60 bytes
class CourseSelectObj : public al::MapObjActor
{
public:
    CourseSelectObj(const sead::SafeString& a1); // 0015A5E0
    virtual void init(const al::ActorInitInfo& info); // 0015A514 v04

};

namespace rp { s32 getCourseSelectWorldIndex(); } // 001B948C
