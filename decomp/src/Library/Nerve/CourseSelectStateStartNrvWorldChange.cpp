#include "Library/Nerve/CourseSelectStateStartNrvWorldChange.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvRunFromWorld.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Math/Vector.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Types.hpp"

// Puts the player next to the first or the last course, outside of the world, and lets the player run in from there.
void CourseSelectPlayer::startRunFromWorld(bool isFromRight)
{
    sead::Vector3f rightTrans;
    sead::Vector3f leftTrans;
    s32 courseIndex = mCourseIndex;
    s32 courseInterval = mCourseInterval;
    if (!isFromRight) {
        leftTrans.x = (f32)((courseIndex - 1) * courseInterval);
        leftTrans.y = 0.0f;
        leftTrans.z = 0.0f;
        al::setTrans(mActor, leftTrans);
    } else {
        rightTrans.x = (f32)((courseIndex + 1) * courseInterval);
        rightTrans.y = 0.0f;
        rightTrans.z = 0.0f;
        al::setTrans(mActor, rightTrans);
    }
    mRunStep = 0;
    al::setNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvRunFromWorld);
}

void CourseSelectStateStartNrvWorldChange::execute(al::NerveKeeper* a1)
{
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    ProductStageStartParam* startParam = host->mStartParam;
    s32 worldDirection = startParam->getCourseIndex();
    s32 serialIndex = host->mStartParam->calcSerialIndex();
    CourseSelectScene* scene = host->mScene;
    CourseSelectPlayer* player = scene->mPlayer;
    CourseSelectLayout* layout = scene->mLayout;
    bool v3 = al::isFirstStep((al::IUseNerve*)host);
    if (v3) {
        player->show();
        player->startRunFromWorld(worldDirection > 0 ? 1 : 0);
        layout->mSerialIndex = serialIndex;
        layout->resetFrame();
        al::holdSeVolume("\203\122\201\133\203\130\203\132\203\214\203\116\203\147\203\164\203\106\201\133\203\150" /* コースセレクトフェード */, 0, 0xA, 1);
    }
    bool v13 = player->isWait();
    if (!v13) return;
    host->kill();
}
