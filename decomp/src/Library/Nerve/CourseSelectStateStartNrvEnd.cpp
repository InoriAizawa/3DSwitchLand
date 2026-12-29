#include "Library/Nerve/CourseSelectStateStartNrvEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectStateStart.hpp"

void CourseSelectStateStartNrvEnd::execute(al::NerveKeeper* a1)
{
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mCinemaFrame->startOpen(-1);
    if (host->mCinemaFrame->mIsAlive) return;
    host->kill();
}
