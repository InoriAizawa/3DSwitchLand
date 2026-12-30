#include "Layout/ButtonLuigi.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonLuigiNrvDecide.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

bool CourseSelectLayout::isButtonLuigiDecided()
{
    return mLuigiButton->isDecided();
}

bool ButtonLuigi::isDecided()
{
    s32 v3;
    if (al::isFirstStep(this) && al::isNerve((al::LiveActor*)this, &sButtonLuigiNrvDecide)) {
        v3 = 1;
    } else {
        v3 = 0;
    }
    return v3;
}
