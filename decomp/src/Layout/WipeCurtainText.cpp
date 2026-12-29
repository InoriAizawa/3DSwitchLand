#include "Item/ItemAppear.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/PaneCollectCoin.hpp"
#include "Layout/WipeCurtain.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WipeCurtainNrvClose.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void WipeCurtain::setPlayerLeftNum(s32 num)
{
    setPlayerLeftText(this, "TxtMario", num, -1);
}

void WipeCurtain::setCollectCoinText(ProductStageStartParam* startParam)
{
    s32 b10[2];
    CourseId::fromStartParam((CourseId*)b10, startParam);
    if (((CourseId*)b10)->isChampionship()) {
        al::hidePane(this, "TxtCoin");
        return;
    }
    al::showPane(this, "TxtCoin");
    rp::setPaneCollectCoin(this, "TxtCoin", ((CourseId*)b10)->calcSerialIndex());
}

void WipeCurtain::startClose()
{
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sWipeCurtainNrvClose);
}
