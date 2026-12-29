#include "Library/Nerve/CourseSelectStateStartNrvOpening.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Layout/CourseSelectMario.hpp"
#include "Library/Layout/PaneLocalTrans.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectMarioNrvRunIn.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/GameDataFlag.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void CourseSelectLayout::startMarioRunIn()
{
    al::setNerve((al::LiveActor*)mMarioCursor, &sCourseSelectMarioNrvRunIn);
}

void CourseSelectLayout::showMario(bool isShow)
{
    sead::Vector3f vector;
    F3 q1;
    CourseSelectMario* courseSelectMario = mMarioCursor;
    q1 = al::getPaneLocalTrans(courseSelectMario, "Mario");
    f32 x = q1.v[0];
    f32 x2 = q1.v[1];
    f32 x3 = q1.v[2];
    vector.x = x;
    vector.y = x2;
    vector.z = x3;
    s32 v3 = x2 <= 900.0f ? 1 : 0;
    if (v3 != isShow) {
        vector.y = isShow ? x2 - 1000.0f : x2 + 1000.0f;
        al::setPaneLocalTrans(courseSelectMario, sead::SafeString("Mario"), vector);
    }
}

void CourseSelectStateStartNrvOpening::execute(al::NerveKeeper* a1)
{
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    CourseSelectLayout* layout = host->mScene->mLayout;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::onGameDataFlag("\203\111\201\133\203\166\203\152\203\223\203\117\216\300\215\163" /* オープニング実行 */);
        host->mScene->mPlayer->hide();
        host->mCinemaFrame->startWait();
        layout->showMario(false);
        ((DemoSceneObjHolder*)host->mStartStageMtx)->appear();
        ((DemoSceneObjHolder*)host->mStartStageMtx)->startCut(0);
    }
    if (al::isStep((al::IUseNerve*)host, 0x3C)) {
        ((DemoSceneObjHolder*)host->mStartStageMtx)->startCut(1);
        layout->mSerialIndex = 0;
        layout->startMarioRunIn();
    }
    if (!al::isGreaterStep((al::IUseNerve*)host, 0x3C) || !((DemoSceneObjHolder*)host->mStartStageMtx)->isPlayerCutEnd()) return;
    ((DemoSceneObjHolder*)host->mStartStageMtx)->end();
    host->mScene->mPlayer->show();
    host->mScene->mPlayer->startWait();
    al::setNerve((al::LiveActor*)host, &sCourseSelectStateStartNrvEnd);
}
