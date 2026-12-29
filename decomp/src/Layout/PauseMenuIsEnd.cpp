#include "Layout/PauseMenu.hpp"
#include "Layout/WindowConfirm.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PauseMenuNrvEnd.hpp"
#include "Library/Nerve/PauseMenuNrvEndCourseSelect.hpp"
#include "Library/Nerve/PauseMenuNrvEndTitle.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

bool PauseMenu::isEndTitle()
{
    s32 result;
    WindowConfirm* confirmWindow = mConfirmWindow;
    if (confirmWindow && !confirmWindow->mIsAlive && al::isNerve((al::LiveActor*)this, &sPauseMenuNrvEndTitle)) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

bool PauseMenu::isEnd()
{
    s32 result;
    if (!mIsAlive && al::isNerve((al::LiveActor*)this, &sPauseMenuNrvEnd)) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

bool PauseMenu::isEndCourseSelect()
{
    s32 result;
    WindowConfirm* confirmWindow = mConfirmWindow;
    if (confirmWindow && !confirmWindow->mIsAlive && al::isNerve((al::LiveActor*)this, &sPauseMenuNrvEndCourseSelect)) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
