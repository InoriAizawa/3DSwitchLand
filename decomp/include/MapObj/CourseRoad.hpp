#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Types.hpp"

class CourseRoadNrvWait;
namespace al { class ActorInitInfo; }

// The way between two courses of a world map.
// 0x60 bytes
class CourseRoad : public al::MapObjActor
{
public:
    CourseRoad(); // 0016A4B0
    virtual void init(const al::ActorInitInfo& info); // 0016A320 v04
    void setOpen(bool isOpen); // 0016A450
    void startOpen(); // 0016A314
    bool isWait(); // 00329828
    void initPlacement(s32 index, bool isOpen, bool isSpecial, f32 interval); // 0016A388

};

extern CourseRoadNrvWait sCourseRoadNrvWait;
