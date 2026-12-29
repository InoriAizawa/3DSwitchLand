#include "Layout/CourseSelectWorldButton.hpp"

bool CourseSelectWorldButton::isDecided()
{
    return mDecidedWorld != -1 ? 1 : 0;
}
