#include "Enemy/HitSensor.hpp"
#include "Library/Area/SwitchOnAreaGroupUpdate.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Effect/EffectIsEmitting.hpp"
#include "Library/Effect/EffectKeeperEmit.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorTurnVec.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModelParts.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "MapObj/CoinBox.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/PropellerBlockPropeller.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerBoomerangCheck.hpp"
#include "Player/PlayerPropellerBlockRemove.hpp"
#include "Player/PlayerSensorMini.hpp"
#include "Player/PlayerSensorModel.hpp"
#include "Player/PlayerSensorState.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"
#include "Util/PadHoldUtil.hpp"

void PropellerBlock::exeAttach()
{
    al::IUseEffectKeeper* propeller4;
    const char* effectName;
    if (al::isFirstStep(this)) {
        mIsMiniWait = false;
        mPropeller->mIsFollowJointUp = true;
        if (!rp::isPlayerMini(mPlayerSensor)) {
            startActionWithPropeller("Attach");
        } else {
            startActionWithPropeller("AttachMini");
        }
        al::validateShadow(this, "Body");
        al::invalidateShadow(this, "Wait");
    }
    if (al::isActionEnd(this)) {
        if (!rp::isPlayerMini(mPlayerSensor)) {
            startActionWithPropeller("Wait");
        } else {
            startActionWithPropeller("WaitMini");
            mIsMiniWait = true;
        }
    }
    if (mIsMiniWait && !rp::isPlayerMini(mPlayerSensor)) {
        startActionWithPropeller("Wait");
        mIsMiniWait = false;
    }
    if (!rp::isPlayerHideModel(mPlayerSensor)) {
        al::showModelIfHide(this);
        al::showModelIfHide(mPropeller);
    } else {
        al::hideModelIfShow(this);
        al::hideModelIfShow(mPropeller);
    }
    if (!rp::isPlayerHideSilhouette(mPlayerSensor)) {
        al::showSilhouetteModel(this);
    } else {
        al::hideSilhouetteModel(this);
    }
    bool isDamaged = rp::isPlayerDamaged(mPlayerSensor);
    al::HitSensor* playerSensor = mPlayerSensor;
    if (isDamaged) {
        rp::removePropellerBlock(playerSensor, false, false);
        return;
    }
    if (!rp::isPlayerSensorOnGround(playerSensor)) {
        al::setShadowSizeRate(this, "Body", sPropellerBlockShadowRateInAir);
    } else {
        al::setShadowSizeRate(this, "Body", sPropellerBlockShadowRateOnGround);
    }
    if (!rp::isPlayerPropellerRise(mPlayerSensor)) {
        bool isGlide = rp::isPlayerPropellerGlide(mPlayerSensor);
        al::IUseEffectKeeper* propeller = (al::IUseEffectKeeper*)(void*)mPropeller;
        if (isGlide) {
            if (propeller) propeller = (al::IUseEffectKeeper*)((u8*)propeller + 0x4);
            if (al::isEffectEmitting(propeller, "Rise")) {
                al::IUseEffectKeeper* propeller5 = (al::IUseEffectKeeper*)(void*)mPropeller;
                if (propeller5) propeller5 = (al::IUseEffectKeeper*)((u8*)propeller5 + 0x4);
                al::deleteEffect(propeller5, "Rise");
            }
            al::IUseEffectKeeper* propeller6 = (al::IUseEffectKeeper*)(void*)mPropeller;
            if (propeller6) propeller6 = (al::IUseEffectKeeper*)((u8*)propeller6 + 0x4);
            if (al::isEffectEmitting(propeller6, "Glide")) goto LCE;
            al::IUseEffectKeeper* propeller7 = (al::IUseEffectKeeper*)(void*)mPropeller;
            if (propeller7) propeller7 = (al::IUseEffectKeeper*)((u8*)propeller7 + 0x4);
            al::emitEffect(propeller7, "Glide", NULL);
            goto LCE;
        }
        if (propeller) propeller = (al::IUseEffectKeeper*)((u8*)propeller + 0x4);
        if (al::isEffectEmitting(propeller, "Rise")) {
            al::IUseEffectKeeper* propeller2 = (al::IUseEffectKeeper*)(void*)mPropeller;
            if (propeller2) propeller2 = (al::IUseEffectKeeper*)((u8*)propeller2 + 0x4);
            al::deleteEffect(propeller2, "Rise");
        }
        al::IUseEffectKeeper* propeller3 = (al::IUseEffectKeeper*)(void*)mPropeller;
        if (propeller3) propeller3 = (al::IUseEffectKeeper*)((u8*)propeller3 + 0x4);
        if (!al::isEffectEmitting(propeller3, "Glide")) goto LCE;
        propeller4 = (al::IUseEffectKeeper*)(void*)mPropeller;
        effectName = "Glide";
        if (propeller4) propeller4 = (al::IUseEffectKeeper*)((u8*)propeller4 + 0x4);
    } else {
        al::IUseEffectKeeper* propeller8 = (al::IUseEffectKeeper*)(void*)mPropeller;
        if (propeller8) propeller8 = (al::IUseEffectKeeper*)((u8*)propeller8 + 0x4);
        if (!al::isEffectEmitting(propeller8, "Rise")) {
            al::IUseEffectKeeper* propeller9 = (al::IUseEffectKeeper*)(void*)mPropeller;
            if (propeller9) propeller9 = (al::IUseEffectKeeper*)((u8*)propeller9 + 0x4);
            al::emitEffect(propeller9, "Rise", NULL);
        }
        al::IUseEffectKeeper* propeller10 = (al::IUseEffectKeeper*)(void*)mPropeller;
        if (propeller10) propeller10 = (al::IUseEffectKeeper*)((u8*)propeller10 + 0x4);
        if (!al::isEffectEmitting(propeller10, "Glide")) goto LCE;
        propeller4 = (al::IUseEffectKeeper*)(void*)mPropeller;
        effectName = "Glide";
        if (propeller4) propeller4 = (al::IUseEffectKeeper*)((u8*)propeller4 + 0x4);
    }
    al::deleteEffect(propeller4, effectName);
LCE:;
    f32 rotateRate = mRotateRate;
    f32 volume = rotateRate * 0.09090909f - 0.3f;
    if (volume < 0.05f) {
        volume = 0.05f;
    } else if (volume > 1.2f) {
        volume = 1.2f;
    }
    f32 pitch = rotateRate * 0.23255813f;
    f32 playVolume = volume;
    if (pitch < 0.05f) {
        pitch = 0.05f;
    } else if (pitch > 4.2f) {
        pitch = 4.2f;
    }
    if (rp::isPadHoldJump(0) && !rp::isPlayerSensorOnGround(mPlayerSensor)) {
        pitch += 0.3f;
        playVolume *= 1.7f;
        al::holdSeByNameWithVolumePitch(&((al::IUseAudioKeeper&)*this), "SeOjLvPropellerBlockRotateHold", playVolume, pitch * 0.5f);
    }
    if (playVolume > 0.1f) al::holdSeByNameWithVolumePitch(&((al::IUseAudioKeeper&)*this), "SeOjLvPropellerBlockRotate", playVolume, pitch);
    al::updatePoseMtx(this, al::getJointMtxPtr(rp::getPlayerCurrentModel(mPlayerSensor), "JointRoot"));
}
