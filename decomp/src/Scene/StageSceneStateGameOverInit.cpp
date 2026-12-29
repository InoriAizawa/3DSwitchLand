#include "Scene/StageSceneStateGameOverInit.hpp"

#include "Layout/GameOverMenu.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageSceneStateGameOverNrvStandBy.hpp"
#include "Raw.hpp"
#include "Scene/StageSceneStateGameOver.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void StageSceneStateGameOver::init(const al::ActorInitInfo& info)
{
    mHeader = new al::SimpleLayoutAppearWaitEnd("\203\121\201\133\203\200\203\111\201\133\203\157\201\133\214\251\217\157\202\265" /* ゲームオーバー見出し */, "HeadGameOver", *info.mLayoutInitInfo, NULL);
    mBottomPicture = new al::SimpleLayoutAppearWaitEnd("\203\121\201\133\203\200\203\111\201\133\203\157\201\133\211\272\211\346\226\312\224\167\214\151" /* ゲームオーバー下画面背景 */, "GameOverMenuBG", *info.mLayoutInitInfo, NULL);
    GameOverMenu* p5 = new GameOverMenu(*info.mLayoutInitInfo);
    s32 v6 = unk10;
    mMenu = p5;
    if (v6 != 0 && vcall<s32>(v6, 0x1C, v6) == 0) mMenu->mIsTitleDisabled = true;
    mDemoObjHolder = rp::createDemoSceneObjHolder("DemoGameOverStage", info, 0, NULL, false);
    initNerve(&sStageSceneStateGameOverNrvStandBy, 0);
}
