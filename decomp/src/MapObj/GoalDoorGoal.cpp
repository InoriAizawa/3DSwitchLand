#include "Library/Cfl/CflShape.hpp"
#include "Library/Nerve/GoalDoorNrvEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/GoalDoor.hpp"

bool GoalDoor::isDemoEnd()
{
    return al::isNerve(this, &sGoalDoorNrvEnd);
}

bool GoalDoor::isShowClear()
{
    return mIsCaught;
}

bool GoalDoor::isCaught()
{
    return mIsCaught;
}
