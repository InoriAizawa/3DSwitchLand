#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppearOnSpot.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Item/ItemAppearPopUpForward.hpp"
#include "Item/ItemType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BlockStateItem.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void BlockStateItem::appearItem(bool isHipDrop)
{
    sead::Vector3f forwardTrans;
    sead::Vector3f vector4;
    sead::Vector3f aboveTrans;
    sead::Vector3f vector3;
    sead::Vector3f spotTrans;
    sead::Vector3f vector2;
    sead::Quatf quatf;
    sead::Vector3f coinOffset;
    sead::Vector3f offset;
    sead::Vector3f coinTrans;
    sead::Vector3f front;
    sead::Vector3f up;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    offset.x = 0.0f;
    offset.y = 100.0f;
    offset.z = 0.0f;
    al::calcUpDir(&up, mActor);
    al::calcFrontDir(&front, mActor);
    al::makeQuatUpFront(&quatf, up, front);
    s32 appearDir = mAppearDir;
    if (appearDir >= 1) al::rotateQuatYDirDegree(&quatf, quatf, (f32)appearDir * 90.0f);
    if (mItemType == cItemType_Coin) {
        sead::Vector3f* vector3f = &al::getTrans(mActor);
        coinOffset.x = 0.0f;
        coinOffset.y = 150.0f;
        coinOffset.z = 0.0f;
        vector.setAdd(*vector3f, coinOffset);
        coinTrans = vector;
        rp::appearItemCountUpCoin(mActor, coinTrans);
    } else if (!mIsAppearForward) {
        al::LiveActor* actor = mActor;
        if (!isHipDrop) {
            vector2.setAdd(al::getTrans(actor), offset);
            y = vector2.y;
            z = vector2.z;
            spotTrans.x = vector2.x;
            spotTrans.y = y;
            spotTrans.z = z;
            rp::appearItemOnSpot(mItemType, mActor, spotTrans, quatf);
        } else {
            vector3.setAdd(al::getTrans(actor), offset);
            f32 y2 = vector3.y;
            f32 z2 = vector3.z;
            aboveTrans.x = vector3.x;
            aboveTrans.y = y2;
            aboveTrans.z = z2;
            rp::appearItemPopUpAbove(mItemType, mActor, aboveTrans, quatf);
        }
    } else {
        vector4.setAdd(al::getTrans(mActor), offset);
        f32 y3 = vector4.y;
        f32 z3 = vector4.z;
        forwardTrans.x = vector4.x;
        forwardTrans.y = y3;
        forwardTrans.z = z3;
        rp::appearItemPopUpForward(mItemType, mActor, forwardTrans, quatf);
    }
    al::FunctorBase* appearFunctor = mAppearFunctor;
    if (appearFunctor) vcall<void>(appearFunctor, 0x0);
    const char* appearSeName = mAppearSeName;
    if (appearSeName) {
        al::IUseAudioKeeper* actor2 = (al::IUseAudioKeeper*)(void*)mActor;
        if (actor2) actor2 = (al::IUseAudioKeeper*)((u8*)actor2 + 0x8);
        al::startSeByName(actor2, appearSeName);
    }
}
