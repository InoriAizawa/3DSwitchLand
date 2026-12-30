#include "Library/Nerve/CourseSelectPlayerNrvDemo.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectPlayerRunDirection.hpp"

void CourseSelectPlayerNrvDemo::execute(al::NerveKeeper* a1)
{
    sead::Vector3f frontDir;
    CourseSelectPlayer* host = (CourseSelectPlayer*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, host->mDemoActionName);
    frontDir.x = 0.0f;
    frontDir.y = 0.0f;
    frontDir.z = 1.0f;
    rp::turnToDirDegree(host->mActor, frontDir, 30.0f);
    if (!al::isActionEnd(host->mActor)) return;
    al::setNerve((al::LiveActor*)host, &sCourseSelectPlayerNrvWait);
}
