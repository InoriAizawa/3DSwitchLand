#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectPlayerRunDirection.hpp"

void CourseSelectPlayer::update()
{
    updateNerve();
}

void CourseSelectPlayer::startWait()
{
    al::setNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvWait);
}
