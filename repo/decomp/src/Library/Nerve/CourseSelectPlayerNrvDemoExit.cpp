#include "Library/Nerve/CourseSelectPlayerNrvDemoExit.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Scene/CourseSelectPlayer.hpp"

void CourseSelectPlayerNrvDemoExit::execute(al::NerveKeeper* a1)
{
    sead::Vector3f frontDir;
    CourseSelectPlayer* host = (CourseSelectPlayer*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, host->mDemoActionName);
    frontDir.x = 0.0f;
    frontDir.y = 0.0f;
    frontDir.z = 1.0f;
    rp::turnToDirDegree(host->mActor, frontDir, 30.0f);
}
