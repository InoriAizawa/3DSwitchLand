#include "Item/ItemStockDirector.hpp"
#include "Library/Nerve/ItemStockDirectorNrvStockEnd.hpp"
#include "Library/Nerve/ItemStockDirectorNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

ItemStockDirector::ItemStockDirector()
{
    mButton = NULL;
    mCoinCharger = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mStockTrans.x = sead::Vector3f::zero.x;
    mStockTrans.y = y;
    mConfirmWindow = NULL;
    mStockTrans.z = z;
    mWipeUpper = NULL;
    mPuppet = NULL;
    initNerve(&sItemStockDirectorNrvWait, 0);
}
