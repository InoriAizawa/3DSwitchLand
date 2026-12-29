#include "Sequence/ProductStateStageLoad.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Layout/WipeCurtain.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvPlay.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "MapObj/RestartObj.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/PlaySessionBegin.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateStage.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Sequence/ProductStateTitleNrvTitle.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void ProductStateStage::exeLoad()
{
    s32 loadFrame;
    s32 isKoopaStage;
    bool v = al::isFirstStep((al::IUseNerve*)this);
    if (v) {
        mWipeCurtain->setWorldText(mStartParam);
        mWipeCurtain->setCollectCoinText(mStartParam);
        s32 leftNum = rp::getCurrentPlayerLeftNum();
        mWipeCurtain->setPlayerLeftNum(leftNum);
        s32 bestTime = rp::getCurrentBestTime(mStartParam->calcSerialIndex());
        mWipeCurtain->setBestTime(bestTime);
        mWipeCurtain->startClose();
        mWipeCurtainLower->startClose(-1);
        s32 serialIndex = mStartParam->calcSerialIndex();
        ProductStageStartParam* startParam = mStartParam;
        rp::beginPlaySession(startParam->getStageName(), serialIndex);
        startSceneInit(mStartParam);
        al::startSeVolume("\203\130\203\145\201\133\203\127\212\112\216\156\203\112\201\133\203\145\203\223" /* ステージ開始カーテン */, 0);
    }
    ProductStageStartParam* startParam2 = mStartParam;
    bool v28 = al::isEqualString(startParam2->getStageName(), "KoopaThirdStage");
    if (!v28) {
        ProductStageStartParam* startParam3 = mStartParam;
        bool v30 = al::isEqualString(startParam3->getStageName(), "KoopaFirstStage");
        if (!v30) {
            ProductStageStartParam* startParam4 = mStartParam;
            bool v32 = al::isEqualString(startParam4->getStageName(), "KoopaSecondStage");
            if (!v32) {
                ProductStageStartParam* startParam5 = mStartParam;
                bool v34 = al::isEqualString(startParam5->getStageName(), "KoopaLavaTruckStage");
                if (!v34) {
                    isKoopaStage = 0;
                    goto L50;
                }
            }
        }
    }
    isKoopaStage = 1;
L50:;
    bool v37 = al::isStep((al::IUseNerve*)this, 0x24);
    if (v37) {
        if (isKoopaStage == 0) {
            ProductStageStartParam* startParam6 = mStartParam;
            bool v39 = al::isEqualString(startParam6->getStageName(), "ChampionshipSpStage");
            if (!v39) {
                bool v41 = rp::isPlayerLuigi();
                if (!v41) {
                    mAudioKeeper->startSeByName("SeSyCourseStartWipeVoiceMario", 0);
                } else {
                    mAudioKeeper->startSeByName("SeSyCourseStartWipeVoiceLuigi", 0);
                }
            } else {
                bool v45 = rp::isPlayerLuigi();
                if (!v45) {
                    mAudioKeeper->startSeByName("SeSyCourseStartWipeVoiceMarioSpecial", 0);
                } else {
                    mAudioKeeper->startSeByName("SeSyCourseStartWipeVoiceLuigiSpecial", 0);
                }
            }
            loadFrame = 0x50;
            goto L63;
        }
        mAudioKeeper->startSeByName("SeSyStageStartKoopaLaugh", 0);
    }
    loadFrame = isKoopaStage != 0 ? 0x69 : 0x50;
L63:;
    bool isLoadDone = mInitializeThread->tryWaitDone();
    if (!isLoadDone || !al::isGreaterStep((al::IUseNerve*)this, loadFrame)) return;
    mInitializeThread = NULL;
    rp::endDrawCapturedScreen(mProductSequence);
    al::setNerve((al::LiveActor*)this, &sProductStateStageNrvPlay);
}
