#include "Layout/CollectCoinBoard.hpp"

#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/CollectCoinBoardNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

CollectCoinBoard::CollectCoinBoard(s32 collectCoinNum, const sead::Vector3f& targetTrans, const al::LayoutInitInfo& info)
    : al::LayoutActor("\203\122\201\133\203\130\203\132\203\214\203\116\203\147\203\122\203\214\203\116\203\147\203\122\203\103\203\223\212\305\224\302" /* コースセレクトコレクトコイン看板 */)
{
    f32 y = targetTrans.y;
    f32 z = targetTrans.z;
    mTargetTrans.x = targetTrans.x;
    mTargetTrans.y = y;
    mTargetTrans.z = z;
    al::initLayoutActor(this, info, "CounterLock", NULL);
    setCollectCoinNumText(this, "TxtCoin", collectCoinNum);
    initNerve(&sCollectCoinBoardNrvWait, 0);
    al::LayoutActor::appear();
}
