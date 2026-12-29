#include "Layout/CourseSelectFrameParts.hpp"

#include "Item/StockItem.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CourseSelectFrame.hpp"
#include "Layout/CourseSelectFrameCourse.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectFrameNrvEnd.hpp"
#include "Library/Nerve/NerveJumpRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/CollectCoinNum.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void CourseSelectFrame::init(const al::ActorInitInfo& info, const al::LayoutInitInfo& layoutInfo)
{
    sead::Vector3f vector;
    initNerve(&sCourseSelectFrameNrvEnd, 0);
    al::initLayoutActor(this, layoutInfo, "CourseSelectFrame", NULL);
    al::createPaneGroup(this, "CourseFrame", 1);
    al::createPaneGroup(this, "CCoinTotal", 1);
    setPlayerLeftText(this, "TxtMario", rp::getCurrentPlayerLeftNum(), -1);
    setCollectCoinNumText(this, "TxtCCoinTotal", rp::getTotalCollectCoinNum());
    StockItem v16 = rp::getStockItem();
    if (v16 != cStockItem_None) {
        mStockItem = new al::LiveActor("\203\130\203\147\203\142\203\116\203\101\203\103\203\145\203\200" /* ストックアイテム */);
        const char* p3 = rp::getStockItemModelName(v16);
        al::initChildActorWithArchiveNameNoPlacementInfo(mStockItem, info, p3, "ItemStock");
        vector.x = 0.0f;
        vector.y = -5.0f;
        vector.z = 0.0f;
        al::setRotate(mStockItem, vector);
        al::LiveActor* stockItem = mStockItem;
        stockItem->makeActorDead();
    }
    mStarNum = calcStarNum();
    al::hidePane(this, "PicMario");
    al::hidePane(this, "PicLuigi");
}

void CourseSelectFrame::kill()
{
    al::LayoutActor::kill();
    al::LiveActor* stockItem = mStockItem;
    if (!stockItem || stockItem->mFlags.mIsDead) return;
    al::LiveActor* stockItem2 = mStockItem;
    stockItem2->kill();
}

CourseSelectFrame::CourseSelectFrame(const char* name)
    : al::LayoutActor(name)
{
    mStockItem = NULL;
    mIsCourseClosed = false;
}

s32 rp::getTotalCollectCoinNum()
{
    return rp::getCollectCoinNum(getGameDataHolder()->getCurrentFile());
}
