#include "Library/Nerve/CourseSelectPlayerNrvWait.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Scene/CourseSelectPlayer.hpp"

void CourseSelectPlayerNrvWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f frontDir;
    CourseSelectPlayer* host = (CourseSelectPlayer*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mPrevCourseIndex = host->mCourseIndex;
        al::tryStartAction(host->mActor, host->mWaitActionName);
    }
    frontDir.x = 0.0f;
    frontDir.y = 0.0f;
    frontDir.z = 1.0f;
    rp::turnToDirDegree(host->mActor, frontDir, 30.0f);
}
