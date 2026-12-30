#include "Layout/WipeBook.hpp"

#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WipeBookNrvHide.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

WipeBook::WipeBook(const char* name, const al::LayoutInitInfo& info)
{
    mUpperLayout = NULL;
    mLowerLayout = NULL;
    mAudioKeeper = NULL;
    al::LayoutActor* upper = new al::LayoutActor("\203\165\203\142\203\116\203\217\203\103\203\166[\217\343\211\346\226\312]" /* ブックワイプ[上画面] */);
    mUpperLayout = upper;
    al::initLayoutActor(upper, info, "WipeBook", NULL);
    al::LayoutActor* upperLayout = mUpperLayout;
    upperLayout->kill();
    al::LayoutActor* lower = new al::LayoutActor("\203\165\203\142\203\116\203\217\203\103\203\166[\211\272\211\346\226\312]" /* ブックワイプ[下画面] */);
    mLowerLayout = lower;
    al::initLayoutActor(lower, info, "WipeBookD", NULL);
    al::LayoutActor* lowerLayout = mLowerLayout;
    lowerLayout->kill();
    mAudioKeeper = al::createAudioKeeper("ProductStateStage", 4);
    initNerve(&sWipeBookNrvHide, 0);
}
