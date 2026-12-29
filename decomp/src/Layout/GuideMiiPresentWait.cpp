#include "Layout/GuideMiiPresentWait.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Layout/BalloonMiiIconParts.hpp"
#include "Layout/GuideMiiPresent.hpp"
#include "Layout/PaneCollectCoin.hpp"
#include "Layout/PaneMiiPicture.hpp"
#include "Layout/SpotlightParts.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Collision/CollidedWallUtil.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/PaneMessage.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/StaticInitializersCecBox.hpp"
#include "Types.hpp"

void GuideMiiPresent::exeWait()
{
    s32 b70[22];
    f32 nextShowRate;
    F3 q1;
    if (al::isFirstStep(this)) {
        al::startFreezeLayoutAnim(this, "Fade", 0.0f);
        field<s32>(b70, 0x0) = (s32)(s32)0xFF00FF00;
        rp::setPaneMiiPicture(this, "PicMii", "ShaMii", (cfl::StoreData*)mMiiData, field<s32>(b70, 0x0));
    }
    copy<2>((void*)((s32)b70 + 0x18), (void*)&sead::Vector2f::zero);
    al::calcLayoutPosFromWorldPos((sead::Vector2f*)((s32)b70 + 0x18), mTargetTrans);
    copy<2>((void*)((s32)b70 + 32), (void*)((s32)b70 + 0x18));
    field<f32>(b70, 0x28) = 0.0f;
    ((sead::Vector3f*)b70)->setAdd(*(sead::Vector3f*)((s32)b70 + 32), mOffset);
    copy<3>((void*)((s32)b70 + 0x2C), b70);
    al::setRootPaneTrans(this, *(sead::Vector3f*)((s32)b70 + 0x2C));
    if (rp::isView3DBack()) {
        q1 = getRootPaneTrans();
        f32 rootPaneTrans3 = q1.v[0];
        f32 rootPaneTrans4 = q1.v[1];
        f32 rootPaneTrans5 = q1.v[2];
        field<f32>(b70, 0x0) = rootPaneTrans3;
        field<f32>(b70, 0x4) = rootPaneTrans4;
        field<f32>(b70, 0x8) = rootPaneTrans5;
        ((sead::Vector3f*)((s32)b70 + 0x4C))->setAdd(*(sead::Vector3f*)b70, sGuideMiiPresentBackOffset);
        copy<3>((void*)((s32)b70 + 64), (void*)((s32)b70 + 0x4C));
        al::setRootPaneTrans(this, *(sead::Vector3f*)((s32)b70 + 64));
    }
    copy<2>((void*)((s32)b70 + 0x38), (void*)&sead::Vector2f::zero);
    rp::calcPlayerMiddleLayoutPos((sead::Vector2f*)((s32)b70 + 0x38));
    bool isInHideArea = al::isInPane(this, "HideArea", *(sead::Vector2f*)((s32)b70 + 0x38));
    f32 showRate = mShowRate;
    if (!isInHideArea) {
        nextShowRate = showRate + 0.1f;
        mShowRate = nextShowRate;
        if (nextShowRate > 1.0f) nextShowRate = 1.0f;
    } else {
        nextShowRate = showRate - 0.1f;
        mShowRate = nextShowRate;
        if (!(nextShowRate > 0.0f)) nextShowRate = 0.0f;
    }
    mShowRate = nextShowRate;
    al::startFreezeLayoutAnim(this, "Fade", (1.0f - al::normalize(nextShowRate, 0.0f, 1.0f)) * 10.0f);
}
