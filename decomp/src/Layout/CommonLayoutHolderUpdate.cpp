#include "Boss/KoopaMovePointSearch.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Layout/ChangeCover.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/GameCannonScope.hpp"
#include "Layout/Guide3D.hpp"
#include "Layout/Spotlight.hpp"
#include "Layout/WindowMessage.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Camera/CameraSwitcherEnd.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/ActorVelocityLimit.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/Scene.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

void CommonLayoutHolder::updateAreas()
{
    s32 v10;
    if (mSpotLight) {
        if (!al::isInAreaObj("SpotLightArea", rp::getPlayerTrans())) {
            mSpotLight->tryEnd();
        } else {
            al::AreaObj* areaObj = al::findAreaObj("SpotLightArea", rp::getPlayerTrans());
            Spotlight* spotLight = mSpotLight;
            s32 v5 = al::getAreaObjArg0(areaObj);
            if (v5 > 0) spotLight->setScalePercent((f32)v5);
            Spotlight* spotLight2 = mSpotLight;
            s32 v7 = al::getAreaObjArg1(areaObj);
            if (v7 >= 0) spotLight2->setTransparency(v7);
            Spotlight* spotLight3 = mSpotLight;
            if (al::getAreaObjArg2(areaObj) != -1) {
                v10 = 1;
            } else {
                v10 = 0;
            }
            spotLight3->mIsNoAnim = v10;
            if (rp::isPlayerOnGround() || rp::isPatapataWingWarping()) rp::tryAppear(mSpotLight);
        }
    }
    if (mChangeCover) {
        if (!al::isInAreaObj("ChangeCoverArea", rp::getPlayerTrans())) {
            mChangeCover->tryEnd();
        } else {
            ChangeCover* changeCover = mChangeCover;
            s32 v19 = al::getAreaObjArg0(al::findAreaObj("ChangeCoverArea", rp::getPlayerTrans()));
            if (v19 > 0) changeCover->setScalePercent((f32)v19);
            rp::tryAppear(mChangeCover);
        }
    }
    if (mGuide3D) {
        if (!mIsUseGuide3D || !al::isInAreaObj("Guide3DArea", rp::getPlayerTrans())) {
            mGuide3D->tryEnd();
        } else {
            rp::tryAppear(mGuide3D);
        }
    }
    if (mMessageWindow) {
        al::AreaObj* areaObj2 = al::findAreaObj("MessageArea", rp::getPlayerTrans());
        if (areaObj2 && areaObj2->mIsValid) {
            WindowMessage* messageWindow = mMessageWindow;
            if (!messageWindow->mIsAlive) {
                messageWindow->startMessage((const char*)field<s32>(areaObj2, 0x4C), (const char*)field<s32>(areaObj2, 0x50), true);
                areaObj2->mIsValid = false;
            }
        }
    }
}

// Takes the spotlight, the cannon's scope and the white fades away when the course starts again after a miss.
static void killWithEffect(al::LayoutActor* layout)
{
    if (layout->getEffectKeeper()) al::tryKillEmitterAndParticleAll(layout);
    rp::tryKill(layout);
}

void CommonLayoutHolder::killLayouts()
{
    if (mSpotLight) killWithEffect(mSpotLight);
    if (mCannonScope) killWithEffect(mCannonScope);
    if (mChangeCover) killWithEffect(mChangeCover);
    if (mGuide3D) killWithEffect(mGuide3D);
}
