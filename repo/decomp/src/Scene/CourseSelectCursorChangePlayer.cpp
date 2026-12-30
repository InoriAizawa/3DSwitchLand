#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Save/CourseState.hpp"
#include "Scene/CourseSelectPlayer.hpp"

bool CourseSelectCursor::isDecidedChangePlayer(CourseSelectPlayer* player, CourseSelectLayout* layout)
{
    bool v = rp::isLuigiUnlocked();
    if (!v) return v;
    return layout->isButtonLuigiDecided();
}
