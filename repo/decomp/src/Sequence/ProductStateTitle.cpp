#include "Sequence/ProductStateTitle.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/WindowConfirm.hpp"
#include "Layout/WindowConfirmSingle.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ProductStateTitleNrvLoad.hpp"
#include "Library/Nerve/ProductStateTitleNrvLoadFirst.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void ProductStateTitleNrvLoad::execute(al::NerveKeeper* a1)
{
    ((ProductStateTitle*)a1->mHost)->exeLoad();
}

void ProductStateTitleNrvLoadFirst::execute(al::NerveKeeper* a1)
{
    ((ProductStateTitle*)a1->mHost)->exeLoadFirst();
}

void ProductStateTitle::init()
{
    initNerve(&sProductStateTitleNrvLoad, 0);
}

void ProductStateTitle::appear()
{
    bool isFirst = mIsFirst;
    mIsDead = false;
    if (!isFirst) {
        al::setNerve((al::LiveActor*)this, &sProductStateTitleNrvLoad);
        return;
    }
    al::setNerve((al::LiveActor*)this, &sProductStateTitleNrvLoadFirst);
}

ProductStateTitle::ProductStateTitle(ProductSequence* a1, s32 a2, const al::LayoutInitInfo& a3)
{
    mProductSequence = a1;
    mTitleScene = NULL;
    mInitializeThread = NULL;
    mIsFirst = true;
    mIsRemoveAllFile = false;
    mStartParam = (ProductStageStartParam*)a2;
    mWindowConfirm = new WindowConfirm("\212\155\224\106\203\105\203\103\203\223\203\150\203\105" /* 確認ウインドウ */, (al::LayoutInitInfo*)&a3);
    mWindowConfirmSingle = new WindowConfirmSingle("\212\155\224\106\203\105\203\103\203\223\203\150\203\105[\203\173\203\136\203\2231\214\302]" /* 確認ウインドウ[ボタン1個] */, a3);
}
