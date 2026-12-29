#include "MapObj/PoleGoalExePoleWait.hpp"

#include "Item/CoinCharger.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PoleGoalNrvFall.hpp"
#include "MapObj/MarioFlag.hpp"
#include "MapObj/PoleGoal.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void PoleGoal::exePoleWait()
{
    sead::Vector3f coinTrans;
    if (al::isFirstStep(this)) {
        al::startCamera(mDemoCamera);
        sead::Vector3f* trans = &al::getTrans(this);
        mMarioFlag->appearAtGoal(*trans, mGrabHeight, 20.0f);
    }
    if (al::isStep(this, 8)) {
        sead::Vector3f* curTrans = &al::getTrans(this);
        f32 grabHeight = mGrabHeight;
        f32 transX = curTrans->x;
        f32 grabRate = grabHeight - curTrans->y;
        f32 transZ = curTrans->z;
        s32 coinNum = 0;
        if (!mIsTop) {
            if (grabRate < 120.0f) {
                coinNum = 1;
            } else if (grabRate < 240.0f) {
                coinNum = 2;
            } else if (grabRate < 300.0f) {
                coinNum = 4;
            } else if (grabRate < 360.0f) {
                coinNum = 8;
            } else if (grabRate < 660.0f) {
                coinNum = 0xA;
            }
        }
        coinTrans.x = transX;
        coinTrans.y = grabHeight - 50.0f;
        coinTrans.z = transZ;
        mCoinCharger->start(coinTrans, coinNum, false);
    }
    if (al::isGreaterEqualStep(this, 8)) mCoinCharger->updateNerve();
    if (mIsBgmSMB && al::isStep(this, mFallWaitTime - 0xA)) startBgm("\203\116\203\212\203\101\201\133SMB" /* クリアーSMB */);
    if (!al::isGreaterStep(this, mFallWaitTime)) return;
    al::setNerve(this, &sPoleGoalNrvFall);
}
