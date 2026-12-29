#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

class CourseSelectPlayer;
namespace al { class LayoutInitInfo; }

// The little Mario on the lower screen's map, who runs along with the player in the course select.
// 0x38 bytes
class CourseSelectMario : public al::LayoutActor
{
public:
    CourseSelectMario(const al::LayoutInitInfo& info); // 0017C624
    virtual void appear(); // 0017C5C8 v04
    virtual void kill(); // 0017C5C4 v08
    void update(CourseSelectPlayer* player); // 0017C414
    void setCoursePos(f32 pos); // 0025819C

    s32 mDirection; // 30
    f32* mPointTransX; // 34
};
