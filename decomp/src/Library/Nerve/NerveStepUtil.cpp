#include "Library/Nerve/NerveStepUtil.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Nerve/NerveJumpRate.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveSmoothValue.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Types.hpp"

bool al::isIntervalStep(al::IUseNerve* user, s32 interval)
{
    al::NerveKeeper* nerveKeeper = user->getNerveKeeper();
    return nerveKeeper->mStep % interval == 0 ? 1 : 0;
}

f32 al::calcNerveSmoothValue(al::IUseNerve* user, s32 stepNum, f32 start, f32 end)
{
    return al::lerpValue(al::calcSmoothRate(al::calcNerveRate(user, stepNum)), start, end);
}

void al::startHitReactionAppear(al::LiveActor* actor)
{
    al::startHitReaction(actor, "\217\157\214\273" /* 出現 */);
}

f32 al::calcNerveEaseValue(al::IUseNerve* user, s32 stepMax, f32 start, f32 end)
{
    return al::lerpValue(al::easeByRate(al::calcNerveRate(user, stepMax)), start, end);
}

void al::onStageSwitchA(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_A);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    al::StageSwitchAccesser* stageSwitchAccesser3 = stageSwitchAccesser;
    if (stageSwitchAccesser3) al::onStageSwitch(stageSwitchAccesser3);
}

bool al::isValidAudioKeeper(al::IUseAudioKeeper* user)
{
    al::AudioKeeper* audioKeeper = user->getAudioKeeper();
    return audioKeeper->mIsValid;
}
