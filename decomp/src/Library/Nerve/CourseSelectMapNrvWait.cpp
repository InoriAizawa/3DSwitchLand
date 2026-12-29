#include "Library/Nerve/CourseSelectMapNrvWait.hpp"

#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/CourseSelectMap.hpp"
#include "Layout/DualWipe.hpp"
#include "Library/Controller/PadTriggerDirection.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Types.hpp"

void CourseSelectMapNrvWait::execute(al::NerveKeeper* a1)
{
    CourseSelectMap* host = (CourseSelectMap*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    al::isFirstStep(host);
    host->mDecidedIndex = -1;
    for (s32 i = 0; i < 8; i++) {
        if (rp::isButtonDecided(host->mButtonGroup, i)) {
            host->mDecidedIndex = i;
        } else if (rp::isButtonReleased(host->mButtonGroup, i)) {
            ButtonBase* buttonBase = rp::getButton(host->mButtonGroup, i);
            buttonBase->release();
        }
    }
}
