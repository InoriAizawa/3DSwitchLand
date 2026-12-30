#include "Sequence/CourseIdWorldNumber.hpp"

#include "Layout/CourseList.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Types.hpp"

// The number the player sees: special worlds count from 1 again.
s32 CourseId::getWorldNumber()
{
    return rp::getCourseList()->getWorldNumber(mWorldIndex);
}
