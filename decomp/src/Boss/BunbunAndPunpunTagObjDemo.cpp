#include "Boss/Bunbun.hpp"
#include "Boss/BunbunAndPunpunTagObj.hpp"
#include "Boss/BunbunAndPunpunTagObjUpdateBattle.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Boss/Punpun.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Audio/BgmSituationStart.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/BunbunAndPunpunTagObjNrvBattle.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Types.hpp"

void BunbunAndPunpunTagObj::exeDemoAppear()
{
    if (al::isFirstStep(this)) {
        al::startCamera(mCamera);
        mBunbun->appearForDemo();
        mPunpun->appearForDemo();
        al::tryStartAction(mBunbun, "DemoAppearTag");
        mPunpun->startActionWithBoomerang("DemoAppearTag", NULL, true);
        al::invalidateShadow(mPunpun, "Body");
        al::validateShadow(mPunpun, "DemoBody");
    }
    if (!al::isActionEnd(mBunbun) || !al::isActionEnd(mPunpun)) {
        if (!mBunbun->isUseMiniGameBgm() || !al::isStep(this, 0xA4)) return;
        al::startSituationBgm("Punpun", 0);
        return;
    }
    al::endCamera(mCamera);
    mBunbun->startBattle();
    mPunpun->startBattle();
    al::validateShadow(mPunpun, "Body");
    al::invalidateShadow(mPunpun, "DemoBody");
    rp::endPuppet(&mPuppet);
    if (al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this))) al::onStageSwitchA(&((al::IUseStageSwitch&)*this));
    al::setNerve(this, &sBunbunAndPunpunTagObjNrvBattle);
}
