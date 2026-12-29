#include "Layout/SpotlightParts.hpp"

#include "Camera/SceneCameraUtil.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/Spotlight.hpp"
#include "Layout/WipeRing.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Clipping/ViewFrustum.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/SpotlightNrvAppear.hpp"
#include "Library/Nerve/SpotlightNrvEnd.hpp"
#include "Library/Nerve/SpotlightNrvHide.hpp"
#include "Library/Nerve/SpotlightNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/Layout.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Sead/PerspectiveProjection.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerWallActionCheck.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

void al::setLayoutScale(al::LayoutActor* actor, const sead::Vector2f& scale)
{
    nw::lyt::Pane* rootPane = actor->mLayoutKeeper->mLayout->mRootPane;
    if (*data_003F3620 != 0) {
        const char* p = sEmptyString.cstr();
        rootPane = rootPane->findPaneByName(p, true);
    }
    rootPane->mScale = scale;
    rootPane->mFlags &= 0xCF;
}

void Spotlight::updatePos(bool isInterpolate)
{
    s32 b50[12];
    sead::Vector3f* vector3f = &rp::getPlayerTrans();
    field<f32>(b50, 0x0) = 0.0f;
    field<f32>(b50, 0x4) = 100.0f;
    field<f32>(b50, 0x8) = 0.0f;
    ((sead::Vector3f*)((s32)b50 + 32))->setAdd(*vector3f, *(sead::Vector3f*)b50);
    f32 x5 = field<f32>(b50, 0x20);
    f32 y = field<f32>(b50, 0x24);
    f32 x6 = field<f32>(b50, 0x28);
    bool v = rp::isPlayerOnGround();
    if (!v && !rp::isPatapataWingWarping() && !rp::isPlayerWallSlide()) y = mPlayerPos.y;
    mPlayerPos.x = x5;
    mPlayerPos.y = al::lerpValue(isInterpolate ? 0.1f : 1.0f, mPlayerPos.y, y);
    mPlayerPos.z = x6;
    al::calcLayoutPosFromWorldPos((sead::Vector2f*)((s32)b50 + 0x18), mPlayerPos);
    copy<2>(b50, (void*)((s32)b50 + 0x18));
    field<f32>(b50, 0x8) = 0.0f;
    al::setLayoutTrans(this, *(sead::Vector3f*)b50);
    al::setLayoutScale(this, mScale);
}

void al::setLayoutScale(al::LayoutActor* actor, f32 scale)
{
    sead::Vector2f vector;
    vector.x = scale;
    vector.y = scale;
    al::setLayoutScale(actor, vector);
}

void al::calcLayoutPosFromWorldPos(sead::Vector2f* out, const sead::Vector3f& worldPos)
{
    sead::Viewport* viewport = &al::getApplication()->mUpperViewport;
    sead::PerspectiveProjection* perspectiveProjection = al::getSceneProjection();
    al::getSceneLookAtCamera()->worldPosToScreenPos(out, worldPos, *perspectiveProjection, *viewport);
}

void Spotlight::appear()
{
    if (al::isNerve((al::LiveActor*)this, &sSpotlightNrvHide)) return;
    al::startPaneGroupAnim(this, "Spotlight", "Appear", 0);
    al::startFreezePaneGroupAnim(this, "Spotlight", "Transparency", 1, mTransparency);
    al::LayoutActor::appear();
    updatePos(false);
    if (!mIsNoAnim) {
        al::setNerve((al::LiveActor*)this, &sSpotlightNrvAppear);
        return;
    }
    al::setNerve((al::LiveActor*)this, &sSpotlightNrvWait);
}

bool Spotlight::tryEnd()
{
    if (!mIsAlive || al::isNerve((al::LiveActor*)this, &sSpotlightNrvEnd)) return false;
    al::setNerve((al::LiveActor*)this, &sSpotlightNrvEnd);
    return true;
}

void Spotlight::startAppear()
{
    al::setNerve((al::LiveActor*)this, &sSpotlightNrvAppear);
}

void Spotlight::setScalePercent(f32 percent)
{
    mScale = percent * 0.01f * 3.0f;
}

void Spotlight::hide()
{
    al::setNerve((al::LiveActor*)this, &sSpotlightNrvHide);
    kill();
}

Spotlight::Spotlight(const char* name, const al::LayoutInitInfo& info)
    : al::LayoutActor(name)
{
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mPlayerPos.x = sead::Vector3f::zero.x;
    mPlayerPos.y = y;
    mPlayerPos.z = z;
    mScale = 3.0f;
    mTransparency = 1.0f;
    mIsNoAnim = false;
    initNerve(&sSpotlightNrvWait, 0);
    al::initLayoutActor(this, info, "GameSpotlight", NULL);
    al::createPaneGroup(this, "Spotlight", 2);
}

void SpotlightNrvEnd::execute(al::NerveKeeper* a1)
{
    Spotlight* host = (Spotlight*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (host->mIsNoAnim) goto L15;
        al::startPaneGroupAnim(host, "Spotlight", "End", 0);
    }
    if (!al::isPaneGroupAnimEnd(host, "Spotlight", 0)) {
        host->updatePos(true);
        return;
    }
L15:;
    host->kill();
}

void SpotlightNrvWait::executeOnEnd(al::NerveKeeper* a1)
{
    al::getMainAnimator((Spotlight*)a1->mHost)->mIsPaused = false;
}

void SpotlightNrvWait::execute(al::NerveKeeper* a1)
{
    Spotlight* host = (Spotlight*)a1->mHost;
    if (al::isFirstStep(host)) al::startPaneGroupAnim(host, "Spotlight", "Wait", 0);
    host->updatePos(true);
}

void SpotlightNrvAppear::execute(al::NerveKeeper* a1)
{
    Spotlight* host = (Spotlight*)a1->mHost;
    if (al::isPaneGroupAnimEnd(host, "Spotlight", 0)) al::setNerve((al::LiveActor*)host, &sSpotlightNrvWait);
    host->updatePos(al::isFirstStep(host) ^ 1);
}

void SpotlightNrvHide::execute(al::NerveKeeper* a1)
{

}
