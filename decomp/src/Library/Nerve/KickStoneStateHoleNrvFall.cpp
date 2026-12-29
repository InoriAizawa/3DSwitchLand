#include "Library/Nerve/KickStoneStateHoleNrvFall.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/NerveEaseIn.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveSmoothValue.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BlockStateItem.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/KickStoneStateHole.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

void BlockStateItem::appearCoinCountUp()
{
    sead::Vector3f offset;
    sead::Vector3f coinTrans;
    sead::Vector3f vector;
    sead::Vector3f* vector3f = &al::getTrans(mActor);
    offset.x = 0.0f;
    offset.y = 150.0f;
    offset.z = 0.0f;
    vector.setAdd(*vector3f, offset);
    coinTrans = vector;
    rp::appearCountUpCoin(mActor, coinTrans);
    al::FunctorBase* appearFunctor = mAppearFunctor;
    if (appearFunctor) vcall<void>(appearFunctor, 0x0);
}

void KickStoneStateHoleNrvFall::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f moveOffset2;
    sead::Vector3f moment;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f moveOffset;
    sead::Vector3f sideOffset;
    sead::Vector3f diff;
    sead::Vector3f moveDiff;
    sead::Vector3f prevTrans;
    sead::Vector3f vector;
    KickStoneStateHole* host = (KickStoneStateHole*)a1->mHost;
    prevTrans = host->mTrans;
    vector.setSub(host->mStartTrans, host->mHoleTrans);
    f32 x5 = vector.x;
    f32 y = vector.y;
    f32 z = vector.z;
    diff.x = x5;
    diff.y = y;
    diff.z = z;
    f32 fallDistance = x5 * host->mHoleUp.x + y * host->mHoleUp.y + z * host->mHoleUp.z;
    vector4.setMul(host->mHoleUp, fallDistance);
    vector3 = vector4;
    vector5.setSub(diff, vector3);
    f32 x14 = vector5.x;
    f32 y2 = vector5.y;
    f32 z2 = vector5.z;
    sideOffset.x = x14;
    sideOffset.y = y2;
    sideOffset.z = z2;
    s32 sideTime = toInt(al::normalize(__builtin_sqrtf(x14 * x14 + y2 * y2 + z2 * z2) / host->mHoleRadius, -0.2f, 1.0f) * 16.0f);
    s32 fallStartStep = (s32)(sideTime + ((u32)sideTime >> 0x1F)) >> 1;
    s32 fallEndStep = toInt((f32)fallStartStep + 12.0f);
    f32 sideRate = al::calcNerveSmoothValue((al::IUseNerve*)host, sideTime, 1.0f, 0.0f);
    vector6.setMul(host->mHoleUp, al::calcNerveEaseInValue((al::IUseNerve*)host, fallStartStep, fallEndStep, fallDistance, -host->mHoleDepth));
    moveOffset = vector6;
    vector7.setAdd(host->mHoleTrans, moveOffset);
    f32 x31 = vector7.x;
    f32 y3 = vector7.y;
    f32 z3 = vector7.z;
    vector3.x = x31;
    vector3.y = y3;
    vector3.z = z3;
    host->mTrans.x = x31;
    host->mTrans.y = y3;
    host->mTrans.z = z3;
    vector8.setMul(sideOffset, sideRate);
    moveOffset2 = vector8;
    host->mTrans.setAdd(host->mTrans, moveOffset2);
    al::setTrans(host->mKickStone, host->mTrans);
    moment = *&sead::Vector3f::zero;
    vector9.setSub(host->mTrans, prevTrans);
    moveDiff = vector9;
    al::calcMomentRollBall(&moment, moveDiff, host->mHoleUp, host->mRadius);
    sead::Quatf* quatf = al::getQuatPtr(host->mKickStone);
    al::rotateQuatMoment(quatf, *quatf, moment);
    if (al::isGreaterEqualStep((al::IUseNerve*)host, toInt((f32)fallEndStep + 40.0f))) host->kill();
}

f32 al::calcNerveEaseInValue(al::IUseNerve* user, s32 startStep, s32 endStep, f32 start, f32 end)
{
    return al::lerpValue(al::easeIn(al::calcNerveRate(user, startStep, endStep)), start, end);
}
