#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateMysteryBoxNrvDestroy.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Save/MysteryBoxClear.hpp"
#include "Save/MysteryBoxMiss.hpp"
#include "Save/PlaySessionClear.hpp"
#include "Scene/StageScene.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateMysteryBox.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void ProductStateMysteryBox::exePlay()
{
    if (al::isFirstStep((al::IUseNerve*)this)) {
        StageScene* scene = mScene;
        scene->appear();
        mProductSequence->mCurrentScene = mScene;
        mAudioKeeper->startSeByName("SeSyWipeMysteryCircleOpen", 0);
    }
    StageScene* scene2 = mScene;
    scene2->movement();
    rp::requestCaptureByScene(mProductSequence, mScene);
    StageScene* scene3 = mScene;
    if (scene3->mIsAlive) return;
    mResult = NULL;
    if (!scene3->isClear()) {
        if (!mScene->isMissEnd()) {
            if (!mScene->isGameOver()) {
                if (!mScene->isGameOverEnd()) {
                    mResult = (s32*)&sProductStateMysteryBoxNrvEndGoBack;
                    rp::clearPlaySession();
                } else {
                    mResult = (s32*)&sProductStateMysteryBoxNrvEndGameOverEnd;
                    rp::saveGameOver();
                }
            } else {
                mResult = (s32*)&sProductStateMysteryBoxNrvEndGameOver;
                rp::saveGameOver();
            }
        } else {
            mResult = (s32*)&sProductStateMysteryBoxNrvEndMiss;
            rp::saveMysteryBoxMiss();
        }
    } else {
        mResult = (s32*)&sProductStateMysteryBoxNrvEndClear;
        rp::savePlaySessionFigure();
        rp::saveMysteryBoxClear();
    }
    rp::requestCaptureScreen(mProductSequence);
    al::setNerve((al::LiveActor*)this, &sProductStateMysteryBoxNrvDestroy);
}
