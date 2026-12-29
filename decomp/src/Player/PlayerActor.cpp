#include "Player/PlayerParts.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Effect/EffectObjBreathBubble.hpp"
#include "Enemy/DossunTailParts.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Layout/ButtonTouchParts.hpp"
#include "Layout/DualWipe.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Action/ActionAnimCtrlPlayingAction.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Area/AreaObjFind.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Camera/CameraLookDir.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/JMapData.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Collision/TriangleCode.hpp"
#include "Library/Controller/PadReplayInput.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/Effect/EffectObj.hpp"
#include "Library/Effect/EffectObjTypes.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitSensorDirector.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Joint/JointLookAtAppend.hpp"
#include "Library/LiveActor/ActorPlayingAnimName.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/HitSensorType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxTextureUnit.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Resource/ObjectDataByml.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Sead/Controller.hpp"
#include "Library/Sead/ControllerBase.hpp"
#include "Library/Sead/ControllerMgr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Sound/SeParts.hpp"
#include "Library/Sound/SeStartWithPitch.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Library/Sound/SoundVolumeControlHolder.hpp"
#include "Library/Sound/WaterSoundModifier.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/EffectObjWaterColumn.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/LavaGeyser.hpp"
#include "MapObj/RestartObj.hpp"
#include "MapObj/WaterFlowChecker.hpp"
#include "Math/Vector.hpp"
#include "Player/FootPrintAction.hpp"
#include "Player/FootPrintInfo.hpp"
#include "Player/FootPrintModel.hpp"
#include "Player/FootPrintTiming.hpp"
#include "Player/IPlayerThrower.hpp"
#include "Player/IUsePlayerDamage.hpp"
#include "Player/IUsePlayerGroundParts.hpp"
#include "Player/IUsePlayerHipDropLand.hpp"
#include "Player/IUsePlayerInputFrame.hpp"
#include "Player/IUsePlayerModelHide.hpp"
#include "Player/IUsePlayerSilhouetteHide.hpp"
#include "Player/IUsePlayerTailAttack.hpp"
#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerActionBind.hpp"
#include "Player/PlayerActionBindDead.hpp"
#include "Player/PlayerActionBindEndFall.hpp"
#include "Player/PlayerActionBindEndJump.hpp"
#include "Player/PlayerActionBindEndSwimStand.hpp"
#include "Player/PlayerActionBrake.hpp"
#include "Player/PlayerActionBrakeTurn.hpp"
#include "Player/PlayerActionCondition.hpp"
#include "Player/PlayerActionConditionActionCancel.hpp"
#include "Player/PlayerActionConditionActionCancelMove.hpp"
#include "Player/PlayerActionConditionActionEnd.hpp"
#include "Player/PlayerActionConditionActionEndFall.hpp"
#include "Player/PlayerActionConditionActionEndSquat.hpp"
#include "Player/PlayerActionConditionActionEndStandUp.hpp"
#include "Player/PlayerActionConditionAnimEndTypes.hpp"
#include "Player/PlayerActionConditionAttack.hpp"
#include "Player/PlayerActionConditionBindDead.hpp"
#include "Player/PlayerActionConditionBindEndFall.hpp"
#include "Player/PlayerActionConditionBindEndJump.hpp"
#include "Player/PlayerActionConditionBindEndSquat.hpp"
#include "Player/PlayerActionConditionBrake.hpp"
#include "Player/PlayerActionConditionBrakeEndInputBack.hpp"
#include "Player/PlayerActionConditionCeilingHitFrame.hpp"
#include "Player/PlayerActionConditionCountdown.hpp"
#include "Player/PlayerActionConditionDamage.hpp"
#include "Player/PlayerActionConditionDamageSmallCancel.hpp"
#include "Player/PlayerActionConditionDamageSmallEnd.hpp"
#include "Player/PlayerActionConditionDashFront.hpp"
#include "Player/PlayerActionConditionDashSquat.hpp"
#include "Player/PlayerActionConditionEnableStandUp.hpp"
#include "Player/PlayerActionConditionEnterWater.hpp"
#include "Player/PlayerActionConditionFaceWall.hpp"
#include "Player/PlayerActionConditionFall.hpp"
#include "Player/PlayerActionConditionFallFar.hpp"
#include "Player/PlayerActionConditionFigure.hpp"
#include "Player/PlayerActionConditionFlag.hpp"
#include "Player/PlayerActionConditionFloorCode.hpp"
#include "Player/PlayerActionConditionFrame.hpp"
#include "Player/PlayerActionConditionHipDrop.hpp"
#include "Player/PlayerActionConditionHipDropLandJump.hpp"
#include "Player/PlayerActionConditionHoldJump.hpp"
#include "Player/PlayerActionConditionHoldLR.hpp"
#include "Player/PlayerActionConditionHoldSquat.hpp"
#include "Player/PlayerActionConditionInDeathArea.hpp"
#include "Player/PlayerActionConditionInWater.hpp"
#include "Player/PlayerActionConditionInWaterFlow.hpp"
#include "Player/PlayerActionConditionInputFront.hpp"
#include "Player/PlayerActionConditionInputMove.hpp"
#include "Player/PlayerActionConditionInputSquat.hpp"
#include "Player/PlayerActionConditionInputTurn.hpp"
#include "Player/PlayerActionConditionJumpAtBackWall.hpp"
#include "Player/PlayerActionConditionJumpInputBack.hpp"
#include "Player/PlayerActionConditionJumpOnGround.hpp"
#include "Player/PlayerActionConditionLand.hpp"
#include "Player/PlayerActionConditionLandSquat.hpp"
#include "Player/PlayerActionConditionLastDamage.hpp"
#include "Player/PlayerActionConditionLeaveBackWall.hpp"
#include "Player/PlayerActionConditionMiniEnd.hpp"
#include "Player/PlayerActionConditionNearWaterSurface.hpp"
#include "Player/PlayerActionConditionNoWaterSurface.hpp"
#include "Player/PlayerActionConditionNot.hpp"
#include "Player/PlayerActionConditionNotNearWaterSurface.hpp"
#include "Player/PlayerActionConditionOnGround.hpp"
#include "Player/PlayerActionConditionRaccoonDogSpecial.hpp"
#include "Player/PlayerActionConditionRise.hpp"
#include "Player/PlayerActionConditionSlowerThan.hpp"
#include "Player/PlayerActionConditionSquatAtSpeed.hpp"
#include "Player/PlayerActionConditionSquatJumpCharged.hpp"
#include "Player/PlayerActionConditionSquatOnGround.hpp"
#include "Player/PlayerActionConditionStop.hpp"
#include "Player/PlayerActionConditionStopOnGround.hpp"
#include "Player/PlayerActionConditionStore.hpp"
#include "Player/PlayerActionConditionStored.hpp"
#include "Player/PlayerActionConditionSuperStar.hpp"
#include "Player/PlayerActionConditionTouchCeiling.hpp"
#include "Player/PlayerActionConditionTouchFrontWall.hpp"
#include "Player/PlayerActionConditionTouchUpperFrontWall.hpp"
#include "Player/PlayerActionConditionTrample.hpp"
#include "Player/PlayerActionConditionTrigger.hpp"
#include "Player/PlayerActionConditionTriggerAction.hpp"
#include "Player/PlayerActionConditionTriggerJump.hpp"
#include "Player/PlayerActionConditionTriggerLR.hpp"
#include "Player/PlayerActionConditionTriggerPaddle.hpp"
#include "Player/PlayerActionConditionUpperPunch.hpp"
#include "Player/PlayerActionConditionWallCode.hpp"
#include "Player/PlayerActionConditionWallSlide.hpp"
#include "Player/PlayerActionConditionWallSlideLand.hpp"
#include "Player/PlayerActionConditionWaterSurface.hpp"
#include "Player/PlayerActionConditionWearBox.hpp"
#include "Player/PlayerActionConditionWearPropeller.hpp"
#include "Player/PlayerActionDamageSmall.hpp"
#include "Player/PlayerActionDead.hpp"
#include "Player/PlayerActionEdgeList.hpp"
#include "Player/PlayerActionFall.hpp"
#include "Player/PlayerActionFallDown.hpp"
#include "Player/PlayerActionFallSlowly.hpp"
#include "Player/PlayerActionFlag.hpp"
#include "Player/PlayerActionFreeSwim.hpp"
#include "Player/PlayerActionGraphCurrent.hpp"
#include "Player/PlayerActionHipDrop.hpp"
#include "Player/PlayerActionJump.hpp"
#include "Player/PlayerActionJumpBack.hpp"
#include "Player/PlayerActionJumpBroad.hpp"
#include "Player/PlayerActionJumpTurn.hpp"
#include "Player/PlayerActionLand.hpp"
#include "Player/PlayerActionLandStiffen.hpp"
#include "Player/PlayerActionMove.hpp"
#include "Player/PlayerActionMultiConditionOr.hpp"
#include "Player/PlayerActionMultiConditionTypes.hpp"
#include "Player/PlayerActionNode.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActionPush.hpp"
#include "Player/PlayerActionRolling.hpp"
#include "Player/PlayerActionRollingEndJump.hpp"
#include "Player/PlayerActionRollingJump.hpp"
#include "Player/PlayerActionSquat.hpp"
#include "Player/PlayerActionSquatEnd.hpp"
#include "Player/PlayerActionSquatSlide.hpp"
#include "Player/PlayerActionStatue.hpp"
#include "Player/PlayerActionSuperStarJump.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerActionSwimHipDrop.hpp"
#include "Player/PlayerActionSwimJump.hpp"
#include "Player/PlayerActionSwimSquat.hpp"
#include "Player/PlayerActionSwimStand.hpp"
#include "Player/PlayerActionSwimSurface.hpp"
#include "Player/PlayerActionSwimTrample.hpp"
#include "Player/PlayerActionTrampleJump.hpp"
#include "Player/PlayerActionTurn.hpp"
#include "Player/PlayerActionWait.hpp"
#include "Player/PlayerActionWallHit.hpp"
#include "Player/PlayerActionWallHitLand.hpp"
#include "Player/PlayerActionWallJump.hpp"
#include "Player/PlayerActionWallSlide.hpp"
#include "Player/PlayerActionWallSlideFall.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerActorBind.hpp"
#include "Player/PlayerAnimArchiveNames.hpp"
#include "Player/PlayerAnimatorTypes.hpp"
#include "Player/PlayerArchiveNames.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Player/PlayerAreaChecker.hpp"
#include "Player/PlayerArrowChecker.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerBindJudge.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerBindPuppetInfo.hpp"
#include "Player/PlayerBodyTilt.hpp"
#include "Player/PlayerBoomerangThrower.hpp"
#include "Player/PlayerCameraPosition.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionMsgSender.hpp"
#include "Player/PlayerCollisionPartsMsgSender.hpp"
#include "Player/PlayerCollisionPartsMtxGetter.hpp"
#include "Player/PlayerCollisionSizeChanger.hpp"
#include "Player/PlayerCollisionTrigger.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerConstHolder.hpp"
#include "Player/PlayerConstHolderDisposer.hpp"
#include "Player/PlayerDamageInvalidTimer.hpp"
#include "Player/PlayerDamageJudgeDamage.hpp"
#include "Player/PlayerDamageKeeper.hpp"
#include "Player/PlayerEffect.hpp"
#include "Player/PlayerFallDistance.hpp"
#include "Player/PlayerFallSlowlyState.hpp"
#include "Player/PlayerFallSlowlyState_4.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerFigureBlinker.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerFireBallCreator.hpp"
#include "Player/PlayerFloorTouchMsgSender.hpp"
#include "Player/PlayerGroundFollower.hpp"
#include "Player/PlayerGroundHeightChecker.hpp"
#include "Player/PlayerGroundSpeedAverage.hpp"
#include "Player/PlayerHipDropMsgSender.hpp"
#include "Player/PlayerHitSensorParams.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerInvincibleCombo.hpp"
#include "Player/PlayerJumpBroadParamLong.hpp"
#include "Player/PlayerJumpBroadParamShort.hpp"
#include "Player/PlayerJumpHeight.hpp"
#include "Player/PlayerMiniEndTrigger.hpp"
#include "Player/PlayerModel.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerModelHolder.hpp"
#include "Player/PlayerMoveAnim.hpp"
#include "Player/PlayerMoveDistance.hpp"
#include "Player/PlayerPropellerFlownFlag.hpp"
#include "Player/PlayerPropellerFlownFlag_4.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PlayerRollingAttackChecker.hpp"
#include "Player/PlayerRollingCheckerHolder.hpp"
#include "Player/PlayerRollingJumpParamDash.hpp"
#include "Player/PlayerRollingJumpParamSlide.hpp"
#include "Player/PlayerRollingJumpParamSquat.hpp"
#include "Player/PlayerRollingJumpParamTailSquat.hpp"
#include "Player/PlayerRollingJumpParamTailSquatFast.hpp"
#include "Player/PlayerRollingMsgSender.hpp"
#include "Player/PlayerRollingParamDash.hpp"
#include "Player/PlayerRollingParamSlide.hpp"
#include "Player/PlayerRollingParamSquat.hpp"
#include "Player/PlayerRollingParamTailDash.hpp"
#include "Player/PlayerRollingParamTailSlide.hpp"
#include "Player/PlayerRollingParamTailSquat.hpp"
#include "Player/PlayerSensorTrigger.hpp"
#include "Player/PlayerSound.hpp"
#include "Player/PlayerSoundNameWithMaterial.hpp"
#include "Player/PlayerSphereChecker.hpp"
#include "Player/PlayerSphereMoveChecker.hpp"
#include "Player/PlayerStandUpChecker.hpp"
#include "Player/PlayerStateInfo.hpp"
#include "Player/PlayerStatue.hpp"
#include "Player/PlayerSuperStar.hpp"
#include "Player/PlayerSuperStarDashCounter.hpp"
#include "Player/PlayerThrowObjPool.hpp"
#include "Player/PlayerTouchMsgSender.hpp"
#include "Player/PlayerTrampleCombo.hpp"
#include "Player/PlayerUpperPunchChecker.hpp"
#include "Player/PlayerUpperPunchMsgSender.hpp"
#include "Player/PlayerUpperPunchTimer.hpp"
#include "Player/PlayerVerticalLimitSkipFlag.hpp"
#include "Player/PlayerWallTouchInfo.hpp"
#include "Player/PlayerWallTouchInfo_4.hpp"
#include "Player/PlayerWaterEffectCompare.hpp"
#include "Player/PlayerWaterFlow.hpp"
#include "Player/PlayerWaterHeightChecker.hpp"
#include "Player/PlayerWearBox.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/S_003F36C4.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"
#include "Unsorted/IUsePlayerDamageStart.hpp"
#include "Util/PadHoldUtil.hpp"

void* constructArray(void*, void*, s32, s32);
extern u8 data_003A8C44[];
extern u8 data_003A8C54[];
extern u8 data_003A8C64[];
extern s32 data_003A8C68[];
extern u8 data_003A8D34[];
extern u8 data_003A8D40[];
extern u8 data_003ADD64[];
extern u8 data_003CDE10[];
extern u8 data_003D04E8[];
extern u8 data_003D092C[];
extern u8 data_003D0BE8[];
extern u8 data_003D1254[];
extern u8 data_003D582C[];
extern u8 data_003D5908[];
extern u8 data_003D9D88[];
extern u8 data_003D9DAC[];
extern const char* data_003EFA8C;
extern f32 data_003EFAD0;
extern f32 data_003EFAD4;
extern f32 data_003EFAD8;
extern f32 data_003EFADC;
extern f32 data_003EFAE0;
extern f32 data_003EFF58[];
extern s32 data_003F36B4;
extern S_003F36C4* data_003F36C4;
extern s32* data_003F36C8;
extern s32 data_003F37BC;
extern s32 data_003F37C0;

void PlayerActor::cancelBind()
{
    al::HitSensor* bindSensor = mBindSensor;
    if (bindSensor) {
        al::sendMsg58(bindSensor, mBodySensor);
        mBindSensor = NULL;
    }
}

bool PlayerActor::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (!al::isSensorName(self, "TailAttack") && !al::isSensorEye(self)) {
        if (!rp::isMsgEnemyAttack(msg) && !al::isMsg53(msg)) {
            if (!rp::isMsgBindEnd(msg)) {
                if (!al::isMsg41(msg)) {
                    if (!al::isMsg42(msg)) {
                        isReceived = al::isMsg43(msg);
                        if (!isReceived) return isReceived;
                        pushOutOfSensor(other, self);
                    } else {
                        pushFromSensor(other, self, true, 5.0f);
                    }
                } else {
                    pushFromSensor(other, self, false, 10.0f);
                }
            } else {
                mParts->mBinder->endBind();
                mBindSensor = NULL;
            }
        } else {
            mParts->mTrigger->set(cPlayerSensorTrigger_Damage);
            PlayerDamageInvalidTimer* damageInvalidTimer = mParts->mDamageInvalidTimer;
            if (damageInvalidTimer->isInvalid()) goto L22;
        }
        return true;
    }
L22:;
    isReceived = false;
    return isReceived;
}

void PlayerActor::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    s32 string2[2];
    sead::Vector3f diff;
    sead::Vector3f diffTmp;
    s32 string[2];
    f32 y;
    sead::Vector3f* upVec;
    f32 footDiffY;
    f32 footDiffZ;
    bool isHipDropStart2;
    sead::Vector3f* vector3f4;
    PlayerTrampleCombo* playerTrampleCombo;
    s32 v44;
    bool isHipDropStart;
    PlayerStateInfo* stateInfo12;
    PlayerAnimator* animator5;
    PlayerAnimator* animator6;
    al::HitSensor* lookAtSensor = (al::HitSensor*)rp::isActionBind(mParts->mActionGraph->getCurrentAction());
    if (!lookAtSensor) {
        if (!al::isSensorEye(self)) {
            if (al::isSensorName(self, "TailAttack")) {
                lookAtSensor = (al::HitSensor*)mParts->mFigureStatus->isRaccoonDog();
                if (!lookAtSensor) return;
                diff.setSub(other->mPosition, self->mPosition);
                sead::Vector3f* oppositeGravity = &mParts->mProperty->mOppositeGravity;
                lookAtSensor = other;
                f32 heightDiff = diff.x * oppositeGravity->x + diff.y * oppositeGravity->y + diff.z * oppositeGravity->z;
                if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
                if (lookAtSensor->mRadius + 30.0f <= heightDiff) return;
            }
            if (mParts->mFigureStatus->mFigure == cPlayerFigure_RaccoonDogWhite) {
                lookAtSensor = (al::HitSensor*)al::sendMsgPlayerInvincibleAttack(other, self);
                if (lookAtSensor) return;
            }
            PlayerSuperStar* superStar = mParts->mSuperStar;
            if (!superStar->isActive() || !al::sendMsgPlayerInvincibleAttack(other, self)) {
                lookAtSensor = (al::HitSensor*)al::isSensorValid(other);
                if (lookAtSensor) {
                    if (al::isSensorName(self, "TailAttack")) {
                        if (mParts->mTrigger->isOn(cPlayerSensorTrigger_Damage) || mParts->mTrigger->isOn(cPlayerCollisionTrigger_DamageFloor)) {
                            PlayerDamageInvalidTimer* damageInvalidTimer = mParts->mDamageInvalidTimer;
                            if (!damageInvalidTimer->isInvalid()) {
                                PlayerWearBox* wearBox = mParts->mWearBox;
                                if (!wearBox->isWear()) goto LBE;
                            }
                        }
                        if (mParts->mFigureStatus->mChangeState != 2) al::sendMsgPlayerTailAttack(other, self);
                    }
                LBE:;
                    lookAtSensor = (al::HitSensor*)al::isSensorValid(other);
                    if (lookAtSensor) {
                        if (al::isSensorMapObj(other) && mIsValidItemGet) {
                            lookAtSensor = (al::HitSensor*)rp::sendMsgItemGet(other, self);
                            if (lookAtSensor) return;
                        }
                        lookAtSensor = (al::HitSensor*)al::isSensorName(self, "TailAttack");
                        if (!lookAtSensor) {
                            lookAtSensor = (al::HitSensor*)al::isSensorValid(other);
                            if (lookAtSensor) {
                                if (al::isSensorBindable(other)) {
                                    f32 radiusSum = self->mRadius + other->mRadius;
                                    diff.setSub(self->mPosition, other->mPosition);
                                    f32 diffX = diff.x;
                                    y = diff.y;
                                    f32 diffZ = diff.z;
                                    mBindableSensorList->append(other, radiusSum - __builtin_sqrtf(diffX * diffX + y * y + diffZ * diffZ));
                                }
                                PlayerRollingAttackChecker* rollingChecker = mRollingChecker;
                                if (rollingChecker->vf00() != 0) {
                                    diff.setSub(other->mPosition, self->mPosition);
                                    sead::Vector3f* frontVec = &mParts->mProperty->mFrontVec;
                                    if (0.0f <= diff.x * frontVec->x + diff.y * frontVec->y + diff.z * frontVec->z) {
                                        lookAtSensor = (al::HitSensor*)al::sendMsg15(other, self);
                                        if (lookAtSensor) return;
                                    }
                                }
                                if (al::isSensorName(self, "Foot")) {
                                    if (al::isSensorEnemy(other)) {
                                        PlayerStateInfo* stateInfo = mStateInfo;
                                        if (stateInfo->isStatue()) {
                                            PlayerProperty* property = mParts->mProperty;
                                            PlayerStateInfo* stateInfo2 = mStateInfo;
                                            if (stateInfo2->isStatue() && property->mOppositeGravity.x * property->mVelocity.x + property->mOppositeGravity.y * property->mVelocity.y + property->mOppositeGravity.z * property->mVelocity.z < -20.0f && al::sendMsg11(other, self)) goto L1EB;
                                        }
                                    }
                                    diffTmp.setSub(self->mPosition, other->mPosition);
                                    footDiffY = diffTmp.y;
                                    footDiffZ = diffTmp.z;
                                    diff.x = diffTmp.x;
                                    diff.y = footDiffY;
                                    diff.z = footDiffZ;
                                    al::normalizeOrZero(&diff);
                                    upVec = &mParts->mProperty->mUpVec;
                                    if (diff.x * upVec->x + diff.y * upVec->y + diff.z * upVec->z > 0.34202015f) {
                                        if (!al::isSensorEnemy(other) && !al::isSensorKickKoura(other) && !al::isSensorMapObj(other)) {
                                            if (al::isSensorNpc(other)) {
                                                if (!isHipDrop()) {
                                                    PlayerStateInfo* stateInfo3 = mStateInfo;
                                                    if (!stateInfo3->isStatue()) {
                                                        PlayerAnimator* animator = mAnimator;
                                                        new (&diffTmp.y) sead::SafeString("HipDropStart");
                                                        if (!animator->isAnim(*(sead::SafeString*)&diffTmp.y)) {
                                                            PlayerAnimator* animator2 = mAnimator;
                                                            new (((sead::SafeString*)string)) sead::SafeString("SwimHipDropStart");
                                                            isHipDropStart = animator2->isAnim((*(sead::SafeString*)string));
                                                            if (!isHipDropStart) goto L28A;
                                                        }
                                                        isHipDropStart = true;
                                                    L28A:;
                                                        if (!isHipDropStart && al::sendMsgPlayerTrample(other, self)) goto L1EB;
                                                    } else {
                                                        PlayerProperty* property2 = mParts->mProperty;
                                                        PlayerStateInfo* stateInfo4 = mStateInfo;
                                                        if (stateInfo4->isStatue() && property2->mOppositeGravity.x * property2->mVelocity.x + property2->mOppositeGravity.y * property2->mVelocity.y + property2->mOppositeGravity.z * property2->mVelocity.z < -20.0f && al::sendMsg9(other, self)) goto L1EB;
                                                    }
                                                } else if (al::sendMsgPlayerHipDrop(other, self)) {
                                                    goto L1EB;
                                                }
                                            }
                                        } else {
                                            if (!isHipDrop()) {
                                                PlayerStateInfo* stateInfo5 = mStateInfo;
                                                if (!stateInfo5->isStatue()) {
                                                    PlayerAnimator* animator3 = mAnimator;
                                                    new (&diffTmp.y) sead::SafeString("HipDropStart");
                                                    if (!animator3->isAnim(*(sead::SafeString*)&diffTmp.y)) {
                                                        PlayerAnimator* animator4 = mAnimator;
                                                        new (((sead::SafeString*)string2)) sead::SafeString("SwimHipDropStart");
                                                        isHipDropStart2 = animator4->isAnim((*(sead::SafeString*)string2));
                                                        if (!isHipDropStart2) goto L21B;
                                                    }
                                                    isHipDropStart2 = true;
                                                L21B:;
                                                    if (isHipDropStart2 || !al::sendMsgPlayerTrample(other, self)) goto L292;
                                                    mParts->mTrigger->set(cPlayerSensorTrigger_Trample);
                                                    PlayerStateInfo* stateInfo6 = mStateInfo;
                                                    lookAtSensor = (al::HitSensor*)stateInfo6->isSwim();
                                                    if (lookAtSensor) return;
                                                    lookAtSensor = (al::HitSensor*)stateInfo6->isSwimSurface();
                                                    if (lookAtSensor) return;
                                                    lookAtSensor = (al::HitSensor*)al::isSensorMapObj(other);
                                                    if (lookAtSensor) return;
                                                    PlayerTrampleCombo* trampleCombo = mTrampleCombo;
                                                    vector3f4 = &al::getTrans(this);
                                                    playerTrampleCombo = trampleCombo;
                                                    v44 = field<s32>(field<s32>(trampleCombo, 0x0), 0x0);
                                                    goto L2B7;
                                                }
                                                PlayerProperty* property3 = mParts->mProperty;
                                                PlayerStateInfo* stateInfo7 = mStateInfo;
                                                if (!stateInfo7->isStatue() || property3->mOppositeGravity.x * property3->mVelocity.x + property3->mOppositeGravity.y * property3->mVelocity.y + property3->mOppositeGravity.z * property3->mVelocity.z >= -20.0f) goto L292;
                                                if (al::sendMsg10(other, self)) goto L1EB;
                                                if (!al::sendMsg9(other, self)) goto L292;
                                                PlayerStateInfo* stateInfo8 = mStateInfo;
                                                if (stateInfo8->isSwim() || stateInfo8->isSwimSurface()) goto L1EB;
                                                PlayerStateInfo* stateInfo9 = mStateInfo;
                                                if (stateInfo9->isSwim() || stateInfo9->isSwimSurface() || al::isSensorMapObj(other)) goto L292;
                                            } else {
                                                if (al::sendMsg7(other, self)) goto L1EB;
                                                if (!al::sendMsgPlayerHipDrop(other, self)) goto L292;
                                                PlayerStateInfo* stateInfo10 = mStateInfo;
                                                if (stateInfo10->isSwim() || stateInfo10->isSwimSurface()) goto L1EB;
                                                PlayerStateInfo* stateInfo11 = mStateInfo;
                                                if (stateInfo11->isSwim() || stateInfo11->isSwimSurface() || al::isSensorMapObj(other)) goto L292;
                                            }
                                            PlayerTrampleCombo* trampleCombo2 = mTrampleCombo;
                                            sead::Vector3f* trans = &al::getTrans(this);
                                            trampleCombo2->countUp(*trans);
                                        }
                                    }
                                L292:;
                                    lookAtSensor = (al::HitSensor*)al::isSensorValid(other);
                                    if (!lookAtSensor) return;
                                    stateInfo12 = mStateInfo;
                                    if (stateInfo12->isStatue()) {
                                        lookAtSensor = (al::HitSensor*)al::sendMsgPlayerStatueTouch(other, self);
                                        if (lookAtSensor) return;
                                    }
                                    if (!al::sendMsgPlayerKick(other, self)) goto L2BB;
                                    animator5 = mAnimator;
                                    lookAtSensor = (al::HitSensor*)animator5->isSubAnimEnd();
                                    if (!lookAtSensor) return;
                                    animator6 = mAnimator;
                                    new (&diffTmp.y) sead::SafeString("Kick");
                                    vector3f4 = (sead::Vector3f*)&diffTmp.y;
                                    v44 = field<s32>(field<s32>(animator6, 0x0), 0x28);
                                    playerTrampleCombo = (PlayerTrampleCombo*)animator6;
                                L2B7:;
                                    ((void (*)(s32, s32))v44)((s32)playerTrampleCombo, (s32)vector3f4);
                                    return;
                                L1EB:;
                                    mParts->mTrigger->set(cPlayerSensorTrigger_Trample);
                                    return;
                                }
                            L2BB:;
                                if (al::isSensorName(self, "Head")) {
                                    diffTmp.setSub(other->mPosition, self->mPosition);
                                    f32 headDiffY = diffTmp.y;
                                    f32 headDiffZ = diffTmp.z;
                                    diff.x = diffTmp.x;
                                    diff.y = headDiffY;
                                    diff.z = headDiffZ;
                                    al::normalizeOrZero(&diff);
                                    sead::Vector3f* upVec2 = &mParts->mProperty->mUpVec;
                                    if (diff.x * upVec2->x + diff.y * upVec2->y + diff.z * upVec2->z > 0.34202015f && al::sendMsg3(other, self)) {
                                        mParts->mTrigger->set(cPlayerSensorTrigger_UpperPunch);
                                        PlayerProperty* property4 = mParts->mProperty;
                                        if (property4->mVelocity.x * property4->mOppositeGravity.x + property4->mVelocity.y * property4->mOppositeGravity.y + property4->mVelocity.z * property4->mOppositeGravity.z > 0.0f) property4->mVelocity.y = 0.0f;
                                        return;
                                    }
                                    PlayerStateInfo* stateInfo13 = mStateInfo;
                                    if (stateInfo13->isStatue()) {
                                        lookAtSensor = (al::HitSensor*)al::sendMsgPlayerStatueTouch(other, self);
                                        if (lookAtSensor) return;
                                    }
                                }
                                lookAtSensor = (al::HitSensor*)al::isSensorName(self, "Body");
                                if (lookAtSensor) {
                                    PlayerStateInfo* stateInfo14 = mStateInfo;
                                    lookAtSensor = (al::HitSensor*)stateInfo14->isStatue();
                                    if (lookAtSensor) al::sendMsgPlayerStatueTouch(other, self);
                                }
                            }
                        }
                    }
                }
            } else {
                lookAtSensor = (al::HitSensor*)al::isSensorEnemy(other);
                if (lookAtSensor) {
                    PlayerInvincibleCombo* invincibleCombo = mInvincibleCombo;
                    sead::Vector3f* trans2 = &al::getTrans(this);
                    invincibleCombo->add(*trans2);
                }
            }
        } else {
            if (!al::isSensorEnemy(other) && !al::isSensorMapObj(other)) {
                lookAtSensor = (al::HitSensor*)al::isSensorNpc(other);
                if (!lookAtSensor) return;
            }
            lookAtSensor = mLookAtSensor;
            if (lookAtSensor) {
                diff.setSub(lookAtSensor->mPosition, self->mPosition);
                f32 lastDiffX = diff.x;
                f32 lastDiffY = diff.y;
                f32 lastDiffZ = diff.z;
                lookAtSensor = (al::HitSensor*)&diff;
                ((sead::Vector3f*)lookAtSensor)->setSub(other->mPosition, self->mPosition);
                f32 newDiffX = diff.x;
                f32 newDiffY = diff.y;
                f32 newDiffZ = diff.z;
                if (!(lastDiffX * lastDiffX + lastDiffY * lastDiffY + lastDiffZ * lastDiffZ > newDiffX * newDiffX + newDiffY * newDiffY + newDiffZ * newDiffZ)) return;
            }
            mLookAtSensor = other;
            mLookAtFrame = -1;
        }
    }
}

void PlayerActor::updatePose()
{
    sead::Vector3f poseUpVec;
    sead::Vector3f modelTrans;
    sead::Vector3f modelTransTmp;
    sead::Vector3f poseRotate;
    sead::Vector3f upVec;
    sead::Vector3f frontVec;
    sead::Matrix34f poseMtx;
    sead::Vector3f sideVec;
    sead::Vector3f trans;
    sead::Vector3f offset;
    sead::Vector3f transTmp;
    PlayerProperty* property = mParts->mProperty;
    upVec = property->mUpVec;
    PlayerProperty* property2 = mParts->mProperty;
    f32 frontX = property2->mFrontVec.x;
    f32 y = property2->mFrontVec.y;
    frontVec.z = property2->mFrontVec.z;
    frontVec.x = frontX;
    frontVec.y = y;
    crossProduct(&sideVec, &upVec, &frontVec);
    al::normalize(&sideVec);
    crossProduct(&poseUpVec, &frontVec, &sideVec);
    al::normalize(&poseUpVec);
    makeIdentity(&poseMtx);
    poseMtx.m[0][0] = sideVec.x;
    poseMtx.m[1][0] = sideVec.y;
    poseMtx.m[2][0] = sideVec.z;
    poseMtx.m[0][1] = poseUpVec.x;
    poseMtx.m[1][1] = poseUpVec.y;
    poseMtx.m[2][1] = poseUpVec.z;
    poseMtx.m[0][2] = frontVec.x;
    poseMtx.m[1][2] = frontVec.y;
    poseMtx.m[2][2] = frontVec.z;
    al::multMtx(&poseMtx, poseMtx, mParts->mProperty->mModelLocalMtx);
    offset.x = poseMtx.m[0][3];
    offset.y = poseMtx.m[1][3];
    offset.z = poseMtx.m[2][3];
    transTmp.setAdd(property->mPosition, offset);
    trans = transTmp;
    al::setTrans(this, trans);
    f32 m20 = poseMtx.m[2][0];
    f32 m00 = poseMtx.m[0][0];
    f32 absM20 = m20;
    f32 m10 = poseMtx.m[1][0];
    f32 m21 = poseMtx.m[2][1];
    f32 m22 = poseMtx.m[2][2];
    if (!(absM20 > 0.0f)) absM20 = -absM20;
    if (1.0f - absM20 >= 1.1920929e-7f) {
        poseRotate.x = atan2F(m21, m22);
        poseRotate.y = asinF(-m20);
        poseRotate.z = atan2F(m10, m00);
    } else {
        f32 m02 = poseMtx.m[0][2];
        f32 m01 = poseMtx.m[0][1];
        poseRotate.x = 0.0f;
        poseRotate.y = m20 / absM20 * -1.5707964f;
        poseRotate.z = atan2F(-m01, -(m20 * m02));
    }
    poseRotate.setMul(poseRotate, 57.295776f);
    al::updatePoseRotate(this, poseRotate);
    al::setVelocity(this, mParts->mProperty->mVelocity);
    modelTransTmp.setAdd(property->mPosition, offset);
    modelTrans = modelTransTmp;
    PlayerModelHolder* modelHolder = mModelHolder;
    al::setTrans(modelHolder->mModels[modelHolder->mFigure], modelTrans);
    PlayerModelHolder* modelHolder2 = mModelHolder;
    al::updatePoseRotate(modelHolder2->mModels[modelHolder2->mFigure], poseRotate);
}

void PlayerActor::pushFromSensor(al::HitSensor* other, al::HitSensor* self, bool isStop, f32 pushMax)
{
    sead::Vector3f pushVecTmp;
    sead::Vector3f pushDir;
    sead::Vector3f pushVec;
    sead::Vector3f diff;
    sead::Vector3f* upVec = &mParts->mProperty->mUpVec;
    f32 pushDistance = self->mRadius + other->mRadius;
    diff.setSub(self->mPosition, other->mPosition);
    f32 diffZ = diff.z;
    f32 diffX = diff.x;
    f32 y = diff.y;
    pushDir.z = diffZ;
    pushDir.x = diffX;
    pushDir.y = y;
    if (!(diffX * diffX + y * y + diffZ * diffZ > pushDistance * pushDistance)) {
        al::verticalizeVec(&pushDir, *upVec, pushDir);
        f32 horizontalX = pushDir.x;
        f32 horizontalY = pushDir.y;
        f32 horizontalZ = pushDir.z;
        if (!al::normalizeOrZero(&pushDir)) {
            pushDistance = pushDistance - __builtin_sqrtf(horizontalX * horizontalX + horizontalY * horizontalY + horizontalZ * horizontalZ);
        } else {
            PlayerProperty* property = mParts->mProperty;
            f32 backX = -property->mFrontVec.x;
            f32 backY = -property->mFrontVec.y;
            pushDir.z = -property->mFrontVec.z;
            pushDir.x = backX;
            pushDir.y = backY;
        }
        if (pushDistance > pushMax) pushDistance = pushMax;
        if (isStop) {
            PlayerProperty* property2 = mParts->mProperty;
            if (0.0f > pushDir.x * property2->mVelocity.x + pushDir.y * property2->mVelocity.y + pushDir.z * property2->mVelocity.z) al::verticalizeVec(&property2->mVelocity, pushDir, property2->mVelocity);
        }
        PlayerCollision* collision = mParts->mCollision;
        pushVecTmp.setMul(pushDir, pushDistance);
        pushVec = pushVecTmp;
        collision->push(pushVec);
    }
}

void PlayerActor::updateCollider()
{

}

void PlayerActor::createCollisionMsgSenders()
{
    PlayerCollisionPartsMsgSender* p2;
    PlayerParts* parts = mParts;
    PlayerCollision* collision = parts->mCollision;
    PlayerActionGraph* actionGraph = parts->mActionGraph;
    PlayerProperty* property = parts->mProperty;
    PlayerTrigger* trigger = parts->mTrigger;
    p2 = new PlayerCollisionPartsMsgSender(mBodySensor);
    mCollisionMsgSender = new PlayerCollisionMsgSender(collision, collision ? &((IUsePlayerGroundParts&)*collision) : NULL, p2);
    void* p4 = operator new(8);
    if (p4) {
        field<u8>(p4, 0x4) = 0;
        field<s32>(p4, 0x0) = (s32)data_003D04E8;
    }
    mUpperPunchChecker = (PlayerUpperPunchChecker*)p4;
    mRollingChecker = new PlayerRollingAttackChecker(actionGraph);
    mFloorTouchMsgSender = new PlayerFloorTouchMsgSender();
    mHipDropMsgSender = new PlayerHipDropMsgSender(mStateInfo);
    void* p8 = operator new(0xC);
    void* p9 = p8;
    if (p9) {
        PlayerParts* parts2 = mParts;
        p8 = p9;
        new (p8) PlayerTouchMsgSender(parts2->mSuperStar, parts2->mFigureStatus);
    }
    mTouchMsgSender = (PlayerTouchMsgSender*)p8;
    mUpperPunchMsgSender = new PlayerUpperPunchMsgSender(property, mUpperPunchChecker, collision, actionGraph, trigger);
    unk144 = new PlayerRollingCheckerHolder(mRollingChecker);
    mRollingMsgSender = new PlayerRollingMsgSender(mRollingChecker, collision, trigger);
}

void PlayerActor::checkDamageFloor()
{
    PlayerCollisionHit hit;
    PlayerTrigger* floorCode;
    PlayerCollision* collision3;
    PlayerCollision* collision5;
    PlayerCollision* collision7;
    PlayerCollision* collision9;
    PlayerCollision* collision11;
    PlayerCollision* collision12;
    hit.mNormal.x = 0.0f;
    hit.mNormal.y = 0.0f;
    hit.mNormal.z = 0.0f;
    hit.mFloorCode = 0;
    hit.mWallCode = 0;
    hit.mSoundCode = 0;
    hit.mCollisionParts = NULL;
    PlayerCollision* collision = mParts->mCollision;
    if (collision->isOnGround()) {
        PlayerCollision* collision2 = mParts->mCollision;
        collision2->getGroundHit(&hit);
        if (hit.mFloorCode == 1) goto L6C;
    }
    collision3 = mParts->mCollision;
    if (collision3->isTouchFrontWall()) {
        PlayerCollision* collision4 = mParts->mCollision;
        collision4->getFrontWallHit(&hit);
        if (hit.mFloorCode == 1) goto L6C;
    }
    collision5 = mParts->mCollision;
    if (collision5->isTouchBackWall()) {
        PlayerCollision* collision6 = mParts->mCollision;
        collision6->getBackWallHit(&hit);
        if (hit.mFloorCode == 1) goto L6C;
    }
    collision7 = mParts->mCollision;
    if (collision7->isTouchCeiling()) {
        PlayerCollision* collision8 = mParts->mCollision;
        collision8->getCeilingHit(&hit);
        if (hit.mFloorCode == 1) goto L6C;
    }
    collision9 = mParts->mCollision;
    if (collision9->isTouchRightWall()) {
        PlayerCollision* collision10 = mParts->mCollision;
        collision10->getRightWallHit(&hit);
        if (hit.mFloorCode == 1) goto L6C;
    }
    collision11 = mParts->mCollision;
    floorCode = (PlayerTrigger*)collision11->isTouchLeftWall();
    if (!floorCode) return;
    collision12 = mParts->mCollision;
    collision12->getLeftWallHit(&hit);
    floorCode = (PlayerTrigger*)hit.mFloorCode;
    if ((u32)(s32)floorCode != (u32)1) return;
L6C:;
    floorCode = mParts->mTrigger;
    floorCode->set(cPlayerCollisionTrigger_DamageFloor);
}

void PlayerActor::pushOutOfSensor(al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f pushVecTmp;
    sead::Vector3f diff;
    sead::Vector3f pushDir;
    sead::Vector3f verticalVec;
    sead::Vector3f diffTmp;
    sead::Vector3f pushVec;
    sead::Vector3f* upVec = &mParts->mProperty->mUpVec;
    f32 radiusSum = self->mRadius + other->mRadius;
    diffTmp.setSub(self->mPosition, other->mPosition);
    f32 diffX = diffTmp.x;
    f32 y = diffTmp.y;
    f32 diffZ = diffTmp.z;
    diff.x = diffX;
    diff.y = y;
    diff.z = diffZ;
    if (!(diffX * diffX + y * y + diffZ * diffZ > radiusSum * radiusSum)) {
        al::parallelizeVec(&verticalVec, *upVec, diff);
        al::verticalizeVec(&pushDir, *upVec, diff);
        f32 horizontalX = pushDir.x;
        f32 horizontalY = pushDir.y;
        f32 horizontalZ = pushDir.z;
        f32 horizontalDistance = __builtin_sqrtf(horizontalX * horizontalX + horizontalY * horizontalY + horizontalZ * horizontalZ);
        f32 pushDistance = 0.0f;
        if (al::normalizeOrZero(&pushDir)) {
            horizontalDistance = pushDistance;
            PlayerProperty* property = mParts->mProperty;
            f32 frontX = property->mFrontVec.x;
            f32 frontY = property->mFrontVec.y;
            pushDir.z = property->mFrontVec.z;
            pushDir.x = frontX;
            pushDir.y = frontY;
        }
        f32 verticalX = verticalVec.x;
        f32 verticalY = verticalVec.y;
        f32 verticalZ = verticalVec.z;
        PlayerCollision* collision = mParts->mCollision;
        f32 horizontalRangeSquared = radiusSum * radiusSum - (verticalX * verticalX + verticalY * verticalY + verticalZ * verticalZ);
        if (!(horizontalRangeSquared > pushDistance)) horizontalRangeSquared = pushDistance;
        f32 overlap = __builtin_sqrtf(horizontalRangeSquared) - horizontalDistance;
        if (overlap > pushDistance) pushDistance = overlap;
        pushVecTmp.setMul(pushDir, pushDistance);
        f32 pushY = pushVecTmp.y;
        f32 pushZ = pushVecTmp.z;
        pushVec.x = pushVecTmp.x;
        pushVec.y = pushY;
        pushVec.z = pushZ;
        collision->push(pushVec);
    }
}

void rp::addPlayerInvincibleCombo(al::HitSensor* playerSensor, al::HitSensor* other)
{
    al::LiveActor* parentActor = playerSensor->mParentActor;
    if (field<s32>(field<s32>(field<s32>(parentActor, 0x74), 0x40), 0x0) == 6 || al::isSensorMapObj(other)) return;
    s32 invincibleCombo = field<s32>(parentActor, 0x100);
    sead::Vector3f* trans = &al::getTrans(parentActor);
    vcall<void>(invincibleCombo, 0x0, (s32)trans);
}

void PlayerActor::initPlayer(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo)
{
    s32 bd8[40];
    PlayerSphereMoveChecker* spaceChecker;
    void* bindPuppetInfo;
    void* p21;
    s32 footPrintNum2;
    rp::createPlayerConst();
    al::initActorSRT(this, info);
    field<f32>(bd8, 0x4C) = 1.0f;
    field<f32>(bd8, 0x50) = 1.0f;
    field<f32>(bd8, 0x54) = 1.0f;
    al::setScale(this, *(sead::Vector3f*)((s32)bd8 + 0x4C));
    al::getRotatePtr(this)->x = 0.0f;
    al::getRotatePtr(this)->z = 0.0f;
    sead::Vector3f* rotate = &al::getRotate(this);
    s32 rotateX = bits(rotate->x);
    s32 rotateY = bits(rotate->y);
    field<s32>(bd8, 0x80) = bits(rotate->z);
    field<s32>(bd8, 0x78) = rotateX;
    field<s32>(bd8, 0x7C) = rotateY;
    ((sead::Vector3f*)((s32)bd8 + 0x78))->setMul(*(sead::Vector3f*)((s32)bd8 + 0x78), 0.017453292f);
    makeQuat((sead::Quatf*)((s32)bd8 + 0x60), field<f32>(bd8, 0x78), field<f32>(bd8, 0x7C), field<f32>(bd8, 0x80));
    f32 quatY = field<f32>(bd8, 0x64);
    f32 quatZ = field<f32>(bd8, 0x68);
    f32 quatX = field<f32>(bd8, 0x60);
    f32 quatW = field<f32>(bd8, 0x6C);
    f32 frontTmpX = quatY * 1.0f - quatZ * 0.0f + quatW * 0.0f;
    f32 frontTmpY = quatZ * 0.0f - quatX * 1.0f + quatW * 0.0f;
    f32 frontTmpZ = quatX * 0.0f - quatY * 0.0f + quatW * 1.0f;
    f32 frontTmpW = -(quatX * 0.0f) - quatY * 0.0f - quatZ * 1.0f;
    field<f32>(bd8, 0x84) = frontTmpX * quatW - frontTmpY * quatZ + frontTmpZ * quatY - frontTmpW * quatX;
    field<f32>(bd8, 0x88) = frontTmpY * quatW + frontTmpX * quatZ - frontTmpZ * quatX - frontTmpW * quatY;
    field<f32>(bd8, 0x8C) = frontTmpY * quatX - frontTmpX * quatY + frontTmpZ * quatW - frontTmpW * quatZ;
    al::normalize((sead::Vector3f*)((s32)bd8 + 0x84));
    f32 quatY2 = field<f32>(bd8, 0x64);
    f32 quatZ2 = field<f32>(bd8, 0x68);
    f32 quatX2 = field<f32>(bd8, 0x60);
    f32 quatW2 = field<f32>(bd8, 0x6C);
    f32 upTmpX = quatY2 * 0.0f - quatZ2 * 1.0f + quatW2 * 0.0f;
    f32 upTmpY = quatZ2 * 0.0f - quatX2 * 0.0f + quatW2 * 1.0f;
    f32 upTmpZ = quatX2 * 1.0f - quatY2 * 0.0f + quatW2 * 0.0f;
    f32 upTmpW = -(quatX2 * 0.0f) - quatY2 * 1.0f - quatZ2 * 0.0f;
    field<f32>(bd8, 0x90) = upTmpX * quatW2 - upTmpY * quatZ2 + upTmpZ * quatY2 - upTmpW * quatX2;
    field<f32>(bd8, 0x94) = upTmpY * quatW2 + upTmpX * quatZ2 - upTmpZ * quatX2 - upTmpW * quatY2;
    field<f32>(bd8, 0x98) = upTmpY * quatX2 - upTmpX * quatY2 + upTmpZ * quatW2 - upTmpW * quatZ2;
    al::normalize((sead::Vector3f*)((s32)bd8 + 0x90));
    al::initHitSensor(this, 5);
    field<f32>(bd8, 0x4C) = 0.0f;
    field<f32>(bd8, 0x50) = 0.0f;
    field<f32>(bd8, 0x54) = 0.0f;
    al::addHitSensorPlayer(this, "Foot", 8, *(sead::Vector3f*)((s32)bd8 + 0x4C), 40.0f);
    field<f32>(bd8, 0x4C) = 0.0f;
    field<f32>(bd8, 0x50) = 0.0f;
    field<f32>(bd8, 0x54) = 0.0f;
    al::addHitSensorPlayer(this, "Head", 8, *(sead::Vector3f*)((s32)bd8 + 0x4C), 40.0f);
    field<f32>(bd8, 0x4C) = 0.0f;
    field<f32>(bd8, 0x50) = 0.0f;
    field<f32>(bd8, 0x54) = 0.0f;
    mBodySensor = al::addHitSensorPlayer(this, "Body", 8, *(sead::Vector3f*)((s32)bd8 + 0x4C), 50.0f);
    field<f32>(bd8, 0x4C) = 0.0f;
    field<f32>(bd8, 0x50) = 30.0f;
    field<f32>(bd8, 0x54) = 0.0f;
    al::addHitSensorPlayer(this, "TailAttack", 8, *(sead::Vector3f*)((s32)bd8 + 0x4C), 120.0f);
    al::invalidateHitSensor(this, "TailAttack");
    field<f32>(bd8, 0x4C) = 0.0f;
    field<f32>(bd8, 0x50) = 100.0f;
    field<f32>(bd8, 0x54) = 0.0f;
    al::addHitSensorEye(this, "Eye", 8, *(sead::Vector3f*)((s32)bd8 + 0x4C), 200.0f);
    al::setHitSensorPosPtr(this, "Head", &mHeadSensorPosition);
    al::setHitSensorPosPtr(this, "Body", &mBodySensorPosition);
    al::setHitSensorPosPtr(this, "Foot", &mFootSensorPosition);
    PlayerInput* newInput = new PlayerInput();
    mInput = newInput;
    field<s32>(newInput, 0x58) = (s32)this;
    mSoundNameWithMaterial = new PlayerSoundNameWithMaterial();
    mSound = new PlayerSound();
    mTrampleCombo = new PlayerTrampleCombo(mSound);
    mInvincibleCombo = new PlayerInvincibleCombo(mSound);
    void* newModelHolder = operator new(0x50);
    void* modelHolderMem = newModelHolder;
    if (modelHolderMem) {
        sead::Vector3f* rotatePtr = &al::getRotate(this);
        sead::Vector3f* transPtr = &al::getTrans(this);
        PlayerSoundNameWithMaterial* soundNameWithMaterial = mSoundNameWithMaterial;
        field<s32>(bd8, 0x0) = (s32)&mTailOffset;
        new (modelHolderMem) PlayerModelHolder(info, playerInfo, *transPtr, *rotatePtr, soundNameWithMaterial, (sead::Vector3f*)field<s32>(bd8, 0x0));
        newModelHolder = modelHolderMem;
    }
    mModelHolder = (PlayerModelHolder*)newModelHolder;
    void* newModelHideRequester = operator new(0x14);
    if (newModelHideRequester) {
        IUsePlayerModelHide* modelHolder = (IUsePlayerModelHide*)(void*)mModelHolder;
        if (modelHolder) modelHolder = (IUsePlayerModelHide*)((u8*)modelHolder + 0x4);
        new (newModelHideRequester) PlayerModelHideRequester(modelHolder);
    }
    mModelHideRequester = (PlayerModelHideRequester*)newModelHideRequester;
    mAnimator = new PlayerAnimator(this, mModelHolder);
    mEffect = new PlayerEffect(mModelHolder);
    PlayerSound* sound = mSound;
    sound->init(mModelHolder, mInput);
    mAreaChecker = new PlayerAreaChecker();
    mCameraPosition = new PlayerCameraPosition();
    mLookAtController->mModelHolder = mModelHolder;
    field<s32>(bd8, 0x8) = (s32)new PlayerSphereChecker();
    spaceChecker = new PlayerSphereMoveChecker(16);
    field<s32>(spaceChecker, 0x1C) = (s32)mBodySensor;
    field<s32>(bd8, 0xC) = (s32)new PlayerArrowChecker();
    void* bindPuppetInfoMem = operator new(0xC);
    if (!bindPuppetInfoMem) {
        bindPuppetInfo = NULL;
    } else {
        field<s32>(bindPuppetInfoMem, 0x4) = 0;
        bindPuppetInfo = bindPuppetInfoMem;
        field<s32>(bindPuppetInfoMem, 0x0) = (s32)data_003D0BE8;
        field<s32>(bindPuppetInfoMem, 0x8) = 0;
    }
    void* p19 = operator new(4);
    if (p19) field<s32>(p19, 0x0) = (s32)data_003D092C;
    void* p20 = operator new(4);
    if (!p20) {
        p21 = NULL;
    } else {
        p21 = p20;
        field<s32>(p20, 0x0) = (s32)data_003CDE10;
    }
    mWaterFlow = new PlayerWaterFlow((WaterFlowChecker*)p21);
    void* fireBallShooter = operator new(8);
    if (fireBallShooter) {
        field<s32>(fireBallShooter, 0x0) = (s32)data_003A8C44;
        field<s32>(fireBallShooter, 0x4) = 0;
    }
    void* boomerangShooter = operator new(8);
    if (boomerangShooter) {
        field<s32>(boomerangShooter, 0x0) = (s32)data_003A8C54;
        field<s32>(boomerangShooter, 0x4) = 0;
    }
    void* newStatue = operator new(0xC);
    field<s32>(bd8, 0x4) = (s32)newStatue;
    if (newStatue) {
        PlayerModelHideRequest* statueHideRequest = mModelHideRequester->createRequest();
        PlayerStatue* playerStatue = (PlayerStatue*)field<s32>(bd8, 0x4);
        new (playerStatue) PlayerStatue(this, info, playerInfo.mArchiveNames->mStatue, (IUsePlayerModelHide*)statueHideRequest);
        newStatue = playerStatue;
    }
    mStatue = (PlayerStatue*)newStatue;
    void* newParts = operator new(0xF8);
    void* partsMem = newParts;
    if (partsMem) {
        f32 statue = flt((s32)mStatue);
        f32 waterHeightChecker = flt((s32)mWaterHeightChecker);
        field<s32>(bd8, 0x30) = (s32)&((IUsePlayerDamageStart&)*this);
        field<f32>(bd8, 0x34) = waterHeightChecker;
        field<f32>(bd8, 0x38) = statue;
        field<s32>(bd8, 0x3C) = (s32)&((IUsePlayerHipDropLand&)*this);
        PlayerWaterFlow* waterFlow = mWaterFlow;
        field<s32>(bd8, 0x20) = (s32)mCameraPosition;
        field<s32>(bd8, 0x24) = (s32)bindPuppetInfo;
        s32 arrowChecker = field<s32>(bd8, 0xC);
        field<s32>(bd8, 0x1C) = (s32)&((IUsePlayerTailAttack&)*this);
        field<s32>(bd8, 0x2C) = (s32)waterFlow;
        field<s32>(bd8, 0x28) = (s32)p19;
        field<s32>(bd8, 0x10) = arrowChecker;
        field<s32>(bd8, 0x14) = (s32)fireBallShooter;
        field<s32>(bd8, 0x18) = (s32)boomerangShooter;
        PlayerAreaChecker* areaChecker = mAreaChecker;
        field<s32>(bd8, 0x0) = (s32)&((IUsePlayerBind&)*this);
        field<s32>(bd8, 0xC) = (s32)spaceChecker;
        field<s32>(bd8, 0x4) = (s32)areaChecker;
        PlayerInput* input = mInput;
        new (partsMem) PlayerParts(input, input ? &((IUsePlayerInputFrame&)*input) : NULL, mAnimator, mEffect, mSound, (IUsePlayerBind*)field<s32>(bd8, 0x0), (PlayerAreaChecker*)field<s32>(bd8, 0x4), (PlayerSphereChecker*)field<s32>(bd8, 0x8), (PlayerSphereMoveChecker*)field<s32>(bd8, 0xC), (PlayerArrowChecker*)field<s32>(bd8, 0x10), (void*)field<s32>(bd8, 0x14), (void*)field<s32>(bd8, 0x18), (IUsePlayerTailAttack*)field<s32>(bd8, 0x1C), (PlayerCameraPosition*)field<s32>(bd8, 0x20), (PlayerBindPuppetInfo*)field<s32>(bd8, 0x24), (PlayerCollisionPartsMtxGetter*)field<s32>(bd8, 0x28), (PlayerWaterFlow*)field<s32>(bd8, 0x2C), (void*)field<s32>(bd8, 0x30), (PlayerWaterHeightChecker*)field<s32>(bd8, 0x34), (PlayerStatue*)field<s32>(bd8, 0x38), (IUsePlayerHipDropLand*)field<s32>(bd8, 0x3C));
        newParts = partsMem;
    }
    mParts = (PlayerParts*)newParts;
    s32 property = field<s32>(newParts, 0x0);
    sead::Vector3f* trans = &al::getTrans(this);
    field<s32>(property, 0x0) = bits(trans->x);
    field<s32>(property, 0x4) = bits(trans->y);
    field<s32>(property, 0x8) = bits(trans->z);
    mParts->mProperty->setFrontVec(*(sead::Vector3f*)((s32)bd8 + 0x84));
    mParts->mProperty->setUpVec(*(sead::Vector3f*)((s32)bd8 + 0x90));
    PlayerParts* parts = mParts;
    void* p28 = operator new(8);
    if (p28) {
        field<s32>(p28, 0x0) = (s32)data_003A8C64;
        field<s32>(p28, 0x4) = (s32)this;
    }
    parts->mAfterMoveUpdater = (PlayerAfterMoveUpdater*)p28;
    mParts->setDamageListener(&((IUsePlayerDamage&)*this));
    mInput->mCollision = mParts->mCollision;
    PlayerModelHideRequest* bindHideRequest = mModelHideRequester->createRequest();
    void* newBindPuppet = operator new(64);
    void* bindPuppetMem = newBindPuppet;
    if (bindPuppetMem) {
        PlayerAttack* playerAttack = mParts->mAttack;
        PlayerParts* parts2 = mParts;
        PlayerInput* input2 = mInput;
        f32 wearBox = flt((s32)parts2->mWearBox);
        field<s32>(bd8, 0x8) = (s32)parts2->mCollision;
        field<s32>(bd8, 0xC) = (s32)playerAttack;
        field<s32>(bd8, 0x10) = (s32)(input2 ? &((IUsePlayerInputFrame&)*input2) : NULL);
        field<f32>(bd8, 0x14) = wearBox;
        s32 modelHolder2 = (s32)mModelHolder;
        PlayerDamageJudge* damageJudge = parts2->mDamageJudge;
        if (modelHolder2 != 0) modelHolder2 += 0xC;
        field<s32>(bd8, 0x0) = modelHolder2;
        field<s32>(bd8, 0x4) = (s32)input2;
        newBindPuppet = bindPuppetMem;
        new (newBindPuppet) PlayerBindPuppet(parts2->mProperty, mSound, mAnimator, damageJudge, bindHideRequest, (IUsePlayerSilhouetteHide*)field<s32>(bd8, 0x0), (PlayerInput*)field<s32>(bd8, 0x4), (PlayerCollision*)field<s32>(bd8, 0x8), (PlayerAttack*)field<s32>(bd8, 0xC), (IUsePlayerInputFrame*)field<s32>(bd8, 0x10), (PlayerWearBox*)field<s32>(bd8, 0x14));
    }
    mBindPuppet = (PlayerBindPuppet*)newBindPuppet;
    field<s32>(bindPuppetInfo, 0x4) = (s32)newBindPuppet;
    void* newFireBallHolder = operator new(0xC);
    void* fireBallHolderMem = newFireBallHolder;
    if (fireBallHolderMem) {
        void* newFireBallCreator = operator new(16);
        void* fireBallCreatorMem = newFireBallCreator;
        if (fireBallCreatorMem) {
            newFireBallCreator = fireBallCreatorMem;
            new (newFireBallCreator) PlayerFireBallCreator(mParts->mProperty, mModelHolder->mModels[2], (al::ActorInitInfo*)&info);
        }
        new (fireBallHolderMem) PlayerThrowObjPool(2, (PlayerFireBallCreator*)newFireBallCreator);
        newFireBallHolder = fireBallHolderMem;
    }
    mFireBallHolder = (PlayerThrowObjPool*)newFireBallHolder;
    field<s32>(fireBallShooter, 0x4) = (s32)newFireBallHolder;
    void* newBoomerang = operator new(16);
    void* boomerangMem = newBoomerang;
    if (boomerangMem) {
        new (boomerangMem) PlayerBoomerangThrower(mModelHolder->mModels[4], info, mParts->mProperty);
        newBoomerang = boomerangMem;
    }
    mBoomerang = (PlayerBoomerangThrower*)newBoomerang;
    field<s32>(boomerangShooter, 0x4) = (s32)newBoomerang;
    void* newFigureBlinker = operator new(0x18);
    void* figureBlinkerMem = newFigureBlinker;
    if (figureBlinkerMem) {
        newFigureBlinker = figureBlinkerMem;
        new (newFigureBlinker) PlayerFigureBlinker(mParts->mFigureStatus, mModelHolder);
    }
    mFigureBlinker = (PlayerFigureBlinker*)newFigureBlinker;
    ((PlayerFigureBlinker*)newFigureBlinker)->init();
    void* newStateInfo = operator new(32);
    void* stateInfoMem = newStateInfo;
    if (stateInfoMem) {
        PlayerParts* parts3 = mParts;
        new (stateInfoMem) PlayerStateInfo(parts3, parts3->mActionGraph, parts3->mCollision, mFigureBlinker, mParts->mAttack);
        newStateInfo = stateInfoMem;
    }
    mStateInfo = (PlayerStateInfo*)newStateInfo;
    mSoundNameWithMaterial->mCollision = mParts->mCollision;
    PlayerModelHideRequest* blinkHideRequest = mModelHideRequester->createRequest();
    void* newInvincibleBlinker = operator new(0x1C);
    void* invincibleBlinkerMem = newInvincibleBlinker;
    if (invincibleBlinkerMem) {
        PlayerDamageInvalidTimer* damageInvalidTimer = mParts->mDamageInvalidTimer;
        PlayerParts* parts4 = mParts;
        PlayerStateInfo* stateInfo = mStateInfo;
        PlayerFigureStatus* figureStatus = parts4->mFigureStatus;
        field<s32>(bd8, 0x0) = (s32)blinkHideRequest;
        newInvincibleBlinker = invincibleBlinkerMem;
        new (newInvincibleBlinker) PlayerInvincibleBlinker(damageInvalidTimer, mFigureBlinker, parts4->mSuperStar, stateInfo, figureStatus, (PlayerModelHideRequest*)field<s32>(bd8, 0x0));
    }
    mInvincibleBlinker = (PlayerInvincibleBlinker*)newInvincibleBlinker;
    void* newWaterEffect = operator new(0x28);
    void* waterEffectMem = newWaterEffect;
    if (waterEffectMem) {
        new (waterEffectMem) PlayerWaterEffect(mParts->mProperty, info, mWaterHeightChecker);
        newWaterEffect = waterEffectMem;
    }
    mWaterEffect = (PlayerWaterEffect*)newWaterEffect;
    mMoveEffect->mAnimator = mAnimator;
    mMoveEffect->mEffect = mEffect;
    mMoveEffect->mSound = mSound;
    mMoveEffect->mModelHolder = mModelHolder;
    mParts->mWearBox->mPlayerSensor = mBodySensor;
    createCollisionMsgSenders();
    al::initActorModel(this, info, playerInfo.mArchiveNames->mSuper, 5, playerInfo.mAnimArchiveNames->mAnim);
    al::initActorEffectKeeper(this, info, "PlayerHitReaction");
    al::initActorActionKeeper(this, playerInfo.mArchiveNames->mSuper, NULL, "ActorHitReactionCtrlPlayer");
    al::initExecutorPlayer(this, info);
    al::invalidateClipping(this);
    updateHitSensors();
    makeActorAppeared();
    mParts->init();
    bool isUseFootPrint = rp::isExistFootPrint();
    if (isUseFootPrint) {
        mFootPrint = new FootPrintController(this, "MarioAnimation", NULL);
        mFootPrintRaccoonDog = new FootPrintController(this, "MarioAnimation", mFootPrint);
        field<s32>(bd8, 0x4) = (s32)bd8 + 0xC;
        field<s32>(bd8, 0x8) = 64;
        s32 i = 0;
        field<u8>(bd8, 0x4B) = 0;
        field<u8>(bd8, 0xC) = 0;
        field<s32>(bd8, 0x0) = (s32)data_003D9D0C;
        s32 footPrintNum = rp::getFootPrintNum();
        if (footPrintNum != 0) {
            do {
                const char* animName = rp::getFootPrintAnimName(i);
                const char* animType = rp::getFootPrintAnimType(i);
                const char* modelName = rp::getFootPrintModelName(i);
                const char* materialName = rp::getFootPrintMaterialName(i);
                mFootPrint->addModel(info, materialName, modelName, animType, animName);
                ((sead::BufferedSafeString*)bd8)->format("%sRaccoonDog", rp::getFootPrintModelName(i));
                const char* animName2 = rp::getFootPrintAnimName(i);
                const char* animType2 = rp::getFootPrintAnimType(i);
                const char* raccoonDogModelName = ((sead::SafeString*)bd8)->cstr();
                const char* materialName2 = rp::getFootPrintMaterialName(i);
                mFootPrintRaccoonDog->addModel(info, materialName2, raccoonDogModelName, animType2, animName2);
                i++;
                footPrintNum2 = rp::getFootPrintNum();
            } while ((u32)footPrintNum2 > (u32)i);
        }
    }
}

void PlayerActor::control()
{
    sead::Matrix34f cameraPose;
    sead::Matrix34f cameraPoseCopy;
    FootPrintController* footPrint;
    bool isOnGround;
    invertMatrix(&cameraPose, &mCamera->mMatrix);
    mInput->update(cameraPose);
    nn::math::MTX34Copy(&cameraPoseCopy, &cameraPose);
    mCameraPosition->update(cameraPoseCopy);
    mIsDamaged = false;
    mParts->update();
    mStateInfo->update();
    PlayerStateInfo* stateInfo = mStateInfo;
    if (stateInfo->isSwim() || stateInfo->isSwimSurface()) {
        PlayerTrampleCombo* trampleCombo = mTrampleCombo;
        trampleCombo->reset();
    }
    PlayerStateInfo* stateInfo2 = mStateInfo;
    if (stateInfo2->isBindAction()) {
        PlayerTrampleCombo* trampleCombo2 = mTrampleCombo;
        trampleCombo2->reset();
    }
    PlayerCollision* collision = mParts->mCollision;
    if (collision->isOnGround()) {
        PlayerTrampleCombo* trampleCombo3 = mTrampleCombo;
        trampleCombo3->reset();
    }
    PlayerSuperStar* superStar = mParts->mSuperStar;
    if (!superStar->isActive()) {
        PlayerInvincibleCombo* invincibleCombo = mInvincibleCombo;
        invincibleCombo->reset();
    }
    mWaterEffect->update();
    mSound->update();
    updatePose();
    mFigureBlinker->update();
    mInvincibleBlinker->update();
    updateHitSensors();
    PlayerConst* playerConst = rp::getPlayerConst();
    if (mIsTailAttack != 0) {
        s32 tailAttackStartFrame = playerConst->getTailAttackStartFrame();
        if (tailAttackStartFrame != mTailAttackFrame) {
            s32 tailAttackStartFrame2_ = playerConst->getTailAttackStartFrame();
            s32 tailAttackFrame = playerConst->getTailAttackFrame();
            if ((u32)(tailAttackStartFrame2_ + tailAttackFrame) <= (u32)mTailAttackFrame) {
                mTailAttackFlags &= ~1;
                mIsTailAttack = 0;
            }
        } else {
            mTailAttackFlags |= 1;
        }
        mTailAttackFrame++;
    }
    if (mTailAttackFlags == 0) {
        al::invalidateHitSensor(this, "TailAttack");
    } else {
        al::validateHitSensor(this, "TailAttack");
    }
    updateLookAt();
    mAnimator->update();
    mModelHideRequester->update();
    mMoveEffect->update();
    if (!mParts->mFigureStatus->isRaccoonDog()) {
        footPrint = mFootPrint;
        if (!footPrint) goto LA4;
    } else {
        footPrint = mFootPrintRaccoonDog;
        if (!footPrint) goto LA4;
    }
    footPrint->update();
LA4:;
    PlayerWearBox* wearBox = mParts->mWearBox;
    if (!wearBox->isWear()) {
        mTailOffset.x = 0.0f;
        mTailOffset.y = 0.0f;
        mTailOffset.z = 0.0f;
    } else {
        f32 tailOffsetX = sWearBoxTailOffset.x;
        f32 tailOffsetY = sWearBoxTailOffset.y;
        mTailOffset.z = sWearBoxTailOffset.z;
        mTailOffset.x = tailOffsetX;
        mTailOffset.y = tailOffsetY;
    }
    PlayerCollision* collision2 = mParts->mCollision;
    isOnGround = collision2->isOnGround();
    PlayerModelHolder* modelHolder = mModelHolder;
    PlayerModel* model = modelHolder->mModels[modelHolder->mFigure];
    if (!isOnGround) {
        rp::setShadowSizeRateInAir(model);
        return;
    }
    rp::setShadowSizeRateOnGround(model);
}

void PlayerActor::endPuppet()
{
    mIsPuppet = false;
    mParts->mActionResetter->reset();
    PlayerInput* input = mInput;
    input->resetTriggerFrames();
}

void PlayerActor::movement()
{
    sead::Vector3f zeroVelocity;
    if (mIsPuppet) {
        updatePose();
        mParts->mFigureStatus->update();
        mParts->updateCollisionSize();
        mFigureBlinker->update();
        updateLookAt();
        updateHitSensors();
        al::updateHitSensors(this);
        PlayerCollision* collision = mParts->mCollision;
        collision->clear();
        mParts->mTrigger->clearSensorTrigger();
        mParts->mTrigger->clearCollisionTrigger();
        return;
    }
    PlayerStateInfo* stateInfo = mStateInfo;
    if (stateInfo->isBlinkFigure()) {
        al::HitSensor* bindSensor = mBindSensor;
        if (!bindSensor || !al::sendMsg62(bindSensor, mBodySensor)) {
            zeroVelocity.x = 0.0f;
            zeroVelocity.y = 0.0f;
            zeroVelocity.z = 0.0f;
            al::setVelocity(this, zeroVelocity);
            mParts->mFigureStatus->update();
            mFigureBlinker->update();
            updateLookAt();
            mAnimator->update();
            mModelHolder->invalidateMovement();
            return;
        }
    }
    mModelHolder->validateMovement();
    al::LiveActor::movement();
}

static f32 clampRate(f32 rate, f32 minRate, f32 maxRate)
{
    if (rate < minRate) return minRate;
    if (rate > maxRate) return maxRate;
    return rate;
}

void PlayerSound::update()
{
    PlayerModel* model = mModelHolder->mModels[mModelHolder->mFigure];
    f32 frame = al::getSklAnimFrame(model, 0);
    f32 frameRate = al::getSklAnimFrameRate(model, 0);
    PlayerConst* playerConst = rp::getPlayerConst();
    if (!al::isEqualString(al::getPlayingActionName(model), "Move") && !al::isEqualString(al::getPlayingActionName(model), "LuigiMove")) {
        mLastMoveFrame = -1.0f;
    } else {
        f32 pitch;
        f32 volume;
        if (mInput->isHoldDash()) {
            pitch = clampRate(playerConst->getDashSePitchOffset() + (data_003EFAD8 + frameRate * data_003EFADC), 0.3f, 2.0f);
            volume = clampRate(playerConst->getDashSeVolumeOffset() + (data_003EFAD0 + frameRate * data_003EFAD4), 0.0f, 2.0f);
        } else {
            pitch = clampRate(data_003EFAD8 + frameRate * data_003EFADC - playerConst->getWalkSePitchOffset(), 0.3f, 2.0f);
            volume = clampRate(playerConst->getWalkSeVolumeRate() * (data_003EFAD0 + frameRate * data_003EFAD4), 0.0f, 2.0f);
        }

        if (isPassFrame(0)) {
            al::startSeByNameWithPitchAndVolume(model, "SePmFootNoteR", pitch, volume);
        } else if (isPassFrame(15)) {
            al::startSeByNameWithPitchAndVolume(model, "SePmFootNoteL", pitch, volume);
        } else if (isPassFrame(5)) {
            al::startSeByNameWithPitchAndVolume(model, "SePmFootNoteRAdd", pitch, volume);
        } else if (isPassFrame(20)) {
            al::startSeByNameWithPitchAndVolume(model, "SePmFootNoteLAdd", pitch, volume);
        }
        mLastMoveFrame = frame;
    }

    mIsInWater = al::isInWater(al::getTrans(model));
    if (mIsInWater) al::holdSeByName(model, "SeAtLvInWater", 2);
    rp::setBgmInWater(mIsInWater);
    if (mIsInWater != mIsInWaterBefore) {
        if (al::isExistSceneAudio()) {
            al::WaterSoundModifier* soundModifier = al::getSceneAudio()->mSoundModifier;
            if (soundModifier) soundModifier->setInWater(mIsInWater);
        }
        mIsInWaterBefore = mIsInWater;
    }
}

bool PlayerInput::calcStickDirs(sead::Vector3f* frontDir, sead::Vector3f* sideDir, const sead::Matrix34f& cameraPose)
{
    sead::Vector3f upVec;
    sead::Vector3f cameraSideDir;
    s32 isValid;
    al::LiveActor* actor = mActor;
    if (!actor || !al::isInAreaObj("StickFixArea", al::getTrans(actor))) {
        cameraSideDir.x = cameraPose.m[0][0];
        cameraSideDir.y = cameraPose.m[1][0];
        cameraSideDir.z = cameraPose.m[2][0];
        upVec.x = 0.0f;
        upVec.y = 1.0f;
        upVec.z = 0.0f;
        crossProduct(frontDir, &upVec, &cameraSideDir);
        f32 frontX = frontDir->x;
        if (-0.001f <= frontX && frontX <= 0.001f) {
            f32 frontY = frontDir->y;
            if (-0.001f <= frontY && frontY <= 0.001f) {
                f32 frontZ = frontDir->z;
                if (-0.001f <= frontZ && frontZ <= 0.001f) {
                    isValid = 0;
                    return isValid;
                }
            }
        }
        al::normalize(frontDir);
        crossProduct(sideDir, frontDir, &upVec);
        al::normalize(sideDir);
    } else {
        al::AreaObj* areaObj = al::findAreaObj("StickFixArea", al::getTrans(mActor));
        sideDir->x = areaObj->mBaseMtx.m[0][0];
        sideDir->y = areaObj->mBaseMtx.m[1][0];
        sideDir->z = areaObj->mBaseMtx.m[2][0];
        al::normalize(sideDir);
        frontDir->x = areaObj->mBaseMtx.m[0][2];
        frontDir->y = areaObj->mBaseMtx.m[1][2];
        frontDir->z = areaObj->mBaseMtx.m[2][2];
        al::normalize(frontDir);
        frontDir->x = -frontDir->x;
        frontDir->y = -frontDir->y;
        frontDir->z = -frontDir->z;
    }
    isValid = 1;
    return isValid;
}

// Works out where the stick and the buttons take the player, seen from the camera.
void PlayerInput::update(const sead::Matrix34f& cameraPose)
{
    sead::Vector3f correctedMove;
    sead::Vector3f correctedSideMoveTmp;
    sead::Vector3f correctedFrontMoveTmp;
    sead::Vector3f rawMove;
    sead::Vector3f sideMoveTmp;
    sead::Vector3f correctedFrontMove;
    sead::Vector3f frontMoveTmp;
    sead::Vector3f frontMove;
    sead::Vector3f cameraDir;
    sead::Vector3f correctedSideMove;
    sead::Vector3f sideMove;
    PlayerCollisionHit hit;
    sead::Vector2f stick;
    sead::Vector3f frontDir;
    sead::Vector3f sideDir;
    PlayerCollisionHitIterator hitIter;
    al::LiveActor* actor2;
    PlayerInput* playerInput;
    f32 alongWallRate2;
    cameraDir.x = cameraPose.m[0][2];
    cameraDir.y = cameraPose.m[1][2];
    cameraDir.z = cameraPose.m[2][2];
    cameraDir.setMul(cameraDir, -1.0f);
    cameraDir.y = 0.0f;
    if (al::normalizeOrZero(&cameraDir)) {
        cameraDir.x = cameraPose.m[0][1];
        cameraDir.y = cameraPose.m[1][1];
        cameraDir.z = cameraPose.m[2][1];
        cameraDir.y = 0.0f;
        al::normalizeOrZero(&cameraDir);
    }
    s32 alongWallFrame = mAlongWallFrame;
    if (alongWallFrame != 0) mAlongWallFrame = alongWallFrame - 1;
    PlayerCollision* collision = mCollision;
    if (collision) {
        hitIter.init(collision);
        if (!hitIter.isEnd()) {
            for (;;) {
                if (hitIter.isCollided()) {
                    hit.mNormal.x = 0.0f;
                    hit.mNormal.y = 0.0f;
                    hit.mNormal.z = 0.0f;
                    hit.mFloorCode = 0;
                    hit.mWallCode = 0;
                    hit.mSoundCode = 0;
                    hit.mCollisionParts = NULL;
                    hitIter.get(&hit);
                    if ((u32)(s32)(s32)0xBF7F069E <= (u32)bits(hit.mNormal.x * cameraDir.x + hit.mNormal.y * cameraDir.y + hit.mNormal.z * cameraDir.z)) break;
                }
                hitIter.next();
                if (hitIter.isEnd()) goto L54;
            }
            mAlongWallFrame = 0xA;
        }
    }
L54:;
    al::LiveActor* actor = mActor;
    if (actor && al::isInAreaObj("PlayerAlongWallArea", al::getTrans(actor))) {
        mAlongWallFrame = 0xA;
    } else if (mAlongWallFrame == 0) {
        f32 alongWallRate = mAlongWallRate;
        f32 newAlongWallRate = alongWallRate - alongWallRate * 0.1f;
        mAlongWallRate = newAlongWallRate;
        if (newAlongWallRate >= 0.005f) goto L70;
        mAlongWallRate = 0.0f;
        goto L70;
    }
    alongWallRate2 = mAlongWallRate;
    mAlongWallRate = alongWallRate2 + (1.0f - alongWallRate2) * 0.1f;
L70:;
    if (mIsInvalidUntilOnGround) {
        PlayerCollision* collision2 = mCollision;
        if (collision2 && !collision2->isOnGround()) goto L86;
        mIsInvalidUntilOnGround = false;
    }
    actor2 = mActor;
    if (!actor2 || !rp::isInPlayerControlOffArea(al::getTrans(actor2))) {
        if (mInvalidFrame != 0) {
            clear();
            mInvalidFrame--;
            return;
        }
        if (!mIsValidJump) {
            mIsHoldJump = false;
            resetTriggerFrames();
        } else if (rp::isPadTriggerJump(0)) {
            mIsHoldJump = true;
            mJumpTriggerFrame = 0;
        } else {
            bool isHoldJump = rp::isPadHoldJump(0);
            u32 jumpTriggerFrame = mJumpTriggerFrame;
            mIsHoldJump = isHoldJump;
            mJumpTriggerFrame = (s32)jumpTriggerFrame + 1;
        }
        mIsTriggerSquat = rp::isPadTriggerSquat(0);
        mIsHoldSquat = rp::isPadHoldSquat(0);
        mIsTriggerStatue = rp::isPadTriggerStatue(0);
        mIsHoldStatue = rp::isPadHoldStatue(0);
        mIsTriggerDash = rp::isPadTriggerXY(0);
        mIsHoldDash = rp::isPadHoldDash(0);
        mIsTriggerThrow = rp::isPadTriggerXY(0);
        mIsTriggerTailAttack = rp::isPadTriggerXY(0);
        mIsTriggerPaddle = rp::isPadTriggerJump(0);
        mIsHoldPaddle = rp::isPadHoldJump(0);
        mIsHoldLR = rp::isPadHoldLR(0);
        mIsTriggerLR = rp::isPadTriggerLR(0);
        if (rp::isPadTriggerAction(0)) {
            mIsHoldAction = true;
            mActionTriggerFrame = 0;
        } else {
            bool isHoldAction = rp::isPadHoldAction(0);
            u32 actionTriggerFrame = mActionTriggerFrame;
            mIsHoldAction = isHoldAction;
            mActionTriggerFrame = (s32)actionTriggerFrame + 1;
        }
        mMoveInput = sead::Vector3f::zero;
        stick = al::getPadLeftStick(0);
        playerInput = (PlayerInput*)calcStickDirs(&frontDir, &sideDir, cameraPose);
        if (!playerInput) return;
        frontMoveTmp.setMul(frontDir, stick.y);
        frontMove = frontMoveTmp;
        sideMoveTmp.setMul(sideDir, stick.x);
        sideMove = sideMoveTmp;
        rawMove.setAdd(frontMove, sideMove);
        f32 rawMoveX = rawMove.x;
        f32 rawMoveY = rawMove.y;
        f32 rawMoveZ = rawMove.z;
        correctedSideMove.x = rawMoveX;
        mRawMoveInput.x = rawMoveX;
        mRawMoveInput.y = rawMoveY;
        mRawMoveInput.z = rawMoveZ;
        mStick.x = stick.x;
        mStick.y = stick.y;
        correctStick(&stick);
        correctedFrontMoveTmp.setMul(frontDir, stick.y);
        correctedFrontMove = correctedFrontMoveTmp;
        correctedSideMoveTmp.setMul(sideDir, stick.x);
        correctedSideMove = correctedSideMoveTmp;
        correctedMove.setAdd(correctedFrontMove, correctedSideMove);
        f32 moveX = correctedMove.x;
        f32 moveY = correctedMove.y;
        f32 moveZ = correctedMove.z;
        sideMove.x = moveX;
        mMoveInput.x = moveX;
        mMoveInput.y = moveY;
        mMoveInput.z = moveZ;
        f32 moveInputX = mMoveInput.x;
        f32 moveInputY = mMoveInput.y;
        if (__builtin_sqrtf(moveInputX * moveInputX + moveInputY * moveInputY + moveZ * moveZ) <= 0.1f) {
            mIsMove = false;
        } else {
            mIsMove = true;
        }
        return;
    }
L86:;
    playerInput = this;
    playerInput->clear();
}

void PlayerTrigger::clearSensorTrigger()
{
    unk0 = 0;
}

void PlayerTrigger::clearCollisionTrigger()
{
    unk4 = 0;
}

PlayerTrigger::PlayerTrigger()
{
    unk0 = 0;
    unk4 = 0;
}

void PlayerAnimator::update()
{
    sead::Vector3f cameraLookDir;
    s32 string[2];
    sead::Vector3f sideDir;
    const char* faceAnimName;
    PlayerModel* faceModel;
    if (!mIsPlayingSubAnim) {
        mAnimFrameCtrl->updateFromActor(mActor);
    } else {
        mAnimFrameCtrl->update();
    }
    al::calcSideDir(&sideDir, mActor);
    al::calcCameraLookDir(&cameraLookDir);
    mIsUseReverseAnim = sideDir.x * cameraLookDir.x + sideDir.y * cameraLookDir.y + sideDir.z * cameraLookDir.z >= 0.57357645f ? 1 : 0;
    new (((sead::SafeString*)string)) sead::SafeString("Move");
    bool isMove = isAnim((*(sead::SafeString*)string));
    s32 isPlayingMove = isMove && !mIsPlayingSubAnim ? 1 : 0;
    if (isPlayingMove != 0) {
        PlayerModelHolder* modelHolder = mModelHolder;
        PlayerModel* model = modelHolder->mModels[modelHolder->mFigure];
        if (mBlendWeight[3] <= 0.8f) {
            bool isBlink = al::isMtpAnimPlaying(model, "Blink");
            if (isBlink) return;
            PlayerModelHolder* modelHolder2 = mModelHolder;
            faceAnimName = "Blink";
            faceModel = modelHolder2->mModels[modelHolder2->mFigure];
        } else {
            bool isSmile = al::isMtpAnimPlaying(model, "Smile");
            if (isSmile) return;
            PlayerModelHolder* modelHolder3 = mModelHolder;
            faceAnimName = "Smile";
            faceModel = modelHolder3->mModels[modelHolder3->mFigure];
        }
        al::startMtpAnim(faceModel, faceAnimName);
    }
}

PlayerProperty::PlayerProperty()
{
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mFrontVec.x = 0.0f;
    mFrontVec.y = 0.0f;
    mFrontVec.z = 1.0f;
    mUpVec.x = 0.0f;
    mUpVec.y = 1.0f;
    mUpVec.z = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mGravity.x = 0.0f;
    mGravity.y = -1.0f;
    mGravity.z = 0.0f;
    mOppositeGravity.x = 0.0f;
    mOppositeGravity.y = 1.0f;
    mOppositeGravity.z = 0.0f;
    makeIdentity(&mModelLocalMtx);
}

// Shows a foot print of the model that belongs to the ground's material and hides the oldest when there are too many.
// Shows a foot print of the model that belongs to the ground's material and hides the oldest when there are too many.
void FootPrintController::put(const sead::Vector3f& offset)
{
    sead::Quatf slopeQuat;
    sead::Vector3f arrowTmp;
    sead::Vector3f printPosTmp;
    sead::Vector3f frontOffsetTmp;
    sead::Vector3f upPosTmp;
    sead::Vector3f downDir;
    sead::Vector3f sidePosTmp;
    sead::Vector3f upOffsetTmp;
    sead::Vector3f sidePos;
    sead::Vector3f upPos;
    sead::Vector3f frontOffset;
    sead::Vector3f printPos;
    sead::Matrix34f printMtx;
    sead::Vector3f upOffset;
    sead::Vector3f arrow;
    sead::Vector3f upDir;
    sead::Matrix34f slopeMtx;
    sead::Vector3f sideOffset;
    sead::Vector3f sideOffsetTmp;
    sead::Vector3f frontDir;
    sead::Matrix34f actorMtx;
    sead::Vector3f sideDir;
    void* oldestPrint;
    al::calcSideDir(&sideDir, mActor);
    al::calcUpDir(&upDir, mActor);
    al::calcFrontDir(&frontDir, mActor);
    sead::Vector3f* actorTrans = &al::getTrans(mActor);
    sideOffsetTmp.setMul(sideDir, offset.x);
    f32 sideOffsetY = sideOffsetTmp.y;
    f32 sideOffsetZ = sideOffsetTmp.z;
    sideOffset.x = sideOffsetTmp.x;
    sideOffset.y = sideOffsetY;
    sideOffset.z = sideOffsetZ;
    sidePosTmp.setAdd(*actorTrans, sideOffset);
    f32 sidePosY = sidePosTmp.y;
    f32 sidePosZ = sidePosTmp.z;
    sidePos.x = sidePosTmp.x;
    sidePos.y = sidePosY;
    sidePos.z = sidePosZ;
    upOffsetTmp.setMul(upDir, offset.y + 5.0f);
    upOffset = upOffsetTmp;
    upPosTmp.setAdd(sidePos, upOffset);
    upPos = upPosTmp;
    frontOffsetTmp.setMul(frontDir, offset.z);
    f32 frontOffsetY = frontOffsetTmp.y;
    f32 frontOffsetZ = frontOffsetTmp.z;
    frontOffset.x = frontOffsetTmp.x;
    frontOffset.y = frontOffsetY;
    frontOffset.z = frontOffsetZ;
    printPosTmp.setAdd(upPos, frontOffset);
    f32 printPosY = printPosTmp.y;
    f32 printPosZ = printPosTmp.z;
    printPos.x = printPosTmp.x;
    printPos.y = printPosY;
    printPos.z = printPosZ;
    al::Triangle triangle;
    f32 downZ = -upDir.z;
    f32 downY = -upDir.y;
    downDir.x = -upDir.x;
    downDir.y = downY;
    downDir.z = downZ;
    arrowTmp.setMul(downDir, 100.0f);
    f32 arrowY = arrowTmp.y;
    f32 arrowZ = arrowTmp.z;
    arrow.x = arrowTmp.x;
    arrow.y = arrowY;
    arrow.z = arrowZ;
    bool isHit = al::getFirstPolyOnArrow(&arrowTmp, &triangle, printPos, arrow, NULL, NULL);
    if (isHit) {
        makeIdentity(&actorMtx);
        actorMtx.m[0][0] = sideDir.x;
        actorMtx.m[1][0] = sideDir.y;
        actorMtx.m[2][0] = sideDir.z;
        actorMtx.m[0][1] = upDir.x;
        actorMtx.m[1][1] = upDir.y;
        actorMtx.m[2][1] = upDir.z;
        actorMtx.m[0][2] = frontDir.x;
        actorMtx.m[1][2] = frontDir.y;
        actorMtx.m[2][2] = frontDir.z;
        bool isRotated = makeVectorRotation(&slopeQuat, &upDir, &triangle.getNormal(0));
        if (!isRotated) {
            makeIdentity(&slopeMtx);
        } else {
            makeRotation(&slopeMtx, &slopeQuat);
        }
        al::multMtx(&printMtx, slopeMtx, actorMtx);
        s32 isFollowPos = al::isInAreaObj("FootPrintFollowPosArea", printPos);
        s32 modelListNodeOffset = mModelListNodeOffset;
        s32 modelNode = (s32)((u8*)mModelList.mNext + -modelListNodeOffset);
        while (modelNode != (s32)((u8*)this + -mModelListNodeOffset + 0x14)) {
            s32 nextInfoNode = field<s32>(modelNode, 0x4);
            s32 infoNodeOffset = field<s32>(modelNode, 0xC);
            for (;;) {
                s32 printInfo = nextInfoNode - infoNodeOffset;
                if (printInfo == modelNode - field<s32>(modelNode, 0xC)) break;
                const char* floorMaterialName = rp::getFloorMaterialName(triangle);
                bool isSameMaterial = al::isEqualString(floorMaterialName, (const char*)field<s32>(printInfo, 0x0));
                if (isSameMaterial) {
                    al::updatePoseMtx((al::LiveActor*)field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4), &printMtx);
                    al::setTrans((al::LiveActor*)field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4), printPos);
                    field<s32>(field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4), 0x60) = (s32)(isFollowPos != 0 ? triangle.mCollisionParts : NULL);
                    s32 printModel = field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4);
                    vcall<void>(printModel, 0xC);
                    sead::PtrArrayImpl* shownPrints = mShownPrints;
                    s32 shownPrint = field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4);
                    s32 ptrNum = shownPrints->mPtrNum;
                    if (ptrNum < shownPrints->mPtrNumMax) {
                        shownPrints->mPtrs[ptrNum] = (void*)shownPrint;
                        shownPrints->mPtrNum++;
                    }
                    const char* animType = (const char*)field<s32>(printInfo, 0x4);
                    if (animType) {
                        bool isMcl = al::isEqualString("Mcl", animType);
                        if (!isMcl) {
                            bool isMtp = al::isEqualString("Mtp", (const char*)field<s32>(printInfo, 0x4));
                            if (!isMtp) {
                                bool isMts = al::isEqualString("Mts", (const char*)field<s32>(printInfo, 0x4));
                                if (!isMts) {
                                    bool isSkl = al::isEqualString("Skl", (const char*)field<s32>(printInfo, 0x4));
                                    if (!isSkl) {
                                        bool isVis = al::isEqualString("Vis", (const char*)field<s32>(printInfo, 0x4));
                                        if (isVis) al::startVisAnim((al::LiveActor*)field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4), (const char*)field<s32>(printInfo, 0x8));
                                    } else {
                                        al::startSklAnim((al::LiveActor*)field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4), (const char*)field<s32>(printInfo, 0x8), 0);
                                    }
                                } else {
                                    al::startMtsAnim((al::LiveActor*)field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4), (const char*)field<s32>(printInfo, 0x8));
                                }
                            } else {
                                al::startMtpAnim((al::LiveActor*)field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4), (const char*)field<s32>(printInfo, 0x8));
                            }
                        } else {
                            al::startMclAnim((al::LiveActor*)field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4), (const char*)field<s32>(printInfo, 0x8));
                        }
                    }
                    s32 nextIndex = field<s32>(modelNode, 0x14) + 1;
                    field<s32>(modelNode, 0x14) = nextIndex;
                    if ((u32)nextIndex >= 16) field<s32>(modelNode, 0x14) = 0;
                    sead::PtrArrayImpl* shownPrints2 = mShownPrints;
                    s32 ptrNum2 = shownPrints2->mPtrNum;
                    if (ptrNum2 >= shownPrints2->mPtrNumMax) {
                        if (ptrNum2 <= 0) {
                            oldestPrint = NULL;
                        } else {
                            void** ptrs = shownPrints2->mPtrs;
                            oldestPrint = *ptrs;
                            moveMemory(ptrs, &ptrs[1], (ptrNum2 << 2) - 4);
                            shownPrints2->mPtrNum--;
                        }
                        vcall<void>(oldestPrint, 0x14);
                    }
                }
                nextInfoNode = field<s32>(printInfo, infoNodeOffset + 0x4);
            }
            modelNode = field<s32>(modelListNodeOffset, modelNode + 0x4) - modelListNodeOffset;
        }
    }
}

void FootPrintController::addModel(const al::ActorInitInfo& info, const char* materialName, const char* modelName, const char* animType, const char* animName)
{
    void* newModelNode;
    s32 modelListNodeOffset = mModelListNodeOffset;
    sead::ListNode* modelNode = (sead::ListNode*)((u8*)mModelList.mNext + -modelListNodeOffset);
    while ((u32)(s32)modelNode != (u32)(s32)((u8*)this + -mModelListNodeOffset + 0x14)) {
        if (al::isEqualString((const char*)field<s32>(modelNode, 0x10), modelName)) {
            void* newInfo = operator new(0x14);
            if (newInfo) {
                field<s32>(newInfo, 0x0) = (s32)materialName;
                field<s32>(newInfo, 0x4) = (s32)animType;
                field<s32>(newInfo, 0x8) = (s32)animName;
                field<s32>(newInfo, 0xC) = 0;
                field<s32>(newInfo, 0x10) = 0;
            }
            modelNode->insertFront((sead::ListNode*)((u8*)newInfo + field<s32>(modelNode, 0xC)));
            field<s32>(modelNode, 0x8)++;
            return;
        }
        modelNode = (sead::ListNode*)(field<s32>(modelNode, modelListNodeOffset + 0x4) - modelListNodeOffset);
    }
    void* modelNodeMem = operator new(0x24);
    if (!modelNodeMem) {
        newModelNode = NULL;
    } else {
        newModelNode = modelNodeMem;
        field<s32>(modelNodeMem, 0x4) = (s32)modelNodeMem;
        field<s32>(modelNodeMem, 0x8) = 0;
        field<s32>(modelNodeMem, 0xC) = -1;
        field<s32>(modelNodeMem, 0x1C) = 0;
        field<s32>(modelNodeMem, 0x0) = (s32)modelNodeMem;
        field<s32>(modelNodeMem, 0x20) = 0;
    }
    field<s32>(newModelNode, 0xC) = 0xC;
    void* firstInfo = operator new(0x14);
    if (firstInfo) {
        field<s32>(firstInfo, 0x0) = (s32)materialName;
        field<s32>(firstInfo, 0x4) = (s32)animType;
        field<s32>(firstInfo, 0x8) = (s32)animName;
        field<s32>(firstInfo, 0xC) = 0;
        field<s32>(firstInfo, 0x10) = 0;
    }
    ((sead::ListNode*)newModelNode)->insertFront((sead::ListNode*)((u8*)firstInfo + field<s32>(newModelNode, 0xC)));
    field<s32>(newModelNode, 0x8)++;
    field<s32>(newModelNode, 0x14) = 0;
    field<s32>(newModelNode, 0x10) = (s32)modelName;
    field<s32>(newModelNode, 0x18) = (s32)operator new[](64);
    for (s32 i = 0; (u32)i < 16; i++) {
        field<s32>(field<s32>(newModelNode, 0x18), i * 4) = (s32)new FootPrintModel(info, modelName, "FootPrint");
    }
    mModelList.insertFront((sead::ListNode*)((u8*)newModelNode + mModelListNodeOffset));
    mModelNum++;
}

void FootPrintController::loadActions()
{
    s32 actionName;
    mActionNumMax = mIter->getSize();
    mActionNum = mIter->getSize();
    mActions = (FootPrintAction**)operator new[](mActionNumMax << 2);
    for (s32 i = 0; (u32)i < (u32)mActionNum; i++) {
        mActions[i] = (FootPrintAction*)operator new(16);
        al::ByamlIter actionIter;
        if (mIter->tryGetIterByIndex(&actionIter, i) && actionIter.tryGetStringByKey((const char**)&actionName, "ActionName")) {
            mActions[i]->mActionName = (const char*)actionName;
            FootPrintAction* actions = mActions[i];
            al::ByamlIter timingListIter;
            if (actionIter.tryGetIterByKey(&timingListIter, "Timing")) {
                s32 timingNum = timingListIter.getSize();
                actions->mTimingNumMax = timingNum;
                actions->mTimingNum = timingNum;
                void* timings = operator new[](timingNum << 4);
                if (timings) constructArray(timings, (void*)&construct<FootPrintTiming>, 16, timingNum);
                actions->mTimings = (FootPrintTiming*)timings;
                for (s32 j = 0; (u32)j < (u32)timingNum; j++) {
                    al::ByamlIter timingIter;
                    if (timingListIter.tryGetIterByIndex(&timingIter, j)) {
                        if (!timingIter.tryGetIntByKey(&actions->mTimings[j].mFrame, "Frame")) actions->mTimings[j].mFrame = 0;
                        s32 offsetXPlace = (j << 4) + 4;
                        if (!timingIter.tryGetFloatByKey((f32*)((u8*)actions->mTimings + offsetXPlace), "OffsetX")) field<f32>(actions->mTimings, offsetXPlace) = 0.0f;
                        s32 offsetYPlace = (j << 4) + 8;
                        if (!timingIter.tryGetFloatByKey((f32*)((u8*)actions->mTimings + offsetYPlace), "OffsetY")) field<f32>(actions->mTimings, offsetYPlace) = 0.0f;
                        s32 offsetZPlace = (j << 4) + 0xC;
                        if (!timingIter.tryGetFloatByKey((f32*)((u8*)actions->mTimings + offsetZPlace), "OffsetZ")) field<f32>(actions->mTimings, offsetZPlace) = 0.0f;
                    }
                }
            }
        }
    }
}

FootPrintTiming::FootPrintTiming()
{

}

void FootPrintController::update()
{
    const char* actionName = al::getPlayingActionName(mActor);
    if (actionName) {
        const char* lastActionName = mLastActionName;
        if (!lastActionName || !al::isEqualString(lastActionName, actionName)) mLastFrame = 0.0f;
        f32 frame = al::getActionFrame(mActor);
        for (s32 i = 0; (u32)mActionNum > (u32)i; i++) {
            if (al::isEqualString(actionName, mActions[i]->mActionName)) {
                for (s32 j = 0; (u32)mActions[i]->mTimingNum > (u32)j; j++) {
                    f32 lastFrame = mLastFrame;
                    FootPrintTiming* timings = mActions[i]->mTimings;
                    f32 timingFrame = (f32)timings[j].mFrame;
                    if (lastFrame != frame) {
                        if (!(lastFrame > frame)) {
                            if (!(lastFrame <= timingFrame) || !(timingFrame < frame)) goto L3D;
                        } else if (!(lastFrame <= timingFrame) && !(frame > timingFrame)) {
                            goto L3D;
                        }
                        put(timings[j].mOffset);
                    }
                L3D:;
                }
            }
        }
        mLastActionName = actionName;
        mLastFrame = frame;
    }
}

FootPrintController::FootPrintController(al::LiveActor* actor, const char* archiveName, FootPrintController* shareWith)
{
    void* newIter;
    mActor = actor;
    mIter = NULL;
    mActionNumMax = 0;
    mActionNum = 0;
    mActions = NULL;
    mModelList.mNext = &mModelList;
    mModelNum = 0;
    mModelList.mPrev = &mModelList;
    mModelListNodeOffset = -1;
    mShownPrints = NULL;
    mLastActionName = NULL;
    mLastFrame = 0.0f;
    if (shareWith) {
        mShownPrints = shareWith->mShownPrints;
    } else {
        void* newShownPrints = operator new(0x4C);
        if (newShownPrints) {
            field<s32>(newShownPrints, 0x0) = 0;
            field<s32>(newShownPrints, 0x4) = 0;
            field<s32>(newShownPrints, 0x8) = 0;
            ((sead::PtrArrayImpl*)newShownPrints)->setBuffer(16, (u8*)newShownPrints + 0xC);
        }
        mShownPrints = (sead::PtrArrayImpl*)newShownPrints;
    }
    if (!archiveName) {
        if (!al::isExistModelResourceYaml(mActor, data_003EFA8C, NULL)) goto L4E;
        newIter = operator new(8);
        void* iterMem = newIter;
        if (iterMem) {
            new (iterMem) al::ByamlIter(al::getModelResourceYaml(mActor, data_003EFA8C, NULL));
            newIter = iterMem;
        }
    } else {
        void* archiveIter = operator new(8);
        if (!archiveIter) {
            mIter = (al::ByamlIter*)archiveIter;
            goto L4E;
        }
        new (archiveIter) al::ByamlIter(al::getObjectDataByml(archiveName, data_003EFA8C));
        newIter = archiveIter;
    }
    mIter = (al::ByamlIter*)newIter;
L4E:;
    loadActions();
    mModelListNodeOffset = 0x1C;
}

bool PlayerActionGraph::isCurrentActionBind()
{
    PlayerAction* currentAction = getCurrentAction();
    return sead::IsDerivedFrom<PlayerActionBind>(currentAction) ? 1 : 0;
}

void PlayerMoveDistance::update()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 z;
    PlayerProperty* property = mProperty;
    f32 x = property->mPosition.x;
    f32 y = property->mPosition.y;
    vector2.z = property->mPosition.z;
    vector2.x = x;
    vector2.y = y;
    if (mIsReset) {
        z = vector2.z;
        mPosition.x = x;
        mPosition.y = y;
        mPosition.z = z;
        mIsReset = false;
    }
    vector.setSub(vector2, mPosition);
    mMoveDistance = vector;
    mPosition = vector2;
}

void PlayerActor::updateLookAt()
{
    if (!mLookAtSensor || !isLostLookAtTarget()) {
        if (mLookAtFrame >= 0x14) {
            mLookAtController->invalidateKeepOutOfView();
            goto L18;
        }
    } else {
        mLookAtSensor = NULL;
        mLookAtFrame = -1;
    }
    mLookAtController->validateKeepOutOfView();
L18:;
    PlayerLookAtController* lookAtController = mLookAtController;
    if (mLookAtSensor) {
        lookAtController->activate();
        mLookAtController->setTarget(mLookAtSensor->mPosition);
        mLookAtFrame++;
        return;
    }
    if (lookAtController->mIsActive) {
        s32 i = 0;
        s32 v4 = i;
        do {
            s32 v5 = (s32)((u8*)lookAtController->mModelHolder + i * 4);
            i++;
            field<u8>(field<s32>(v5, 0x34), 0x20) = v4;
        } while ((u32)i < 7);
    }
}

void PlayerLookAtController::validateKeepOutOfView()
{
    s32 i = 0;
    do {
        s32 v = (s32)((u8*)mModelHolder + i * 4);
        i++;
        field<u8>(field<s32>(v, 0x34), 0x21) = 1;
    } while ((u32)i < 7);
}

void PlayerLookAtController::activate()
{
    mIsActive = true;
}

void PlayerLookAtController::invalidateKeepOutOfView()
{
    s32 i = 0;
    s32 v = i;
    do {
        s32 v2 = (s32)((u8*)mModelHolder + i * 4);
        i++;
        field<u8>(field<s32>(v2, 0x34), 0x21) = v;
    } while ((u32)i < 7);
}

void PlayerLookAtController::setTarget(const sead::Vector3f& target)
{
    al::JointLookAtController* isActive = (al::JointLookAtController*)mIsActive;
    if (isActive) {
        for (s32 i = 0; (u32)i < 7; i++) {
            isActive = mModelHolder->mLookAtControllers[i];
            isActive->setTargetPos(target);
        }
    }
}

PlayerLookAtController::PlayerLookAtController()
{
    mIsActive = false;
    mModelHolder = NULL;
}

// Takes the first node whose condition is met.
void PlayerActionGraph::findNextNode()
{
    mNextNode = NULL;
    sead::ListNode* next = mCurrentNode->mEdgeList.mNext;
    for (;;) {
        if (next != &mCurrentNode->mEdgeList) {
            s32 condition = field<s32>(field<s32>(next, 0x8), 0x10);
            if (vcall<s32>(condition, 0x8) != 0) break;
            next = next->mNext;
            continue;
        }
        return;
    }
    mNextNode = (PlayerActionNode*)field<s32>(field<s32>(next, 0x8), 0x14);
}

void PlayerParts::init()
{
    mActionGraph->init();
}

void PlayerActionGraph::init()
{
    PlayerActionNode* currentNode = mCurrentNode;
    if (currentNode && mIsNeedSetup) {
        PlayerAction* action = currentNode->mAction;
        vcall<void>(action, 0x14);
        sead::ListNode* next = mCurrentNode->mEdgeList.mNext;
        while (next != &mCurrentNode->mEdgeList) {
            s32 condition = field<s32>(field<s32>(next, 0x8), 0x10);
            vcall<void>(condition, 0xC);
            next = next->mNext;
        }
        mIsNeedSetup = false;
    }
}

void PlayerActionGraph::moveCollision()
{
    PlayerAction* action = mCurrentNode->mAction;
    vcall<void>(action, 0xC);
}

void PlayerActionGraph::move()
{
    PlayerAction* action = mCurrentNode->mAction;
    vcall<void>(action, 0x10);
}

PlayerActionGraph::PlayerActionGraph()
{
    mCurrentNode = NULL;
    mIsNeedSetup = true;
    mNextNode = NULL;
}

void PlayerBinder::update()
{
    s32 interval = mInterval;
    if (interval != 0) {
        mInterval = interval - 1;
    } else {
        PlayerAction* action = mActionGraph->mCurrentNode->mAction;
        if (!sead::IsDerivedFrom<PlayerActionDead>(action)) {
            IUsePlayerBind* bindable = mBindable;
            if (!bindable->tryStartBind()) return;
            mActionGraph->mNextNode = mBindNode;
            mActionGraph->tryChangeNode();
            return;
        }
    }
    IUsePlayerBind* bindable2 = mBindable;
    bindable2->clearBindableSensors();
}

void PlayerBinder::endBind()
{
    if (mActionGraph->mCurrentNode == mBindNode) {
        PlayerActionBind_8* bindEndListener = mBindEndListener;
        bindEndListener->onBindEnd();
        mActionGraph->tryChangeNode();
        mInterval = 2;
    }
}

PlayerBinder::PlayerBinder(IUsePlayerBind* bindable, PlayerActionBind_8* bindEndListener, PlayerActionGraph* actionGraph, PlayerActionNode* bindNode)
{
    mInterval = 0;
    mBindable = bindable;
    mBindEndListener = bindEndListener;
    mActionGraph = actionGraph;
    mBindNode = bindNode;
}

void PlayerInvincibleBlinker::update()
{
    mFrame = (s32)mFrame + 1;
    PlayerDamageInvalidTimer* damageInvalidTimer = mDamageInvalidTimer;
    if (damageInvalidTimer->isInvalid()) {
        PlayerFigureBlinker* figureBlinker = mFigureBlinker;
        if (!figureBlinker->isBlink()) {
            PlayerSuperStar* superStar = mSuperStar;
            if (!superStar->isActive()) {
                PlayerStateInfo* stateInfo = mStateInfo;
                if (!stateInfo->isBind() && mFigureStatus->mFigure != cPlayerFigure_RaccoonDogWhite) {
                    if ((s32)mFrame == 0) return;
                    PlayerModelHideRequest* hideRequest3 = mHideRequest;
                    if (vcall<s32>(hideRequest3, 0x8) != 0) {
                        PlayerModelHideRequest* hideRequest5 = mHideRequest;
                        vcall<void>(hideRequest5, 0x0);
                        mFrame = 0;
                        return;
                    }
                    if (mFrame < 2) return;
                    PlayerModelHideRequest* hideRequest4 = mHideRequest;
                    vcall<void>(hideRequest4, 0x4);
                    return;
                }
            }
        }
    }
    PlayerModelHideRequest* hideRequest = mHideRequest;
    if (vcall<s32>(hideRequest, 0x8) != 0) {
        mFrame = 0;
        PlayerModelHideRequest* hideRequest2 = mHideRequest;
        vcall<void>(hideRequest2, 0x0);
    }
}

PlayerInvincibleBlinker::PlayerInvincibleBlinker(PlayerDamageInvalidTimer* damageInvalidTimer, PlayerFigureBlinker* a2, PlayerSuperStar* superStar, PlayerStateInfo* stateInfo, PlayerFigureStatus* figureStatus, PlayerModelHideRequest* hideRequest)
{
    mFrame = 0;
    mDamageInvalidTimer = damageInvalidTimer;
    mFigureBlinker = a2;
    mSuperStar = superStar;
    mStateInfo = stateInfo;
    mFigureStatus = figureStatus;
    mHideRequest = hideRequest;
}

void PlayerBindFrameCounter::update()
{
    s32 frame = rp::isActionBind(mActionGraph->getCurrentAction());
    if (frame != 0) frame = (s32)mFrame + 1;
    mFrame = frame;
}

PlayerBindFrameCounter::PlayerBindFrameCounter(PlayerActionGraph* actionGraph)
{
    mActionGraph = actionGraph;
    mFrame = 0;
}

void PlayerModelHolder::invalidateMovement()
{
    s32 i = 0;
    s32 v = i;
    do {
        s32 modelPlace = (s32)((u8*)this + i * 4);
        s32 j = 0;
        field<u8>(field<s32>(modelPlace, 0x10), 0x6C) = v;
        for (;;) {
            PlayerModel* playerModel = (PlayerModel*)field<s32>(modelPlace, 0x10);
            if ((u32)j >= (u32)playerModel->mSubActorNum) break;
            al::LiveActor* subActor = playerModel->getSubActor(j);
            j++;
            field<u8>(subActor, 0x68) = v;
        }
        i++;
    } while ((u32)i < 7);
}

void PlayerModelHolder::validateMovement()
{
    for (s32 i = 0; (u32)i < 7; i++) {
        s32 v = (s32)((u8*)this + i * 4);
        s32 j = 0;
        field<u8>(field<s32>(v, 0x10), 0x6C) = 1;
        for (;;) {
            PlayerModel* playerModel = (PlayerModel*)field<s32>(v, 0x10);
            if ((u32)j >= (u32)playerModel->mSubActorNum) break;
            al::LiveActor* subActor = playerModel->getSubActor(j);
            j++;
            field<u8>(subActor, 0x68) = 1;
        }
    }
}

void PlayerMiniEndTrigger::update()
{
    mIsMiniEnd = false;
    PlayerFigureStatus* figureStatus = mFigureStatus;
    u8 appliedChangeState = figureStatus->mAppliedChangeState;
    if ((appliedChangeState == 0 || appliedChangeState != 1) && mFigure == cPlayerFigure_Mini && figureStatus->mFigure != cPlayerFigure_Mini) mIsMiniEnd = true;
    mFigure = figureStatus->mFigure;
}

const char* rp::getFootPrintAnimName(s32 index)
{
    FootPrintInfo* footPrintInfo = (FootPrintInfo*)al::isExistSceneObj(cSceneObjId_StageInfo);
    if (footPrintInfo) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_StageInfo);
        footPrintInfo = (FootPrintInfo*)field<s32>(iSceneObj, 0x8);
        if (footPrintInfo) return footPrintInfo->getAnimName(index);
    }
    return (const char*)footPrintInfo;
}

const char* rp::getFootPrintAnimType(s32 index)
{
    FootPrintInfo* footPrintInfo = (FootPrintInfo*)al::isExistSceneObj(cSceneObjId_StageInfo);
    if (footPrintInfo) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_StageInfo);
        footPrintInfo = (FootPrintInfo*)field<s32>(iSceneObj, 0x8);
        if (footPrintInfo) return footPrintInfo->getAnimType(index);
    }
    return (const char*)footPrintInfo;
}

const char* rp::getFootPrintModelName(s32 index)
{
    FootPrintInfo* footPrintInfo = (FootPrintInfo*)al::isExistSceneObj(cSceneObjId_StageInfo);
    if (footPrintInfo) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_StageInfo);
        footPrintInfo = (FootPrintInfo*)field<s32>(iSceneObj, 0x8);
        if (footPrintInfo) return footPrintInfo->getModelName(index);
    }
    return (const char*)footPrintInfo;
}

s32 rp::getFootPrintNum()
{
    FootPrintInfo* footPrintInfo = (FootPrintInfo*)al::isExistSceneObj(cSceneObjId_StageInfo);
    if (footPrintInfo) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_StageInfo);
        footPrintInfo = (FootPrintInfo*)field<s32>(iSceneObj, 0x8);
        if (footPrintInfo) return footPrintInfo->getNum();
    }
    return (s32)footPrintInfo;
}

const char* rp::getFootPrintMaterialName(s32 index)
{
    FootPrintInfo* footPrintInfo = (FootPrintInfo*)al::isExistSceneObj(cSceneObjId_StageInfo);
    if (footPrintInfo) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_StageInfo);
        footPrintInfo = (FootPrintInfo*)field<s32>(iSceneObj, 0x8);
        if (footPrintInfo) return footPrintInfo->getMaterialName(index);
    }
    return (const char*)footPrintInfo;
}

bool rp::isExistFootPrint()
{
    FootPrintInfo* footPrintInfo = (FootPrintInfo*)al::isExistSceneObj(cSceneObjId_StageInfo);
    if (footPrintInfo) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_StageInfo);
        footPrintInfo = (FootPrintInfo*)field<s32>(iSceneObj, 0x8);
        if (footPrintInfo) return footPrintInfo->isExist();
    }
    return (s32)footPrintInfo;
}

void PlayerStandUpChecker::update()
{
    sead::Vector3f checkPosTmp;
    sead::Vector3f radiusOffsetTmp;
    sead::Vector3f radiusOffset;
    sead::Vector3f checkArrow;
    sead::Vector3f checkPos;
    sead::Vector3f checkArrowTmp;
    s32 isExistSpace;
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerSphereMoveChecker* spaceChecker = mSpaceChecker;
    f32 bodyRadius3 = playerConst->getBodyRadius();
    sead::Vector3f* upVec = &mProperty->mUpVec;
    f32 checkRadius = bodyRadius3 * 0.99f;
    f32 bodyHeight_ = playerConst->getBodyHeight();
    f32 checkLength = bodyHeight_ - playerConst->getBodyRadius() * 2.0f;
    checkArrowTmp.setMul(*upVec, checkLength);
    checkArrow = checkArrowTmp;
    PlayerProperty* property = mProperty;
    radiusOffsetTmp.setMul(property->mUpVec, playerConst->getBodyRadius());
    radiusOffset = radiusOffsetTmp;
    checkPosTmp.setAdd(property->mPosition, radiusOffset);
    checkPos = checkPosTmp;
    if (!spaceChecker->check(checkPos, checkArrow, checkRadius)) {
        isExistSpace = 1;
    } else {
        isExistSpace = 0;
    }
    mIsExistSpace = isExistSpace;
}

void PlayerFigureBlinker::init()
{
    PlayerFigure b8;
    PlayerFigure figure = mFigureStatus->mFigure;
    b8 = figure;
    mShownFigure = figure;
    mFigure = figure;
    PlayerModelHolder* modelHolder = mModelHolder;
    modelHolder->changeFigure(b8);
}

void al::WaterSoundModifier::setInWater(bool isInWater)
{
    s32 paramTable = (s32)(isInWater ? (void*)data_003ADD64 : (void*)data_003ADD2C);
    s32 i = 0;
    if (!isInWater) {
        do {
            s32 param = paramTable + (i << 3);
            al::SoundVolumeControl* aboveWaterEmitter = mAboveWaterControls->mVolumeControls.unsafeAt(i);
            aboveWaterEmitter->setLpfFreq(field<f32>(param, 0x0));
            al::setSeVolume(aboveWaterEmitter, field<f32>(param, 0x4));
            al::SoundVolumeControl* underWaterEmitter = mUnderWaterControls->mVolumeControls.unsafeAt(i);
            underWaterEmitter->setLpfFreq(0.0f);
            al::setSeVolume(underWaterEmitter, 1.0f);
            i++;
        } while (i < 7);
        return;
    }
    do {
        al::SoundVolumeControl* aboveWaterEmitter2 = mAboveWaterControls->mVolumeControls.unsafeAt(i);
        aboveWaterEmitter2->setLpfFreq(0.0f);
        al::setSeVolume(aboveWaterEmitter2, 1.0f);
        s32 param2 = paramTable + (i << 3);
        al::SoundVolumeControl* underWaterEmitter2 = mUnderWaterControls->mVolumeControls.unsafeAt(i);
        underWaterEmitter2->setLpfFreq(field<f32>(param2, 0x0));
        al::setSeVolume(underWaterEmitter2, field<f32>(param2, 0x4));
        i++;
    } while (i < 7);
}

void PlayerAnimFrameCtrl::updateFromActor(al::LiveActor* actor)
{
    mIsStart = false;
    mFrame = al::getActionFrame(actor);
    mFrameRate = al::getActionFrameRate(actor);
}

void PlayerAnimFrameCtrl::update()
{
    if (mIsStart) {
        mIsStart = false;
    } else {
        f32 frameMax = mFrameMax;
        f32 nextFrame = mFrame + mFrameRate;
        mFrame = nextFrame;
        if (nextFrame >= frameMax) {
            if (mIsLoop) {
                mFrame = nextFrame - frameMax;
            } else {
                mFrame = frameMax;
            }
        }
    }
}

void PlayerDamageJudge::update()
{
    bool isBindAction = mActionGraph->isCurrentActionBind();
    if (!isBindAction && (mTrigger->isOn(cPlayerSensorTrigger_Damage) || mTrigger->isOn(cPlayerCollisionTrigger_DamageFloor))) {
        PlayerDamageInvalidTimer* damageInvalidTimer = mDamageInvalidTimer;
        bool isInvalid = damageInvalidTimer->isInvalid();
        if (!isInvalid) {
            PlayerWearBox* wearBox = mWearBox;
            bool isWear = wearBox->isWear();
            if (!isWear) {
                PlayerDamageKeeper* damageKeeper = mDamageKeeper;
                damageKeeper->damage();
                PlayerDamageKeeper* damageKeeper2 = mDamageKeeper;
                damageKeeper2->startInvalid();
                if (mListener) {
                    PlayerDamageKeeper* damageKeeper3 = mDamageKeeper;
                    bool isLastDamage = damageKeeper3->isLastDamage();
                    IUsePlayerDamage* listener = mListener;
                    s32 v13 = field<s32>(listener, 0x0);
                    ((void (*)(s32))(isLastDamage ? field<s32>(v13, 0x4) : field<s32>(v13, 0x0)))((s32)listener);
                }
            } else {
                IUsePlayerDamage* listener2 = mListener;
                if (listener2) listener2->onDamage();
                PlayerDamageKeeper* damageKeeper4 = mDamageKeeper;
                damageKeeper4->startInvalid();
            }
            PlayerEffect* effect = mEffect;
            effect->emit("DamageSmall");
        }
    }
}

PlayerDamageJudge::PlayerDamageJudge(PlayerActionGraph* actionGraph, PlayerTrigger* trigger, PlayerWearBox* wearBox, PlayerDamageInvalidTimer* damageInvalidTimer, PlayerEffect* effect, PlayerDamageKeeper* damageKeeper)
{
    mListener = NULL;
    mActionGraph = actionGraph;
    mTrigger = trigger;
    mWearBox = wearBox;
    mDamageInvalidTimer = damageInvalidTimer;
    mEffect = effect;
    mDamageKeeper = damageKeeper;
}

void PlayerGroundHeightChecker::update(const sead::Vector3f& position, const sead::Vector3f& upVec)
{
    sead::Vector3f startPosTmp;
    sead::Vector3f startOffsetTmp;
    sead::Vector3f hitDiff;
    sead::Vector3f downVec;
    sead::Vector3f startOffset;
    sead::Vector3f startPos;
    sead::Vector3f checkArrow;
    sead::Vector3f checkArrowTmp;
    f32 y;
    PlayerArrowChecker* arrowChecker4;
    PlayerArrowChecker* arrowChecker = mArrowChecker;
    f32 downZ = -upVec.z;
    f32 downY = -upVec.y;
    downVec.x = -upVec.x;
    downVec.y = downY;
    downVec.z = downZ;
    PlayerConst* playerConst = rp::getPlayerConst();
    checkArrowTmp.setMul(downVec, playerConst->getGroundCheckLength() + 30.0f);
    checkArrow = checkArrowTmp;
    startOffsetTmp.setMul(upVec, 30.0f);
    startOffset = startOffsetTmp;
    startPosTmp.setAdd(position, startOffset);
    startPos = startPosTmp;
    arrowChecker->check(startPos, checkArrow);
    PlayerConst* playerConst2 = rp::getPlayerConst();
    mHeight = playerConst2->getGroundCheckLength();
    s32 hitIndex = 0;
    mIsExistGround = false;
    PlayerArrowChecker* arrowChecker2 = mArrowChecker;
    if (arrowChecker2->getHitNum() != 0) {
        do {
            PlayerArrowChecker* arrowChecker3 = mArrowChecker;
            hitDiff.setSub(arrowChecker3->getHitPos(hitIndex), position);
            hitIndex++;
            f32 hitDiffX = hitDiff.x;
            y = hitDiff.y;
            f32 hitDiffZ = hitDiff.z;
            f32 hitDistance = __builtin_sqrtf(hitDiffX * hitDiffX + y * y + hitDiffZ * hitDiffZ);
            if (mHeight > hitDistance) {
                mHeight = hitDistance;
                mIsExistGround = true;
            }
            arrowChecker4 = mArrowChecker;
        } while ((u32)arrowChecker4->getHitNum() > (u32)hitIndex);
    }
    f32 height = mHeight;
    if (!(height > 0.0f)) height = 0.0f;
    mHeight = height;
}

bool EffectObjWaterColumn::tryAppear(const sead::Vector3f& position, const sead::Vector3f& velocity)
{
    sead::Vector3f downOffset;
    sead::Vector3f lowerPosTmp;
    sead::Vector3f upOffset;
    sead::Vector3f upperPos;
    sead::Vector3f lowerPos;
    sead::Vector3f upperPosTmp;
    f32 y;
    upOffset.x = 0.0f;
    upOffset.y = 100.0f;
    upOffset.z = 0.0f;
    upperPosTmp.setAdd(position, upOffset);
    y = upperPosTmp.y;
    f32 upperPosZ = upperPosTmp.z;
    upperPos.x = upperPosTmp.x;
    upperPos.y = y;
    upperPos.z = upperPosZ;
    downOffset.x = 0.0f;
    downOffset.y = 100.0f;
    downOffset.z = 0.0f;
    lowerPosTmp.setSub(position, downOffset);
    f32 lowerPosY = lowerPosTmp.y;
    f32 lowerPosZ = lowerPosTmp.z;
    lowerPos.x = lowerPosTmp.x;
    lowerPos.y = lowerPosY;
    lowerPos.z = lowerPosZ;
    al::AreaObj* areaObj = al::findAreaObj("WaterArea", lowerPos);
    s32 isAppeared = al::isInWater(upperPos) - 1 & (s32)areaObj;
    if (isAppeared != 0) {
        al::checkAreaObjArrowCollision(al::getTransPtr(this), areaObj, upperPos, lowerPos);
        if (!(0.0f > velocity.y)) {
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SePmOutOfWater");
        } else {
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SePmDiveInWater");
        }
        appear();
        isAppeared = 1;
    }
    return isAppeared;
}

void PlayerStateInfo::update()
{
    mBindFrameCounter->update();
    PlayerAction* action = mActionGraph->mCurrentNode->mAction;
    mIsJump = sead::IsDerivedFrom<PlayerActionJump>(action) || sead::IsDerivedFrom<PlayerActionJumpTurn>(action) || sead::IsDerivedFrom<PlayerActionJumpBroad>(action) || sead::IsDerivedFrom<PlayerActionWallJump>(action) || sead::IsDerivedFrom<PlayerActionJumpBack>(action) || sead::IsDerivedFrom<PlayerActionRollingJump>(action) || sead::IsDerivedFrom<PlayerActionBindEndJump>(action) || sead::IsDerivedFrom<PlayerActionSwimJump>(action) || sead::IsDerivedFrom<PlayerActionSuperStarJump>(action) ? 1 : 0;
    mIsFallSlowly = sead::IsDerivedFrom<PlayerActionFallSlowly>(action) ? 1 : 0;
}

void PlayerJumpCounter::update()
{
    u32 actionGraph = (s32)mActionGraph;
    if ((s32)actionGraph != 0) {
        s32 count = mCount;
        mFrame = (s32)mFrame + 1;
        if (count != 0) {
            PlayerAction* currentAction = ((PlayerActionGraph*)actionGraph)->getCurrentAction();
            actionGraph = 1;
            if (!sead::IsDerivedFrom<PlayerActionJump>(currentAction)) {
                PlayerAction* playerAction = mActionGraph->getCurrentAction();
                actionGraph = data_003F37BC;
                if ((s32)(actionGraph & 1) == 0) {
                    actionGraph = __cxa_guard_acquire((s32*)&data_003F37BC);
                    if ((s32)actionGraph != 0) {
                        data_003F37C0 = (s32)data_003D9D88;
                        actionGraph = (s32)&data_003F37BC;
                    }
                }
                if (playerAction) {
                    const sead::RuntimeTypeInfo::Interface* runtimeTypeInfo = playerAction->getRuntimeTypeInfo();
                    actionGraph = runtimeTypeInfo->isDerived((sead::RuntimeTypeInfo::Interface*)&data_003F37C0);
                    if ((s32)actionGraph != 0) {
                        PlayerConst* playerConst = rp::getPlayerConst();
                        actionGraph = playerConst->getJumpCountResetFrame();
                        if (actionGraph > mFrame) return;
                    }
                }
                mCount = 0;
            }
        }
    }
}

PlayerJumpCounter::PlayerJumpCounter()
{
    mActionGraph = NULL;
    mFrame = 0;
    mCount = 0;
}

PlayerFigureStatus::PlayerFigureStatus(PlayerSound* sound)
{
    mFigure = cPlayerFigure_Super;
    mNextFigure = cPlayerFigure_Super;
    void* p = operator new(4);
    if (p) field<s32>(p, 0x0) = (s32)data_003A8D34;
    unk8 = (s32*)p;
    void* p2 = operator new(4);
    if (p2) field<s32>(p2, 0x0) = (s32)data_003A8D40;
    unkC = (s32*)p2;
    mChangeState = 0;
    mSound = sound;
}

void PlayerSuperStarDashCounter::init(PlayerActionGraph* actionGraph, PlayerSuperStar* superStar, PlayerInput* input, PlayerProperty* property)
{
    mActionGraph = actionGraph;
    mSuperStar = superStar;
    mInput = input;
    mProperty = property;
}

void PlayerSuperStarDashCounter::update()
{
    sead::Vector3f horizontalVelocity;
    f32 y;
    s32 nextFrame;
    PlayerSuperStar* superStar = mSuperStar;
    S_003F36C4* s_003F36C4 = (S_003F36C4*)superStar->isActive();
    if (s_003F36C4) {
        PlayerAction* currentAction = mActionGraph->getCurrentAction();
        if (sead::IsDerivedFrom<PlayerActionMove>(currentAction)) {
            PlayerProperty* property = mProperty;
            f32 x10 = al::verticalizeVec(&horizontalVelocity, property->mUpVec, property->mVelocity);
            PlayerInput* input2 = mInput;
            if (input2->isHoldDash()) {
                PlayerConst* playerConst = rp::getPlayerConst();
                f32 velocityX = horizontalVelocity.x;
                f32 velocityY = horizontalVelocity.y;
                f32 velocityZ = horizontalVelocity.z;
                if (__builtin_sqrtf(velocityX * velocityX + velocityY * velocityY + velocityZ * velocityZ) > playerConst->getWalkSpeedMax()) {
                    PlayerConst* playerConst2 = rp::getPlayerConst();
                    s32 superStarDashFrameMax = playerConst2->getSuperStarDashFrameMax();
                    s_003F36C4 = (S_003F36C4*)mFrame;
                    if ((u32)superStarDashFrameMax <= (u32)(s32)s_003F36C4) return;
                    nextFrame = (s32)((u8*)s_003F36C4 + 0x1);
                    goto L57;
                }
            }
            s_003F36C4 = (S_003F36C4*)mFrame;
            if (!s_003F36C4) return;
            nextFrame = (s32)((u8*)s_003F36C4 + -0x1);
        L57:;
            mFrame = nextFrame;
            return;
        }
        if (!sead::IsDerivedFrom<PlayerActionSuperStarJump>(currentAction)) {
            s_003F36C4 = data_003F36C4;
            if (((s32)s_003F36C4 & 1) == 0) {
                s_003F36C4 = (S_003F36C4*)__cxa_guard_acquire((s32*)&data_003F36C4);
                if (s_003F36C4) {
                    data_003F36C8 = (s32*)data_003D9DAC;
                    s_003F36C4 = (S_003F36C4*)&data_003F36C4;
                }
            }
            if (!currentAction) goto L99;
            const sead::RuntimeTypeInfo::Interface* runtimeTypeInfo = currentAction->getRuntimeTypeInfo();
            s_003F36C4 = (S_003F36C4*)runtimeTypeInfo->isDerived((sead::RuntimeTypeInfo::Interface*)&data_003F36C8);
            if (!s_003F36C4) goto L99;
        }
        PlayerInput* input = mInput;
        sead::Vector3f* moveInput = &input->getMoveInput();
        f32 moveInputX = moveInput->x;
        y = moveInput->y;
        f32 moveInputZ = moveInput->z;
        s_003F36C4 = (S_003F36C4*)bits(__builtin_sqrtf(moveInputX * moveInputX + y * y + moveInputZ * moveInputZ));
        if (0x3F4CCCCD > (s32)s_003F36C4) goto L99;
        return;
    }
L99:;
    mFrame = 0;
}

void PlayerLandTrigger::update()
{
    s32 v2;
    mIsForceLand = false;
    PlayerCollision* collision = mCollision;
    if (collision->isOnGround() && !mIsOnGroundBefore) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    mIsLand = v2;
    PlayerCollision* collision2 = mCollision;
    mIsOnGroundBefore = collision2->isOnGround();
}

PlayerLandTrigger::PlayerLandTrigger(PlayerCollision* collision)
{
    mIsOnGroundBefore = true;
    mIsLand = false;
    mIsForceLand = false;
    mCollision = collision;
}

void PlayerSuperStar::update()
{
    s32 string4[2];
    s32 string3[2];
    s32 string2[2];
    s32 string[2];
    bool isActive = mIsActive;
    if (isActive) {
        if (mRestFrame == 0xF) {
            al::stopStarBgm(0xA);
            PlayerSound* sound = mSound;
            new (((sead::SafeString*)string)) sead::SafeString("SeOjSyPowerDown");
            sound->startSe((*(sead::SafeString*)string));
            mIsPlayingBgm = false;
        }
        s32 restFrame = mRestFrame;
        if (restFrame != 0) {
            mRestFrame = restFrame - 1;
            if (mFigureStatus->mFigure == cPlayerFigure_RaccoonDogWhite) {
                if (mIsPlayingBgm) {
                    al::stopStarBgm(0xA);
                    PlayerSound* sound2 = mSound;
                    new (((sead::SafeString*)string3)) sead::SafeString("SeOjSyPowerDown");
                    sound2->startSe((*(sead::SafeString*)string3));
                    mIsPlayingBgm = false;
                }
                mRestFrame = 0;
            } else if (restFrame - 1 != 0) {
                PlayerEffect* effect2 = mEffect;
                isActive = effect2->isAlive("SuperStar");
                if (isActive) return;
                PlayerEffect* effect3 = mEffect;
                effect3->emit("SuperStar");
                return;
            }
            PlayerAnimator* animator3 = mAnimator;
            new (((sead::SafeString*)string4)) sead::SafeString("SuperStarEnd");
            animator3->startMclAnim((*(sead::SafeString*)string4));
            mIsEnding = true;
            return;
        }
        PlayerAnimator* animator = mAnimator;
        isActive = animator->isMclAnimEnd();
        if (isActive) {
            PlayerAnimator* animator2 = mAnimator;
            new (((sead::SafeString*)string2)) sead::SafeString("Normal");
            animator2->startMclAnim((*(sead::SafeString*)string2));
            PlayerEffect* effect = mEffect;
            effect->tryDelete("SuperStar");
            PlayerDamageInvalidTimer* damageInvalidTimer = mDamageInvalidTimer;
            damageInvalidTimer->validate();
            mIsActive = false;
            mIsEnding = false;
            isActive = false;
        }
    }
}

void PlayerLandListenerHolder::update()
{
    s32 v;
    PlayerLandTrigger* landTrigger = mLandTrigger;
    if (!landTrigger->mIsLand && !landTrigger->mIsForceLand && !mTrigger->isOn(cPlayerSensorTrigger_Trample)) {
        PlayerAction* currentAction = mActionGraph->getCurrentAction();
        v = data_003F36B4;
        if (!sead::IsDerivedFrom<PlayerActionBind>(currentAction)) return;
    }
    PlayerLandListenerList* list = mList;
    s32 nodeOffset = list->mNodeOffset;
    s32 node = (s32)((u8*)list->mList.mNext + -nodeOffset);
    for (;;) {
        PlayerLandListenerList* list2 = mList;
        v = (s32)((u8*)list2 + -list2->mNodeOffset);
        if (node == v) break;
        s32 listener = field<s32>(node, 0x0);
        vcall<void>(listener, 0x0);
        node = field<s32>(node, nodeOffset + 0x4) - nodeOffset;
    }
}

PlayerLandListenerHolder::PlayerLandListenerHolder()
{
    void* newList = operator new(16);
    if (newList) {
        field<s32>(newList, 0x4) = (s32)newList;
        field<s32>(newList, 0x8) = 0;
        field<s32>(newList, 0xC) = -1;
        field<s32>(newList, 0x0) = (s32)newList;
    }
    mList = (PlayerLandListenerList*)newList;
    mLandTrigger = NULL;
    mTrigger = NULL;
    mActionGraph = NULL;
    field<s32>(newList, 0xC) = 4;
}

void PlayerModelHideRequester::update()
{
    s32 nodeOffset = mNodeOffset;
    s32 request = (s32)((u8*)mRequestList.mNext + -nodeOffset);
    while (request != (s32)((u8*)this + -mNodeOffset)) {
        if (vcall<s32>(request, 0x8) == 0) {
            request = field<s32>(request, nodeOffset + 0x4) - nodeOffset;
            continue;
        }
        IUsePlayerModelHide* modelHolder = mModelHolder;
        if (!modelHolder->isHideModel()) {
            IUsePlayerModelHide* modelHolder2 = mModelHolder;
            modelHolder2->hideModel();
            return;
        }
        return;
    }
    IUsePlayerModelHide* modelHolder3 = mModelHolder;
    if (!modelHolder3->isHideModel()) return;
    IUsePlayerModelHide* modelHolder4 = mModelHolder;
    modelHolder4->showModel();
}

PlayerModelHideRequester::PlayerModelHideRequester(IUsePlayerModelHide* modelHolder)
{
    mRequestList.mNext = &mRequestList;
    mRequestNum = 0;
    mModelHolder = modelHolder;
    mNodeOffset = 8;
    mRequestList.mPrev = &mRequestList;
}

void PlayerCameraPosition::update(const sead::Matrix34f& cameraPose)
{
    f32 positionX = cameraPose.m[0][3];
    f32 positionY = cameraPose.m[1][3];
    mPosition.z = cameraPose.m[2][3];
    mPosition.x = positionX;
    mPosition.y = positionY;
}

void PlayerCeilingHitCounter::update(PlayerTrigger* trigger)
{
    s32 frame = mFrame;
    if ((u32)frame < 0x7FFFFFFF) mFrame = frame + 1;
    if (trigger->isOn(cPlayerSensorTrigger_UpperPunch) || trigger->isOn(cPlayerCollisionTrigger_Ceiling)) mFrame = 0;
}

PlayerCeilingHitCounter::PlayerCeilingHitCounter()
{
    mFrame = 0x7FFFFFFF;
}

static void appendEdges(PlayerActionNode* node, const PlayerActionEdgeList* edges)
{
    for (u32 i = 0; i < edges->mNum; i++) node->appendEdge(edges->mConditions[i], edges->mNextNodes[i]);
}

PlayerActionGraph* PlayerActionGraphBuilder::build(PlayerParts* parts)
{
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerAnimator* animator = parts->mAnimator;
    PlayerProperty* property = parts->mProperty;
    PlayerInput* input = parts->mInput;
    IUsePlayerInputFrame* inputTriggerResetter = parts->mInputTriggerResetter;
    PlayerCollision* collision = parts->mCollision;
    PlayerSound* sound = parts->mSound;
    PlayerAreaChecker* areaChecker = parts->mAreaChecker;
    IUsePlayerHipDropLand* hipDropListener = parts->mHipDropListener;
    PlayerGroundHeightChecker* groundHeightChecker = parts->mGroundHeightChecker;
    PlayerDamageInvalidTimer* damageInvalidTimer = parts->mDamageInvalidTimer;
    PlayerCollisionSizeChanger* collisionSizeChanger = parts->mCollisionSizeChanger;
    PlayerTrigger* trigger = parts->mTrigger;
    IUsePlayerBind* bindable = parts->mBindable;
    PlayerDamageKeeper* damageKeeper = parts->mDamageKeeper;
    PlayerFigureStatus* figureStatus = parts->mFigureStatus;
    PlayerAttack* attack = parts->mAttack;
    PlayerCameraPosition* cameraPosition = parts->mCameraPosition;
    PlayerEffect* effect = parts->mEffect;
    PlayerStandUpChecker* standUpChecker = parts->mStandUpChecker;
    PlayerBindPuppetInfo* bindPuppetInfo = parts->mBindPuppetInfo;
    PlayerSuperStar* superStar = parts->mSuperStar;
    f32 unk78 = parts->unk78;
    PlayerActionFlag* actionFlag = parts->unk7C;
    PlayerActionFlag_4* airFlag = parts->getActionFlag();
    PlayerSuperStarDashCounter* superStarDashCounter = parts->mSuperStarDashCounter;
    PlayerJumpCounter* jumpCounter = parts->mJumpCounter;
    PlayerWaterFlow* waterFlow = parts->mWaterFlow;
    PlayerWaterHeightChecker* waterHeightChecker = parts->mWaterHeightChecker;
    PlayerBodyTilt* bodyTilt = parts->mBodyTilt;
    PlayerWallTouchInfo* wallTouchInfo = parts->mWallTouchInfo;
    PlayerGroundSpeedAverage* groundSpeedAverage = parts->mGroundSpeedAverage;
    PlayerJumpHeight* jumpHeight = parts->mJumpHeight;
    PlayerMiniEndTrigger* miniEndTrigger = parts->mMiniEndTrigger;
    PlayerWearBox* wearBox = parts->mWearBox;
    PlayerVerticalLimitSkipFlag* verticalLimitSkipFlag = parts->unkBC;
    PlayerMoveDistance* moveDistance = parts->mMoveDistance;
    PlayerFallSlowlyState* fallSlowlyState = parts->unkB8;
    IUsePlayerTailAttack* tailAttack = parts->mTailAttack;
    PlayerFallDistance* fallDistance = parts->mFallDistance;
    PlayerCountdown* countdown = parts->unkE0;
    PlayerCeilingHitCounter* ceilingHitCounter = parts->mCeilingHitCounter;
    IUsePlayerFrontWall* frontWall = collision;

    PlayerActionParts* actionParts = new PlayerActionParts(property, animator, effect, sound, collision, input, inputTriggerResetter, attack, unk78);
    PlayerActionBind* bind = new PlayerActionBind(bindable, trigger, damageInvalidTimer, attack, wearBox);
    mBindNode = new PlayerActionNode(bind);
    mBindEndListener = bind;
    PlayerActionMove* move = new PlayerActionMove(animator, property, input, collision, sound, attack, superStarDashCounter, figureStatus);
    PlayerActionNode* moveNode = new PlayerActionNode(move);
    mMoveDash = move;
    mMoveNode = moveNode;
    PlayerActionWait* wait = new PlayerActionWait(actionParts, groundSpeedAverage);
    PlayerActionNode* waitNode = new PlayerActionNode(wait);
    mResetNode = waitNode;
    PlayerActionTurn* turn = new PlayerActionTurn(actionParts, groundSpeedAverage);
    PlayerActionNode* turnNode = new PlayerActionNode(turn);
    PlayerActionJump* jump = new PlayerActionJump(actionParts, airFlag, jumpCounter, groundSpeedAverage, move, moveDistance);
    PlayerActionNode* jumpNode = new PlayerActionNode(jump);
    PlayerActionFall* fall = new PlayerActionFall(actionParts, airFlag);
    PlayerActionNode* fallNode = new PlayerActionNode(fall);
    PlayerActionWallSlide* wallSlide = new PlayerActionWallSlide(actionParts, frontWall);
    PlayerActionNode* wallSlideNode = new PlayerActionNode(wallSlide);
    PlayerActionWallJump* wallJump = new PlayerActionWallJump(actionParts, airFlag, wallSlide, wallTouchInfo, jumpHeight);
    PlayerActionNode* wallJumpNode = new PlayerActionNode(wallJump);
    PlayerActionWallSlideFall* wallSlideFall = new PlayerActionWallSlideFall(actionParts, airFlag, wallTouchInfo);
    PlayerActionNode* wallSlideFallNode = new PlayerActionNode(wallSlideFall);
    PlayerActionSquatSlide* dashSquatSlide = new PlayerActionSquatSlide(actionParts, collisionSizeChanger);
    PlayerActionNode* dashSquatSlideNode = new PlayerActionNode(dashSquatSlide);
    PlayerActionSquatSlide* squatSlide = new PlayerActionSquatSlide(actionParts, collisionSizeChanger);
    PlayerActionNode* squatSlideNode = new PlayerActionNode(squatSlide);
    PlayerActionSquatSlide* tailSquatSlide = new PlayerActionSquatSlide(actionParts, collisionSizeChanger);
    PlayerActionNode* tailSquatSlideNode = new PlayerActionNode(tailSquatSlide);
    PlayerActionSquat* squat = new PlayerActionSquat(actionParts, standUpChecker, collisionSizeChanger);
    PlayerActionNode* squatNode = new PlayerActionNode(squat);
    PlayerActionJumpBack* jumpBack = new PlayerActionJumpBack(actionParts, airFlag, trigger, collisionSizeChanger, squat);
    PlayerActionNode* jumpBackNode = new PlayerActionNode(jumpBack);
    PlayerActionSquatEnd* squatEnd = new PlayerActionSquatEnd(actionParts);
    PlayerActionNode* squatEndNode = new PlayerActionNode(squatEnd);
    PlayerActionBindEndFall* bindEndFall = new PlayerActionBindEndFall(actionParts, airFlag);
    PlayerActionNode* bindEndFallNode = new PlayerActionNode(bindEndFall);
    PlayerActionBindEndJump* bindEndJump = new PlayerActionBindEndJump(actionParts, airFlag, bindPuppetInfo);
    PlayerActionNode* bindEndJumpNode = new PlayerActionNode(bindEndJump);
    PlayerActionSuperStarJump* superStarJump = new PlayerActionSuperStarJump(actionParts, airFlag, collisionSizeChanger);
    PlayerActionNode* superStarJumpNode = new PlayerActionNode(superStarJump);
    PlayerActionHipDrop* hipDrop = new PlayerActionHipDrop(animator, property, collision, verticalLimitSkipFlag, input);
    PlayerActionNode* hipDropNode = new PlayerActionNode(hipDrop);
    hipDrop->mHipDropListener = hipDropListener;
    PlayerActionBrake* brake = new PlayerActionBrake(animator, property, collision);
    PlayerActionNode* brakeNode = new PlayerActionNode(brake);
    PlayerActionDamageSmall* damageSmall = new PlayerActionDamageSmall(animator, property, input, collision, sound, damageKeeper);
    PlayerActionNode* damageSmallNode = new PlayerActionNode(damageSmall);
    PlayerActionDead* dead = new PlayerActionDead(animator, property, input, collision, cameraPosition, areaChecker, wearBox, attack);
    PlayerActionNode* deadNode = new PlayerActionNode(dead);
    mDeadNode = deadNode;
    PlayerActionBindDead* bindDead = new PlayerActionBindDead(animator, property, input, collision, cameraPosition, areaChecker, bindable, wearBox, attack);
    PlayerActionNode* bindDeadNode = new PlayerActionNode(bindDead);
    PlayerActionJumpBroad* jumpBroadLong = new PlayerActionJumpBroad(actionParts, new PlayerJumpBroadParamLong());
    PlayerActionNode* jumpBroadLongNode = new PlayerActionNode(jumpBroadLong);
    PlayerActionJumpBroad* jumpBroadShort = new PlayerActionJumpBroad(actionParts, new PlayerJumpBroadParamShort());
    PlayerActionNode* jumpBroadShortNode = new PlayerActionNode(jumpBroadShort);
    PlayerActionJumpTurn* jumpTurn = new PlayerActionJumpTurn(actionParts);
    PlayerActionNode* jumpTurnNode = new PlayerActionNode(jumpTurn);
    PlayerActionFallDown* fallDown = new PlayerActionFallDown(actionParts, wearBox);
    PlayerActionNode* fallDownNode = new PlayerActionNode(fallDown);
    PlayerActionRolling* rollingSquat = new PlayerActionRolling(new PlayerRollingParamSquat(), actionParts, collisionSizeChanger, trigger, figureStatus, tailAttack, wearBox);
    PlayerActionNode* rollingSquatNode = new PlayerActionNode(rollingSquat);
    PlayerActionRolling* rollingSlide = new PlayerActionRolling(new PlayerRollingParamSlide(), actionParts, collisionSizeChanger, trigger, figureStatus, tailAttack, wearBox);
    PlayerActionNode* rollingSlideNode = new PlayerActionNode(rollingSlide);
    PlayerActionRolling* rollingDash = new PlayerActionRolling(new PlayerRollingParamDash(), actionParts, collisionSizeChanger, trigger, figureStatus, tailAttack, wearBox);
    PlayerActionNode* rollingDashNode = new PlayerActionNode(rollingDash);
    PlayerActionRolling* rollingTailSquat = new PlayerActionRolling(new PlayerRollingParamTailSquat(), actionParts, collisionSizeChanger, trigger, figureStatus, tailAttack, wearBox);
    PlayerActionNode* rollingTailSquatNode = new PlayerActionNode(rollingTailSquat);
    PlayerActionRolling* rollingTailSlide = new PlayerActionRolling(new PlayerRollingParamTailSlide(), actionParts, collisionSizeChanger, trigger, figureStatus, tailAttack, wearBox);
    PlayerActionNode* rollingTailSlideNode = new PlayerActionNode(rollingTailSlide);
    PlayerActionRolling* rollingTailDash = new PlayerActionRolling(new PlayerRollingParamTailDash(), actionParts, collisionSizeChanger, trigger, figureStatus, tailAttack, wearBox);
    PlayerActionNode* rollingTailDashNode = new PlayerActionNode(rollingTailDash);
    PlayerActionRollingJump* rollingJumpSquat = new PlayerActionRollingJump(actionParts, collisionSizeChanger, trigger, new PlayerRollingJumpParamSquat(), figureStatus, tailAttack);
    PlayerActionNode* rollingJumpSquatNode = new PlayerActionNode(rollingJumpSquat);
    PlayerActionRollingJump* rollingJumpSlide = new PlayerActionRollingJump(actionParts, collisionSizeChanger, trigger, new PlayerRollingJumpParamSlide(), figureStatus, tailAttack);
    PlayerActionNode* rollingJumpSlideNode = new PlayerActionNode(rollingJumpSlide);
    PlayerActionRollingJump* rollingJumpDash = new PlayerActionRollingJump(actionParts, collisionSizeChanger, trigger, new PlayerRollingJumpParamDash(), figureStatus, tailAttack);
    PlayerActionNode* rollingJumpDashNode = new PlayerActionNode(rollingJumpDash);
    PlayerActionRollingJump* rollingJumpTailSquat = new PlayerActionRollingJump(actionParts, collisionSizeChanger, trigger, new PlayerRollingJumpParamTailSquat(), figureStatus, tailAttack);
    PlayerActionNode* rollingJumpTailSquatNode = new PlayerActionNode(rollingJumpTailSquat);
    PlayerActionRollingJump* rollingJumpTailSquatFast = new PlayerActionRollingJump(actionParts, collisionSizeChanger, trigger, new PlayerRollingJumpParamTailSquatFast(), figureStatus, tailAttack);
    PlayerActionNode* rollingJumpTailSquatFastNode = new PlayerActionNode(rollingJumpTailSquatFast);
    PlayerActionWallHit* wallHit = new PlayerActionWallHit(actionParts, collisionSizeChanger);
    PlayerActionNode* wallHitNode = new PlayerActionNode(wallHit);
    PlayerActionTrampleJump* trampleJump = new PlayerActionTrampleJump(actionParts, airFlag, fallDistance);
    PlayerActionNode* trampleJumpNode = new PlayerActionNode(trampleJump);
    PlayerActionLand* land = new PlayerActionLand(actionParts);
    PlayerActionNode* landNode = new PlayerActionNode(land);
    PlayerActionWallHitLand* wallHitLand = new PlayerActionWallHitLand(actionParts, collisionSizeChanger, standUpChecker);
    PlayerActionNode* wallHitLandNode = new PlayerActionNode(wallHitLand);
    PlayerActionBrakeTurn* brakeTurn = new PlayerActionBrakeTurn(actionParts);
    PlayerActionNode* brakeTurnNode = new PlayerActionNode(brakeTurn);
    PlayerActionSwimStand* swimStand = new PlayerActionSwimStand(actionParts, attack, trigger, waterFlow, bodyTilt, verticalLimitSkipFlag);
    PlayerActionNode* swimStandNode = new PlayerActionNode(swimStand);
    PlayerActionFreeSwim* freeSwim = new PlayerActionFreeSwim(actionParts);
    PlayerActionNode* freeSwimNode = new PlayerActionNode(freeSwim);
    mSwimStandNode = new PlayerActionNode(swimStand);
    mSwimNode = new PlayerActionNode(freeSwim);
    PlayerActionBindEndSwimStand* bindEndSwimStand = new PlayerActionBindEndSwimStand(actionParts, attack, trigger, waterFlow, bodyTilt, verticalLimitSkipFlag, bindPuppetInfo);
    PlayerActionNode* bindEndSwimStandNode = new PlayerActionNode(bindEndSwimStand);
    PlayerActionSwimSurface* swimSurface = new PlayerActionSwimSurface(actionParts, figureStatus, waterFlow, waterHeightChecker, bodyTilt);
    PlayerActionNode* swimSurfaceNode = new PlayerActionNode(swimSurface);
    PlayerActionSwimHipDrop* swimHipDrop = new PlayerActionSwimHipDrop(actionParts, verticalLimitSkipFlag);
    PlayerActionNode* swimHipDropNode = new PlayerActionNode(swimHipDrop);
    swimHipDrop->mHipDropListener = hipDropListener;
    PlayerActionSwimDive* swimDive = new PlayerActionSwimDive(actionParts);
    PlayerActionNode* swimDiveNode = new PlayerActionNode(swimDive);
    PlayerActionSwimTrample* swimTrample = new PlayerActionSwimTrample(actionParts);
    PlayerActionNode* swimTrampleNode = new PlayerActionNode(swimTrample);
    PlayerActionSwimSquat* swimSquat = new PlayerActionSwimSquat(actionParts, collisionSizeChanger, waterFlow, countdown);
    PlayerActionNode* swimSquatNode = new PlayerActionNode(swimSquat);
    PlayerActionSwimJump* swimJump = new PlayerActionSwimJump(actionParts, airFlag);
    PlayerActionNode* swimJumpNode = new PlayerActionNode(swimJump);
    PlayerActionPush* push = new PlayerActionPush(actionParts);
    PlayerActionNode* pushNode = new PlayerActionNode(push);
    PlayerActionFallSlowly* fallSlowly = new PlayerActionFallSlowly(actionParts, airFlag, fallSlowlyState);
    PlayerActionNode* fallSlowlyNode = new PlayerActionNode(fallSlowly);
    PlayerActionRollingEndJump* rollingEndJump = new PlayerActionRollingEndJump(actionParts, airFlag, jumpCounter, groundSpeedAverage, move, moveDistance);
    PlayerActionNode* rollingEndJumpNode = new PlayerActionNode(rollingEndJump);
    PlayerActionPropeller* propeller = new PlayerActionPropeller(actionParts, airFlag, verticalLimitSkipFlag, parts->unkC4);
    PlayerActionNode* propellerNode = new PlayerActionNode(propeller);
    mPropeller = propeller;
    PlayerActionStatue* statue = new PlayerActionStatue(actionParts, parts->mStatue, damageInvalidTimer, verticalLimitSkipFlag, areaChecker);
    PlayerActionNode* statueNode = new PlayerActionNode(statue);
    statue->mHipDropListener = hipDropListener;
    PlayerActionLandStiffen* landStiffen = new PlayerActionLandStiffen(actionParts);
    PlayerActionNode* landStiffenNode = new PlayerActionNode(landStiffen);

    // When to go from one action to another.
    PlayerActionConditionAttack* condAttack = new PlayerActionConditionAttack(attack);
    PlayerActionConditionNot* condNotAttack = new PlayerActionConditionNot(condAttack);
    PlayerActionConditionOnGround* condOnGround = new PlayerActionConditionOnGround(collision);
    PlayerActionConditionNot* condNotOnGround = new PlayerActionConditionNot(condOnGround);
    PlayerActionConditionTouchCeiling* condTouchCeiling = new PlayerActionConditionTouchCeiling(collision);
    PlayerActionConditionNot* condNotTouchCeiling = new PlayerActionConditionNot(condTouchCeiling);
    PlayerActionConditionRise* condRise = new PlayerActionConditionRise(property);
    PlayerActionConditionFall* condFall = new PlayerActionConditionFall(property);
    PlayerActionMultiCondition* condFallOnGround = new PlayerActionMultiCondition();
    condFallOnGround->append(condFall);
    condFallOnGround->append(condOnGround);
    PlayerActionConditionInputMove* condInputMove = new PlayerActionConditionInputMove(input);
    PlayerActionMultiCondition* condFallOnGroundInputMove = new PlayerActionMultiCondition();
    condFallOnGroundInputMove->append(condFallOnGround);
    condFallOnGroundInputMove->append(condInputMove);
    PlayerActionConditionHoldJump* condHoldJump = new PlayerActionConditionHoldJump(input);
    PlayerActionConditionWearPropeller* condWearPropeller = new PlayerActionConditionWearPropeller(wearBox);
    PlayerActionConditionNot* condNotWearPropeller = new PlayerActionConditionNot(condWearPropeller);
    PlayerActionConditionWearBox* condWearBox = new PlayerActionConditionWearBox(wearBox);
    PlayerActionConditionNot* condNotWearBox = new PlayerActionConditionNot(condWearBox);
    PlayerActionConditionNot* condNotHoldJump = new PlayerActionConditionNot(condHoldJump);
    PlayerActionConditionTriggerJump* condTriggerJump = new PlayerActionConditionTriggerJump(input);
    PlayerActionMultiCondition* condTriggerJumpOnGround = new PlayerActionMultiCondition();
    condTriggerJumpOnGround->append(condTriggerJump);
    condTriggerJumpOnGround->append(condOnGround);
    PlayerActionConditionEnableStandUp* condEnableStandUp = new PlayerActionConditionEnableStandUp(standUpChecker);
    PlayerActionConditionNot* condNotEnableStandUp = new PlayerActionConditionNot(condEnableStandUp);
    PlayerActionConditionSlowerThan* condSlowerThan1 = new PlayerActionConditionSlowerThan(property, 1.0f);
    PlayerActionConditionFigure* condFigureRaccoonDog = new PlayerActionConditionFigure(figureStatus, cPlayerFigure_RaccoonDog);
    PlayerActionConditionFigure* condFigureRaccoonDogSpecial = new PlayerActionConditionFigure(figureStatus, cPlayerFigure_RaccoonDogSpecial);
    PlayerActionConditionFigure* condFigureRaccoonDogWhite = new PlayerActionConditionFigure(figureStatus, cPlayerFigure_RaccoonDogWhite);
    PlayerActionMultiConditionOr* condTail = new PlayerActionMultiConditionOr();
    condTail->append(condFigureRaccoonDog);
    condTail->append(condFigureRaccoonDogSpecial);
    condTail->append(condFigureRaccoonDogWhite);
    PlayerActionConditionNot* condNotTail = new PlayerActionConditionNot(condTail);
    PlayerActionConditionNot* condNotFigureRaccoonDogSpecial = new PlayerActionConditionNot(condFigureRaccoonDogSpecial);
    PlayerActionConditionDashSquat* condDashSquat = new PlayerActionConditionDashSquat(property, move, input);
    PlayerActionConditionSquatAtSpeed* condSquatAtSpeed = new PlayerActionConditionSquatAtSpeed(property, input);
    PlayerActionConditionHoldSquat* condHoldSquat = new PlayerActionConditionHoldSquat(input);
    PlayerActionConditionHipDrop* condHipDrop = new PlayerActionConditionHipDrop(input, property, parts->unk8);
    PlayerActionMultiCondition* condStartHipDrop = new PlayerActionMultiCondition();
    condStartHipDrop->append(condNotAttack);
    condStartHipDrop->append(condHipDrop);
    PlayerActionConditionCeilingHitFrame* condCeilingHitFrame = new PlayerActionConditionCeilingHitFrame(ceilingHitCounter, playerConst->getWallSlideCeilingHitFrame());
    PlayerActionConditionWallSlide* condWallSlide = new PlayerActionConditionWallSlide(frontWall, property, parts->unk8, wallTouchInfo, groundHeightChecker);
    PlayerActionMultiCondition* condStartWallSlide = new PlayerActionMultiCondition();
    condStartWallSlide->append(condWallSlide);
    condStartWallSlide->append(condCeilingHitFrame);
    PlayerActionConditionInputSquat* condInputSquat = new PlayerActionConditionInputSquat(input);
    PlayerActionConditionNot* condNotInputSquat = new PlayerActionConditionNot(condInputSquat);
    PlayerActionConditionFrame* condStartFrame = new PlayerActionConditionFrame(playerConst->getJumpBroadShortStartFrame(), NULL);
    PlayerActionConditionStore* condStartFrameStore = new PlayerActionConditionStore(condStartFrame);
    PlayerActionMultiConditionOr* condKeepSquat = new PlayerActionMultiConditionOr();
    condKeepSquat->append(condNotEnableStandUp);
    condKeepSquat->append(condInputSquat);
    PlayerActionConditionNot* condNotKeepSquat = new PlayerActionConditionNot(condKeepSquat);
    PlayerActionMultiCondition* condNotKeepSquatOnGround = new PlayerActionMultiCondition();
    condNotKeepSquatOnGround->append(condNotKeepSquat);
    condNotKeepSquatOnGround->append(condOnGround);
    PlayerActionMultiCondition* condKeepSquatTriggerJump = new PlayerActionMultiCondition();
    condKeepSquatTriggerJump->append(condKeepSquat);
    condKeepSquatTriggerJump->append(condTriggerJumpOnGround);
    PlayerActionMultiCondition* condKeepSquatTriggerJumpStartFrame = new PlayerActionMultiCondition();
    condKeepSquatTriggerJumpStartFrame->append(condStartFrameStore);
    condKeepSquatTriggerJumpStartFrame->append(condKeepSquatTriggerJump);
    PlayerActionConditionStored* condStartFrameStored = new PlayerActionConditionStored(condStartFrameStore);
    PlayerActionMultiCondition* condTriggerActionOnGround = new PlayerActionMultiCondition();
    condTriggerActionOnGround->append(new PlayerActionConditionTriggerAction(input));
    condTriggerActionOnGround->append(condOnGround);
    PlayerActionMultiCondition* condTriggerActionStartFrame = new PlayerActionMultiCondition();
    condTriggerActionStartFrame->append(condStartFrameStored);
    condTriggerActionStartFrame->append(condTriggerActionOnGround);
    PlayerActionMultiCondition* condTailTriggerActionSlow = new PlayerActionMultiCondition();
    condTailTriggerActionSlow->append(condTail);
    condTailTriggerActionSlow->append(condSlowerThan1);
    condTailTriggerActionSlow->append(condTriggerActionOnGround);
    PlayerActionMultiCondition* condTailTriggerActionSquat = new PlayerActionMultiCondition();
    condTailTriggerActionSquat->append(condTail);
    condTailTriggerActionSquat->append(condTriggerActionOnGround);
    PlayerActionMultiCondition* condTailTriggerActionStartFrame = new PlayerActionMultiCondition();
    condTailTriggerActionStartFrame->append(condTail);
    condTailTriggerActionStartFrame->append(condTriggerActionStartFrame);
    PlayerActionMultiCondition* condTailTriggerAction = new PlayerActionMultiCondition();
    condTailTriggerAction->append(condTail);
    condTailTriggerAction->append(condTriggerActionOnGround);
    PlayerActionMultiCondition* condNotEnableStandUpTriggerJump = new PlayerActionMultiCondition();
    condNotEnableStandUpTriggerJump->append(condNotEnableStandUp);
    condNotEnableStandUpTriggerJump->append(condTriggerJump);
    PlayerActionConditionLand* condLand = new PlayerActionConditionLand(collision, property);
    PlayerActionConditionJumpOnGround* condJumpOnGround = new PlayerActionConditionJumpOnGround(collision, property, input);
    PlayerActionConditionSquatOnGround* condSquatOnGround = new PlayerActionConditionSquatOnGround(collision, property, input);
    PlayerActionConditionHipDropLandJump* condHipDropLandJump = new PlayerActionConditionHipDropLandJump(animator, collision, input);
    PlayerActionConditionActionCancel* condHipDropCancel = new PlayerActionConditionActionCancel(hipDrop);
    PlayerActionMultiCondition* condHipDropCancelInputMoveOnGround = new PlayerActionMultiCondition();
    condHipDropCancelInputMoveOnGround->append(condHipDropCancel);
    condHipDropCancelInputMoveOnGround->append(condInputMove);
    condHipDropCancelInputMoveOnGround->append(condOnGround);
    PlayerActionConditionActionEnd* condHipDropEnd = new PlayerActionConditionActionEnd(hipDrop);
    PlayerActionMultiCondition* condHipDropEndNotOnGround = new PlayerActionMultiCondition();
    condHipDropEndNotOnGround->append(condHipDropEnd);
    condHipDropEndNotOnGround->append(condNotOnGround);
    PlayerActionMultiCondition* condHipDropEndOnGround = new PlayerActionMultiCondition();
    condHipDropEndOnGround->append(condHipDropEnd);
    condHipDropEndOnGround->append(condOnGround);
    PlayerActionConditionWallSlideLand* condWallSlideLand = new PlayerActionConditionWallSlideLand(collision);
    PlayerActionConditionLeaveBackWall* condLeaveBackWall = new PlayerActionConditionLeaveBackWall(input, collision);
    PlayerActionConditionJumpAtBackWall* condJumpAtBackWall = new PlayerActionConditionJumpAtBackWall(input, collision);
    PlayerActionConditionDamage* condDamage = new PlayerActionConditionDamage(trigger, damageInvalidTimer);
    PlayerActionConditionLastDamage* condLastDamage = new PlayerActionConditionLastDamage(damageKeeper, NULL);
    PlayerActionConditionLastDamage* condBindLastDamage = new PlayerActionConditionLastDamage(damageKeeper, bind);
    PlayerActionConditionFloorCode* condFloorCode1 = new PlayerActionConditionFloorCode(collision, 1, damageInvalidTimer);
    PlayerActionConditionFloorCode* condFloorCode2 = new PlayerActionConditionFloorCode(collision, 2, NULL);
    PlayerActionConditionFloorCode* condFloorCode3 = new PlayerActionConditionFloorCode(collision, 3, NULL);
    PlayerActionConditionDamageSmallCancel* condDamageSmallCancel = new PlayerActionConditionDamageSmallCancel(collision, input, damageSmall);
    PlayerActionConditionDamageSmallEnd* condDamageSmallEnd = new PlayerActionConditionDamageSmallEnd(damageSmall);
    PlayerActionConditionActionEnd* condBindEnd = new PlayerActionConditionActionEnd(bind);
    PlayerActionConditionBindEndJump* condBindEndJump = new PlayerActionConditionBindEndJump(bindPuppetInfo);
    PlayerActionConditionBindEndSquat* condBindEndSquat = new PlayerActionConditionBindEndSquat(bindPuppetInfo);
    PlayerActionConditionBindEndFall* condBindEndFall = new PlayerActionConditionBindEndFall(bindPuppetInfo);
    PlayerActionConditionBindDead* condBindDead = new PlayerActionConditionBindDead(bindPuppetInfo);
    PlayerActionConditionBrake* condBrake = new PlayerActionConditionBrake(property, input, move);
    PlayerActionConditionActionEnd* condBrakeEnd = new PlayerActionConditionActionEnd(brake);
    PlayerActionConditionLandSquat* condLandSquat = new PlayerActionConditionLandSquat(collision, property, input, standUpChecker);
    PlayerActionMultiCondition* condStartRollingEndJump = new PlayerActionMultiCondition();
    condStartRollingEndJump->append(condNotInputSquat);
    condStartRollingEndJump->append(condEnableStandUp);
    condStartRollingEndJump->append(condTriggerJumpOnGround);
    PlayerActionMultiCondition* condTriggerJumpOnGroundNotWearBox = new PlayerActionMultiCondition();
    condTriggerJumpOnGroundNotWearBox->append(condTriggerJumpOnGround);
    condTriggerJumpOnGroundNotWearBox->append(condNotWearBox);
    PlayerActionConditionActionEndFall* condRollingDashEndFall = new PlayerActionConditionActionEndFall(rollingDash, collision);
    PlayerActionConditionActionEndStandUp* condRollingDashEndStandUp = new PlayerActionConditionActionEndStandUp(rollingDash, collision, standUpChecker);
    PlayerActionConditionActionEndSquat* condRollingDashEndSquat = new PlayerActionConditionActionEndSquat(rollingDash, collision, input, standUpChecker);
    PlayerActionConditionActionEndFall* condRollingSlideEndFall = new PlayerActionConditionActionEndFall(rollingSlide, collision);
    PlayerActionConditionActionEndStandUp* condRollingSlideEndStandUp = new PlayerActionConditionActionEndStandUp(rollingSlide, collision, standUpChecker);
    PlayerActionConditionActionEndSquat* condRollingSlideEndSquat = new PlayerActionConditionActionEndSquat(rollingSlide, collision, input, standUpChecker);
    PlayerActionConditionActionEndFall* condRollingSquatEndFall = new PlayerActionConditionActionEndFall(rollingSquat, collision);
    PlayerActionConditionActionEndStandUp* condRollingSquatEndStandUp = new PlayerActionConditionActionEndStandUp(rollingSquat, collision, standUpChecker);
    PlayerActionConditionActionEndSquat* condRollingSquatEndSquat = new PlayerActionConditionActionEndSquat(rollingSquat, collision, input, standUpChecker);
    PlayerActionConditionActionEndSquat* condRollingTailSquatEndSquat = new PlayerActionConditionActionEndSquat(rollingTailSquat, collision, input, standUpChecker);
    PlayerActionConditionActionEndFall* condRollingTailSquatEndFall = new PlayerActionConditionActionEndFall(rollingTailSquat, collision);
    PlayerActionConditionActionEndStandUp* condRollingTailSquatEndStandUp = new PlayerActionConditionActionEndStandUp(rollingTailSquat, collision, standUpChecker);
    PlayerActionConditionActionEndSquat* condRollingTailSlideEndSquat = new PlayerActionConditionActionEndSquat(rollingTailSlide, collision, input, standUpChecker);
    PlayerActionConditionActionEndFall* condRollingTailSlideEndFall = new PlayerActionConditionActionEndFall(rollingTailSlide, collision);
    PlayerActionConditionActionEndStandUp* condRollingTailSlideEndStandUp = new PlayerActionConditionActionEndStandUp(rollingTailSlide, collision, standUpChecker);
    PlayerActionConditionActionEndSquat* condRollingTailDashEndSquat = new PlayerActionConditionActionEndSquat(rollingTailDash, collision, input, standUpChecker);
    PlayerActionConditionActionEndFall* condRollingTailDashEndFall = new PlayerActionConditionActionEndFall(rollingTailDash, collision);
    PlayerActionConditionActionEndStandUp* condRollingTailDashEndStandUp = new PlayerActionConditionActionEndStandUp(rollingTailDash, collision, standUpChecker);
    PlayerActionConditionTrample* condTrample = new PlayerActionConditionTrample(trigger);
    PlayerActionConditionInDeathArea* condInDeathArea = new PlayerActionConditionInDeathArea(property, areaChecker);
    PlayerActionConditionStopOnGround* condStopOnGround = new PlayerActionConditionStopOnGround(property, input, collision);
    PlayerActionConditionAnimEnd* condAnimEnd = new PlayerActionConditionAnimEnd(animator, NULL, -1);
    PlayerActionConditionActionCancelMove* condActionCancelMove = new PlayerActionConditionActionCancelMove(input, collision, land);
    PlayerActionConditionActionCancel* condLandCancel = new PlayerActionConditionActionCancel(land);
    PlayerActionMultiCondition* condTriggerJumpLandCancel = new PlayerActionMultiCondition();
    condTriggerJumpLandCancel->append(condTriggerJump);
    condTriggerJumpLandCancel->append(condLandCancel);
    PlayerActionMultiCondition* condHoldSquatLandCancel = new PlayerActionMultiCondition();
    condHoldSquatLandCancel->append(condHoldSquat);
    condHoldSquatLandCancel->append(condLandCancel);
    PlayerActionMultiCondition* condJumpInputBackNotAttack = new PlayerActionMultiCondition();
    condJumpInputBackNotAttack->append(new PlayerActionConditionJumpInputBack(input, property));
    condJumpInputBackNotAttack->append(condNotAttack);
    PlayerActionMultiCondition* condBrakeEndInputBackNotAttack = new PlayerActionMultiCondition();
    condBrakeEndInputBackNotAttack->append(new PlayerActionConditionBrakeEndInputBack(input, property, brake));
    condBrakeEndInputBackNotAttack->append(condNotAttack);
    PlayerActionConditionInputTurn* condInputTurn = new PlayerActionConditionInputTurn(input, property);
    PlayerActionConditionStop* condStop = new PlayerActionConditionStop(property);
    PlayerActionConditionActionEnd* condTurnEnd = new PlayerActionConditionActionEnd(turn);
    PlayerActionMultiCondition* condTurnEndInputMove = new PlayerActionMultiCondition();
    condTurnEndInputMove->append(condTurnEnd);
    condTurnEndInputMove->append(condInputMove);
    PlayerActionConditionTouchFrontWall* condTouchFrontWall = new PlayerActionConditionTouchFrontWall(collision);
    PlayerActionConditionTouchUpperFrontWall* condTouchUpperFrontWall = new PlayerActionConditionTouchUpperFrontWall(collision);
    PlayerActionConditionWallCode* condWallCode = new PlayerActionConditionWallCode(collision);
    PlayerActionConditionNot* condNotWallCode = new PlayerActionConditionNot(condWallCode);
    PlayerActionConditionInputFront* condInputFront = new PlayerActionConditionInputFront(input, property);
    PlayerActionConditionFaceWall* condFaceWall = new PlayerActionConditionFaceWall(property, collision);
    PlayerActionMultiCondition* condPushWall = new PlayerActionMultiCondition();
    condPushWall->append(condFaceWall);
    condPushWall->append(condTouchUpperFrontWall);
    condPushWall->append(condNotWallCode);
    condPushWall->append(condInputFront);
    PlayerActionConditionFrame* condPushWallFrame = new PlayerActionConditionFrame(15, condPushWall);
    PlayerActionConditionNot* condNotInputMove = new PlayerActionConditionNot(condInputMove);
    PlayerActionConditionNot* condNotInputFront = new PlayerActionConditionNot(condInputFront);
    PlayerActionConditionNot* condNotTouchFrontWall = new PlayerActionConditionNot(condTouchFrontWall);
    PlayerActionConditionTrigger* condTrigger0 = new PlayerActionConditionTrigger(trigger, 0);
    PlayerActionConditionNot* condNotTrigger0 = new PlayerActionConditionNot(condTrigger0);
    PlayerActionConditionTrigger* condTrigger1 = new PlayerActionConditionTrigger(trigger, 1);
    PlayerActionConditionNot* condNotTrigger1 = new PlayerActionConditionNot(condTrigger1);
    PlayerActionMultiCondition* condHitFrontWall = new PlayerActionMultiCondition();
    condHitFrontWall->append(condTouchFrontWall);
    condHitFrontWall->append(condNotTrigger0);
    condHitFrontWall->append(condNotTrigger1);
    PlayerActionMultiCondition* condAnimEndLand = new PlayerActionMultiCondition();
    condAnimEndLand->append(condAnimEnd);
    condAnimEndLand->append(condLand);
    PlayerActionConditionInWater* condInWater = new PlayerActionConditionInWater(property, areaChecker);
    PlayerActionConditionNot* condNotInWater = new PlayerActionConditionNot(condInWater);
    PlayerActionConditionSuperStar* condSuperStar = new PlayerActionConditionSuperStar(superStar);
    PlayerActionMultiCondition* condStartSuperStarJump = new PlayerActionMultiCondition();
    condStartSuperStarJump->append(condTriggerJumpOnGround);
    condStartSuperStarJump->append(condSuperStar);
    condStartSuperStarJump->append(condNotWearBox);
    PlayerActionMultiCondition* condJumpOnGroundSuperStar = new PlayerActionMultiCondition();
    condJumpOnGroundSuperStar->append(condJumpOnGround);
    condJumpOnGroundSuperStar->append(condSuperStar);
    PlayerActionMultiCondition* condHipDropLandJumpSuperStar = new PlayerActionMultiCondition();
    condHipDropLandJumpSuperStar->append(condHipDropLandJump);
    condHipDropLandJumpSuperStar->append(condSuperStar);
    PlayerActionMultiCondition* condStartRollingEndJumpSuperStar = new PlayerActionMultiCondition();
    condStartRollingEndJumpSuperStar->append(condStartRollingEndJump);
    condStartRollingEndJumpSuperStar->append(condSuperStar);
    PlayerActionMultiCondition* condLandCancelStartSuperStarJump = new PlayerActionMultiCondition();
    condLandCancelStartSuperStarJump->append(condStartSuperStarJump);
    condLandCancelStartSuperStarJump->append(condLandCancel);
    PlayerActionConditionActionCancel* condWallHitLandCancel = new PlayerActionConditionActionCancel(wallHitLand);
    PlayerActionMultiConditionOr* condWallHitLandCancelOrAnimEnd = new PlayerActionMultiConditionOr();
    condWallHitLandCancelOrAnimEnd->append(condWallHitLandCancel);
    condWallHitLandCancelOrAnimEnd->append(condAnimEnd);
    PlayerActionMultiCondition* condWallHitLandCancelInputMove = new PlayerActionMultiCondition();
    condWallHitLandCancelInputMove->append(condWallHitLandCancel);
    condWallHitLandCancelInputMove->append(condInputMove);
    PlayerActionMultiCondition* condWallHitLandCancelTriggerJump = new PlayerActionMultiCondition();
    condWallHitLandCancelTriggerJump->append(condWallHitLandCancel);
    condWallHitLandCancelTriggerJump->append(condTriggerJump);
    PlayerActionMultiCondition* condWallHitLandCancelStartSuperStarJump = new PlayerActionMultiCondition();
    condWallHitLandCancelStartSuperStarJump->append(condSuperStar);
    condWallHitLandCancelStartSuperStarJump->append(condWallHitLandCancelTriggerJump);
    PlayerActionMultiConditionOr* condWallHitLandEnd = new PlayerActionMultiConditionOr();
    condWallHitLandEnd->append(condAnimEnd);
    condWallHitLandEnd->append(condWallHitLandCancelInputMove);
    PlayerActionMultiCondition* condKeepSquatWallHitLandEnd = new PlayerActionMultiCondition();
    condKeepSquatWallHitLandEnd->append(condKeepSquat);
    condKeepSquatWallHitLandEnd->append(condWallHitLandEnd);
    PlayerActionMultiCondition* condKeepSquatWallHitLandCancelTriggerJump = new PlayerActionMultiCondition();
    condKeepSquatWallHitLandCancelTriggerJump->append(condKeepSquat);
    condKeepSquatWallHitLandCancelTriggerJump->append(condWallHitLandCancelTriggerJump);
    PlayerActionConditionFlag* condFlag = new PlayerActionConditionFlag(actionFlag);
    PlayerActionConditionNot* condNotFlag = new PlayerActionConditionNot(condFlag);
    PlayerActionConditionUpperPunch* condUpperPunch = new PlayerActionConditionUpperPunch(parts->mUpperPunchTimer);
    PlayerActionConditionNot* condNotUpperPunch = new PlayerActionConditionNot(condUpperPunch);
    PlayerActionMultiCondition* condStartFallSlowly = new PlayerActionMultiCondition();
    condStartFallSlowly->append(condTail);
    condStartFallSlowly->append(condNotFlag);
    condStartFallSlowly->append(condFall);
    condStartFallSlowly->append(condNotOnGround);
    condStartFallSlowly->append(condHoldJump);
    condStartFallSlowly->append(condNotUpperPunch);
    PlayerActionConditionFrame* condFrame3 = new PlayerActionConditionFrame(3, NULL);
    PlayerActionMultiCondition* condJumpBackStartFallSlowly = new PlayerActionMultiCondition();
    condJumpBackStartFallSlowly->append(condEnableStandUp);
    condJumpBackStartFallSlowly->append(condTail);
    condJumpBackStartFallSlowly->append(condNotFlag);
    condJumpBackStartFallSlowly->append(condFall);
    condJumpBackStartFallSlowly->append(condNotOnGround);
    condJumpBackStartFallSlowly->append(condHoldJump);
    condJumpBackStartFallSlowly->append(condFrame3);
    PlayerActionMultiCondition* condEnableStandUpStartHipDrop = new PlayerActionMultiCondition();
    condEnableStandUpStartHipDrop->append(condEnableStandUp);
    condEnableStandUpStartHipDrop->append(condNotTouchCeiling);
    condEnableStandUpStartHipDrop->append(condStartHipDrop);
    PlayerActionMultiCondition* condEnableStandUpStartWallSlide = new PlayerActionMultiCondition();
    condEnableStandUpStartWallSlide->append(condEnableStandUp);
    condEnableStandUpStartWallSlide->append(condStartWallSlide);
    PlayerActionMultiCondition* condEnableStandUpJumpOnGroundSuperStar = new PlayerActionMultiCondition();
    condEnableStandUpJumpOnGroundSuperStar->append(condEnableStandUp);
    condEnableStandUpJumpOnGroundSuperStar->append(condJumpOnGroundSuperStar);
    PlayerActionMultiCondition* condEnableStandUpJumpOnGround = new PlayerActionMultiCondition();
    condEnableStandUpJumpOnGround->append(condEnableStandUp);
    condEnableStandUpJumpOnGround->append(condJumpOnGround);
    PlayerActionMultiCondition* condEnableStandUpTrample = new PlayerActionMultiCondition();
    condEnableStandUpTrample->append(condEnableStandUp);
    condEnableStandUpTrample->append(condTrample);
    PlayerActionMultiConditionOr* condEndFallSlowly = new PlayerActionMultiConditionOr();
    condEndFallSlowly->append(condNotTail);
    condEndFallSlowly->append(condNotHoldJump);
    PlayerActionConditionActionEnd* condSwimHipDropEnd = new PlayerActionConditionActionEnd(swimHipDrop);
    PlayerActionConditionActionEnd* condSwimDiveEnd = new PlayerActionConditionActionEnd(swimDive);
    PlayerActionConditionActionCancel* condSwimTrampleCancel = new PlayerActionConditionActionCancel(swimTrample);
    PlayerActionConditionTriggerPaddle* condTriggerPaddle = new PlayerActionConditionTriggerPaddle(input);
    PlayerActionMultiConditionOr* condInputMoveOrTriggerPaddle = new PlayerActionMultiConditionOr();
    condInputMoveOrTriggerPaddle->append(condInputMove);
    condInputMoveOrTriggerPaddle->append(condTriggerPaddle);
    PlayerActionMultiCondition* condSwimTrampleCancelInput = new PlayerActionMultiCondition();
    condSwimTrampleCancelInput->append(condSwimTrampleCancel);
    condSwimTrampleCancelInput->append(condInputMoveOrTriggerPaddle);
    PlayerActionMultiCondition* condSwimTrampleCancelStartHipDrop = new PlayerActionMultiCondition();
    condSwimTrampleCancelStartHipDrop->append(condSwimTrampleCancel);
    condSwimTrampleCancelStartHipDrop->append(condStartHipDrop);
    PlayerActionConditionActionEnd* condSwimTrampleEnd = new PlayerActionConditionActionEnd(swimTrample);
    PlayerActionConditionCountdown* condCountdown = new PlayerActionConditionCountdown(countdown);
    PlayerActionConditionNot* condNotCountdown = new PlayerActionConditionNot(condCountdown);
    PlayerActionConditionInWaterFlow* condInWaterFlow = new PlayerActionConditionInWaterFlow(waterFlow);
    PlayerActionConditionNot* condNotInWaterFlow = new PlayerActionConditionNot(condInWaterFlow);
    PlayerActionMultiCondition* condStartSwimSquat = new PlayerActionMultiCondition();
    condStartSwimSquat->append(condOnGround);
    condStartSwimSquat->append(condInputSquat);
    condStartSwimSquat->append(condNotCountdown);
    condStartSwimSquat->append(condNotInWaterFlow);
    PlayerActionConditionNearWaterSurface* condNearWaterSurface = new PlayerActionConditionNearWaterSurface(waterHeightChecker, figureStatus);
    PlayerActionConditionNotNearWaterSurface* condNotNearWaterSurface = new PlayerActionConditionNotNearWaterSurface(waterHeightChecker, figureStatus);
    PlayerActionMultiCondition* condInWaterNotNearWaterSurface = new PlayerActionMultiCondition();
    condInWaterNotNearWaterSurface->append(condInWater);
    condInWaterNotNearWaterSurface->append(condNotNearWaterSurface);
    PlayerActionConditionWaterSurface* condWaterSurface = new PlayerActionConditionWaterSurface(waterHeightChecker, property);
    PlayerActionMultiConditionOr* condTriggerJumpOrTrample = new PlayerActionMultiConditionOr();
    condTriggerJumpOrTrample->append(condTriggerJump);
    condTriggerJumpOrTrample->append(condTrample);
    PlayerActionMultiCondition* condStartSwimJump = new PlayerActionMultiCondition();
    condStartSwimJump->append(condWaterSurface);
    condStartSwimJump->append(condTriggerJumpOrTrample);
    PlayerActionConditionEnterWater* condEnterWater = new PlayerActionConditionEnterWater(property, areaChecker);
    PlayerActionConditionNoWaterSurface* condNoWaterSurface = new PlayerActionConditionNoWaterSurface(waterHeightChecker);
    PlayerActionMultiCondition* condNotInWaterNoWaterSurface = new PlayerActionMultiCondition();
    condNotInWaterNoWaterSurface->append(condNotInWater);
    condNotInWaterNoWaterSurface->append(condNoWaterSurface);
    PlayerActionMultiCondition* condInWaterNoWaterSurface = new PlayerActionMultiCondition();
    condInWaterNoWaterSurface->append(condInWater);
    condInWaterNoWaterSurface->append(condNoWaterSurface);
    PlayerActionMultiCondition* condEnterWaterNoWaterSurface = new PlayerActionMultiCondition();
    condEnterWaterNoWaterSurface->append(condEnterWater);
    condEnterWaterNoWaterSurface->append(condNoWaterSurface);
    PlayerActionConditionMiniEnd* condMiniEnd = new PlayerActionConditionMiniEnd(miniEndTrigger);
    PlayerActionMultiCondition* condMiniEndNotEnableStandUp = new PlayerActionMultiCondition();
    condMiniEndNotEnableStandUp->append(condMiniEnd);
    condMiniEndNotEnableStandUp->append(condNotEnableStandUp);
    PlayerActionMultiCondition* condStartPropeller = new PlayerActionMultiCondition();
    condStartPropeller->append(condWearPropeller);
    condStartPropeller->append(condFall);
    condStartPropeller->append(condHoldJump);
    condStartPropeller->append(condNotUpperPunch);
    PlayerActionConditionRaccoonDogSpecial* condRaccoonDogSpecial = new PlayerActionConditionRaccoonDogSpecial(figureStatus);
    PlayerActionConditionTriggerLR* condTriggerLR = new PlayerActionConditionTriggerLR(input);
    PlayerActionMultiCondition* condStartStatue = new PlayerActionMultiCondition();
    condStartStatue->append(condRaccoonDogSpecial);
    condStartStatue->append(condTriggerLR);
    condStartStatue->append(condEnableStandUp);
    condStartStatue->append(condNotWearBox);
    PlayerActionMultiCondition* condStartStatueNotOnGround = new PlayerActionMultiCondition();
    condStartStatueNotOnGround->append(condStartStatue);
    condStartStatueNotOnGround->append(condNotOnGround);
    PlayerActionConditionHoldLR* condHoldLR = new PlayerActionConditionHoldLR(input);
    PlayerActionConditionNot* condNotHoldLR = new PlayerActionConditionNot(condHoldLR);
    PlayerActionConditionActionCancel* condStatueCancel = new PlayerActionConditionActionCancel(statue);
    PlayerActionMultiCondition* condStatueCancelOnGround = new PlayerActionMultiCondition();
    condStatueCancelOnGround->append(condOnGround);
    condStatueCancelOnGround->append(condNotHoldLR);
    condStatueCancelOnGround->append(condStatueCancel);
    PlayerActionConditionActionEnd* condStatueEnd = new PlayerActionConditionActionEnd(statue);
    PlayerActionMultiCondition* condStatueCancelOnGroundInWater = new PlayerActionMultiCondition();
    condStatueCancelOnGroundInWater->append(condStatueCancelOnGround);
    condStatueCancelOnGroundInWater->append(condInWater);
    PlayerActionMultiCondition* condStatueEndInWater = new PlayerActionMultiCondition();
    condStatueEndInWater->append(condStatueEnd);
    condStatueEndInWater->append(condInWater);
    PlayerActionConditionActionCancel* condSwimHipDropCancel = new PlayerActionConditionActionCancel(swimHipDrop);
    PlayerActionMultiConditionOr* condTriggerPaddleOrInputMove = new PlayerActionMultiConditionOr();
    condTriggerPaddleOrInputMove->append(condTriggerPaddle);
    condTriggerPaddleOrInputMove->append(condInputMove);
    PlayerActionMultiCondition* condSwimHipDropCancelInput = new PlayerActionMultiCondition();
    condSwimHipDropCancelInput->append(condTriggerPaddleOrInputMove);
    condSwimHipDropCancelInput->append(condSwimHipDropCancel);
    PlayerActionMultiCondition* condInputMoveBindEndFall = new PlayerActionMultiCondition();
    condInputMoveBindEndFall->append(condInputMove);
    condInputMoveBindEndFall->append(condBindEndFall);
    PlayerActionConditionActionCancel* condPropellerCancel = new PlayerActionConditionActionCancel(propeller);
    PlayerActionMultiCondition* condLandPropellerCancel = new PlayerActionMultiCondition();
    condLandPropellerCancel->append(condLand);
    condLandPropellerCancel->append(condPropellerCancel);
    PlayerActionMultiCondition* condStopOnGroundPropellerCancel = new PlayerActionMultiCondition();
    condStopOnGroundPropellerCancel->append(condStopOnGround);
    condStopOnGroundPropellerCancel->append(condPropellerCancel);
    PlayerActionConditionFallFar* condFallFar = new PlayerActionConditionFallFar(fallDistance);
    PlayerActionMultiCondition* condFallFarOnGround = new PlayerActionMultiCondition();
    condFallFarOnGround->append(condFallFar);
    condFallFarOnGround->append(condOnGround);
    PlayerActionConditionSlowerThan* condSquatSlideEndSpeed = new PlayerActionConditionSlowerThan(property, playerConst->getSquatSlideEndSpeed());
    PlayerActionConditionAnimEnd* condAnimEndTailAttackSquatGround = new PlayerActionConditionAnimEnd(animator, "TailAttackSquatGround", -1);
    PlayerActionConditionAnimEnd* condAnimEndTailAttackSquatAir = new PlayerActionConditionAnimEnd(animator, "TailAttackSquatAir", -1);
    PlayerActionMultiCondition* condSquatSlideEnd = new PlayerActionMultiCondition();
    condSquatSlideEnd->append(condSquatSlideEndSpeed);
    condSquatSlideEnd->append(condAnimEndTailAttackSquatGround);
    condSquatSlideEnd->append(condAnimEndTailAttackSquatAir);
    PlayerActionMultiCondition* condNotInputSquatNotOnGroundEnableStandUp = new PlayerActionMultiCondition();
    condNotInputSquatNotOnGroundEnableStandUp->append(condNotInputSquat);
    condNotInputSquatNotOnGroundEnableStandUp->append(condNotOnGround);
    condNotInputSquatNotOnGroundEnableStandUp->append(condEnableStandUp);
    PlayerActionMultiCondition* condNotInputSquatOnGroundEnableStandUp = new PlayerActionMultiCondition();
    condNotInputSquatOnGroundEnableStandUp->append(condNotInputSquat);
    condNotInputSquatOnGroundEnableStandUp->append(condOnGround);
    condNotInputSquatOnGroundEnableStandUp->append(condEnableStandUp);
    PlayerActionConditionAnimEnd* condAnimEndSquatEnd = new PlayerActionConditionAnimEnd(animator, "SquatEnd", -1);
    PlayerActionConditionDashFront* condDashFront = new PlayerActionConditionDashFront(input, property);
    PlayerActionMultiCondition* condDashFrontInputSquatOnGround = new PlayerActionMultiCondition();
    condDashFrontInputSquatOnGround->append(condDashFront);
    condDashFrontInputSquatOnGround->append(condInputSquat);
    condDashFrontInputSquatOnGround->append(condOnGround);
    PlayerActionMultiCondition* condInputSquatOnGround = new PlayerActionMultiCondition();
    condInputSquatOnGround->append(condInputSquat);
    condInputSquatOnGround->append(condOnGround);
    PlayerActionConditionSquatJumpCharged* condSquatJumpCharged = new PlayerActionConditionSquatJumpCharged(squat);
    PlayerActionConditionNot* condNotSlowerThan1 = new PlayerActionConditionNot(condSlowerThan1);
    PlayerActionMultiConditionOr* condChargedOrFast = new PlayerActionMultiConditionOr();
    condChargedOrFast->append(condSquatJumpCharged);
    condChargedOrFast->append(condNotSlowerThan1);
    PlayerActionMultiCondition* condChargedOrFastTriggerJump = new PlayerActionMultiCondition();
    condChargedOrFastTriggerJump->append(condTriggerJumpOnGroundNotWearBox);
    condChargedOrFastTriggerJump->append(condChargedOrFast);
    PlayerActionMultiCondition* condChargedOrFastTriggerAction = new PlayerActionMultiCondition();
    condChargedOrFastTriggerAction->append(condChargedOrFast);
    condChargedOrFastTriggerAction->append(condTriggerActionOnGround);
    PlayerActionConditionFrame* condFallSlowlyFrame = new PlayerActionConditionFrame(playerConst->getJumpBroadFallSlowlyFrame(), NULL);
    PlayerActionMultiCondition* condJumpBroadStartFallSlowly = new PlayerActionMultiCondition();
    condJumpBroadStartFallSlowly->append(condStartFallSlowly);
    condJumpBroadStartFallSlowly->append(condFallSlowlyFrame);
    PlayerActionMultiCondition* condFallInWater = new PlayerActionMultiCondition();
    condFallInWater->append(condFall);
    condFallInWater->append(condInWater);
    PlayerActionMultiCondition* condEnableStandUpNotOnGround = new PlayerActionMultiCondition();
    condEnableStandUpNotOnGround->append(condEnableStandUp);
    condEnableStandUpNotOnGround->append(condNotOnGround);
    PlayerActionMultiConditionOr* condBindEndOrBindEndJump = new PlayerActionMultiConditionOr();
    condBindEndOrBindEndJump->append(condBindEnd);
    condBindEndOrBindEndJump->append(condBindEndJump);
    PlayerActionMultiCondition* condBindEndInWater = new PlayerActionMultiCondition();
    condBindEndInWater->append(condBindEndOrBindEndJump);
    condBindEndInWater->append(condInWater);
    PlayerActionMultiCondition* condWaitTriggerJump = new PlayerActionMultiCondition();
    condWaitTriggerJump->append(condTriggerJump);
    condWaitTriggerJump->append(condOnGround);
    PlayerActionMultiCondition* condEnableStandUpInWaterFlow = new PlayerActionMultiCondition();
    condEnableStandUpInWaterFlow->append(condEnableStandUp);
    condEnableStandUpInWaterFlow->append(condInWaterFlow);
    PlayerActionMultiCondition* condSwimStartHipDrop = new PlayerActionMultiCondition();
    condSwimStartHipDrop->append(condNotOnGround);
    condSwimStartHipDrop->append(condStartHipDrop);

    // The same from almost every action.
    PlayerActionEdgeList* deathEdges = new PlayerActionEdgeList(5);
    deathEdges->append(condLastDamage, deadNode);
    deathEdges->append(condFloorCode2, deadNode);
    deathEdges->append(condFloorCode3, deadNode);
    deathEdges->append(condInDeathArea, fallDownNode);
    PlayerActionEdgeList* waterEdges = new PlayerActionEdgeList(2);
    waterEdges->append(condInWaterNoWaterSurface, swimStandNode);
    waterEdges->append(condInWater, swimSurfaceNode);

    // Which action follows which.
    appendEdges(moveNode, deathEdges);
    appendEdges(moveNode, waterEdges);
    moveNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    moveNode->appendEdge(condStartSuperStarJump, superStarJumpNode);
    moveNode->appendEdge(condTriggerJump, jumpNode);
    moveNode->appendEdge(condTrample, trampleJumpNode);
    moveNode->appendEdge(condNotOnGround, fallNode);
    moveNode->appendEdge(condPushWallFrame, pushNode);
    moveNode->appendEdge(condDashFrontInputSquatOnGround, dashSquatSlideNode);
    moveNode->appendEdge(condInputSquatOnGround, squatSlideNode);
    moveNode->appendEdge(condBrake, brakeNode);
    moveNode->appendEdge(condStop, waitNode);

    appendEdges(waitNode, deathEdges);
    appendEdges(waitNode, waterEdges);
    waitNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    waitNode->appendEdge(condStartSuperStarJump, superStarJumpNode);
    waitNode->appendEdge(condWaitTriggerJump, jumpNode);
    waitNode->appendEdge(condTrample, trampleJumpNode);
    waitNode->appendEdge(condNotOnGround, fallNode);
    waitNode->appendEdge(condHoldSquat, squatNode);
    waitNode->appendEdge(condInputTurn, turnNode);
    waitNode->appendEdge(condInputMove, moveNode);

    appendEdges(turnNode, deathEdges);
    appendEdges(turnNode, waterEdges);
    turnNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    turnNode->appendEdge(condStartSuperStarJump, superStarJumpNode);
    turnNode->appendEdge(condTriggerJump, jumpNode);
    turnNode->appendEdge(condTrample, trampleJumpNode);
    turnNode->appendEdge(condNotOnGround, fallNode);
    turnNode->appendEdge(condHoldSquat, squatNode);
    turnNode->appendEdge(condTurnEndInputMove, moveNode);
    turnNode->appendEdge(condTurnEnd, waitNode);

    appendEdges(jumpNode, deathEdges);
    appendEdges(jumpNode, waterEdges);
    jumpNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    jumpNode->appendEdge(condStartStatue, statueNode);
    jumpNode->appendEdge(condStartHipDrop, hipDropNode);
    jumpNode->appendEdge(condStartWallSlide, wallSlideNode);
    jumpNode->appendEdge(condFallFarOnGround, landStiffenNode);
    jumpNode->appendEdge(condJumpOnGroundSuperStar, superStarJumpNode);
    jumpNode->appendEdge(condJumpOnGround, jumpNode);
    jumpNode->appendEdge(condStopOnGround, landNode);
    jumpNode->appendEdge(condLand, moveNode);
    jumpNode->appendEdge(condTrample, trampleJumpNode);
    jumpNode->appendEdge(condStartPropeller, propellerNode);
    jumpNode->appendEdge(condStartFallSlowly, fallSlowlyNode);

    appendEdges(fallNode, deathEdges);
    appendEdges(fallNode, waterEdges);
    fallNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    fallNode->appendEdge(condStartStatue, statueNode);
    fallNode->appendEdge(condStartHipDrop, hipDropNode);
    fallNode->appendEdge(condStartWallSlide, wallSlideNode);
    fallNode->appendEdge(condFallFarOnGround, landStiffenNode);
    fallNode->appendEdge(condJumpOnGroundSuperStar, superStarJumpNode);
    fallNode->appendEdge(condJumpOnGround, jumpNode);
    fallNode->appendEdge(condStopOnGround, landNode);
    fallNode->appendEdge(condLand, moveNode);
    fallNode->appendEdge(condTrample, trampleJumpNode);
    fallNode->appendEdge(condStartPropeller, propellerNode);
    fallNode->appendEdge(condStartFallSlowly, fallSlowlyNode);

    appendEdges(bindEndFallNode, deathEdges);
    appendEdges(bindEndFallNode, waterEdges);
    bindEndFallNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    bindEndFallNode->appendEdge(condStartStatue, statueNode);
    bindEndFallNode->appendEdge(condStartHipDrop, hipDropNode);
    bindEndFallNode->appendEdge(condStartWallSlide, wallSlideNode);
    bindEndFallNode->appendEdge(condFallFarOnGround, landStiffenNode);
    bindEndFallNode->appendEdge(condJumpOnGroundSuperStar, superStarJumpNode);
    bindEndFallNode->appendEdge(condJumpOnGround, jumpNode);
    bindEndFallNode->appendEdge(condStopOnGround, landNode);
    bindEndFallNode->appendEdge(condLand, moveNode);
    bindEndFallNode->appendEdge(condTrample, trampleJumpNode);
    bindEndFallNode->appendEdge(condStartPropeller, propellerNode);
    bindEndFallNode->appendEdge(condStartFallSlowly, fallSlowlyNode);

    appendEdges(bindEndJumpNode, deathEdges);
    appendEdges(bindEndJumpNode, waterEdges);
    bindEndJumpNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    bindEndJumpNode->appendEdge(condStartStatue, statueNode);
    bindEndJumpNode->appendEdge(condStartHipDrop, hipDropNode);
    bindEndJumpNode->appendEdge(condStartWallSlide, wallSlideNode);
    bindEndJumpNode->appendEdge(condFallFarOnGround, landStiffenNode);
    bindEndJumpNode->appendEdge(condJumpOnGroundSuperStar, superStarJumpNode);
    bindEndJumpNode->appendEdge(condJumpOnGround, jumpNode);
    bindEndJumpNode->appendEdge(condStopOnGround, landNode);
    bindEndJumpNode->appendEdge(condLand, moveNode);
    bindEndJumpNode->appendEdge(condTrample, trampleJumpNode);
    bindEndJumpNode->appendEdge(condStartPropeller, propellerNode);
    bindEndJumpNode->appendEdge(condStartFallSlowly, fallSlowlyNode);

    appendEdges(wallJumpNode, deathEdges);
    appendEdges(wallJumpNode, waterEdges);
    wallJumpNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    wallJumpNode->appendEdge(condStartStatue, statueNode);
    wallJumpNode->appendEdge(condStartHipDrop, hipDropNode);
    wallJumpNode->appendEdge(condStartWallSlide, wallSlideNode);
    wallJumpNode->appendEdge(condFallFarOnGround, landStiffenNode);
    wallJumpNode->appendEdge(condJumpOnGroundSuperStar, superStarJumpNode);
    wallJumpNode->appendEdge(condJumpOnGround, jumpNode);
    wallJumpNode->appendEdge(condStopOnGround, landNode);
    wallJumpNode->appendEdge(condLand, moveNode);
    wallJumpNode->appendEdge(condTrample, trampleJumpNode);
    wallJumpNode->appendEdge(condStartPropeller, propellerNode);
    wallJumpNode->appendEdge(condStartFallSlowly, fallSlowlyNode);

    appendEdges(trampleJumpNode, deathEdges);
    appendEdges(trampleJumpNode, waterEdges);
    trampleJumpNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    trampleJumpNode->appendEdge(condStartStatue, statueNode);
    trampleJumpNode->appendEdge(condStartHipDrop, hipDropNode);
    trampleJumpNode->appendEdge(condStartWallSlide, wallSlideNode);
    trampleJumpNode->appendEdge(condFallFarOnGround, landStiffenNode);
    trampleJumpNode->appendEdge(condJumpOnGroundSuperStar, superStarJumpNode);
    trampleJumpNode->appendEdge(condJumpOnGround, jumpNode);
    trampleJumpNode->appendEdge(condStopOnGround, landNode);
    trampleJumpNode->appendEdge(condLand, moveNode);
    trampleJumpNode->appendEdge(condTrample, trampleJumpNode);
    trampleJumpNode->appendEdge(condStartPropeller, propellerNode);
    trampleJumpNode->appendEdge(condStartFallSlowly, fallSlowlyNode);

    appendEdges(superStarJumpNode, deathEdges);
    appendEdges(superStarJumpNode, waterEdges);
    superStarJumpNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    superStarJumpNode->appendEdge(condStartStatue, statueNode);
    superStarJumpNode->appendEdge(condLandSquat, squatNode);
    superStarJumpNode->appendEdge(condStartHipDrop, hipDropNode);
    superStarJumpNode->appendEdge(condStartWallSlide, wallSlideNode);
    superStarJumpNode->appendEdge(condJumpOnGroundSuperStar, superStarJumpNode);
    superStarJumpNode->appendEdge(condJumpOnGround, jumpNode);
    superStarJumpNode->appendEdge(condStopOnGround, landNode);
    superStarJumpNode->appendEdge(condLand, moveNode);
    superStarJumpNode->appendEdge(condTrample, trampleJumpNode);
    superStarJumpNode->appendEdge(condWearBox, fallNode);
    superStarJumpNode->appendEdge(condStartFallSlowly, fallSlowlyNode);

    appendEdges(squatEndNode, deathEdges);
    appendEdges(squatEndNode, waterEdges);
    squatEndNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    squatEndNode->appendEdge(condAnimEndSquatEnd, waitNode);
    squatEndNode->appendEdge(condTriggerJump, jumpNode);

    appendEdges(dashSquatSlideNode, deathEdges);
    appendEdges(dashSquatSlideNode, waterEdges);
    dashSquatSlideNode->appendEdge(condEnableStandUpTrample, trampleJumpNode);
    dashSquatSlideNode->appendEdge(condNotEnableStandUpTriggerJump, jumpBackNode);
    dashSquatSlideNode->appendEdge(condKeepSquatTriggerJumpStartFrame, jumpBroadShortNode);
    dashSquatSlideNode->appendEdge(condKeepSquatTriggerJump, jumpBroadLongNode);
    dashSquatSlideNode->appendEdge(condStartSuperStarJump, superStarJumpNode);
    dashSquatSlideNode->appendEdge(condTriggerJumpOnGround, jumpNode);
    dashSquatSlideNode->appendEdge(condNotInputSquatNotOnGroundEnableStandUp, fallNode);
    dashSquatSlideNode->appendEdge(condNotInputSquatOnGroundEnableStandUp, squatEndNode);
    dashSquatSlideNode->appendEdge(condSquatSlideEnd, squatNode);
    dashSquatSlideNode->appendEdge(condTailTriggerActionStartFrame, rollingTailSlideNode);
    dashSquatSlideNode->appendEdge(condTailTriggerAction, rollingTailDashNode);
    dashSquatSlideNode->appendEdge(condTriggerActionStartFrame, rollingSlideNode);
    dashSquatSlideNode->appendEdge(condTriggerActionOnGround, rollingDashNode);

    appendEdges(squatSlideNode, deathEdges);
    appendEdges(squatSlideNode, waterEdges);
    squatSlideNode->appendEdge(condEnableStandUpTrample, trampleJumpNode);
    squatSlideNode->appendEdge(condNotEnableStandUpTriggerJump, jumpBackNode);
    squatSlideNode->appendEdge(condKeepSquatTriggerJump, jumpBroadShortNode);
    squatSlideNode->appendEdge(condStartSuperStarJump, superStarJumpNode);
    squatSlideNode->appendEdge(condTriggerJumpOnGround, jumpNode);
    squatSlideNode->appendEdge(condNotInputSquatNotOnGroundEnableStandUp, fallNode);
    squatSlideNode->appendEdge(condNotInputSquatOnGroundEnableStandUp, squatEndNode);
    squatSlideNode->appendEdge(condSquatSlideEnd, squatNode);
    squatSlideNode->appendEdge(condTailTriggerAction, rollingTailSlideNode);
    squatSlideNode->appendEdge(condTriggerActionOnGround, rollingSlideNode);

    appendEdges(tailSquatSlideNode, deathEdges);
    appendEdges(tailSquatSlideNode, waterEdges);
    tailSquatSlideNode->appendEdge(condNotEnableStandUpTriggerJump, jumpBackNode);
    tailSquatSlideNode->appendEdge(condKeepSquatTriggerJump, jumpBackNode);
    tailSquatSlideNode->appendEdge(condStartSuperStarJump, superStarJumpNode);
    tailSquatSlideNode->appendEdge(condTriggerJumpOnGround, jumpNode);
    tailSquatSlideNode->appendEdge(condNotInputSquatNotOnGroundEnableStandUp, fallNode);
    tailSquatSlideNode->appendEdge(condNotInputSquatOnGroundEnableStandUp, squatEndNode);
    tailSquatSlideNode->appendEdge(condSquatSlideEnd, squatNode);
    tailSquatSlideNode->appendEdge(condTailTriggerAction, rollingTailSquatNode);
    tailSquatSlideNode->appendEdge(condTriggerActionOnGround, rollingSlideNode);

    appendEdges(squatNode, deathEdges);
    appendEdges(squatNode, waterEdges);
    squatNode->appendEdge(condEnableStandUpTrample, trampleJumpNode);
    squatNode->appendEdge(condKeepSquatTriggerJump, jumpBackNode);
    squatNode->appendEdge(condStartSuperStarJump, superStarJumpNode);
    squatNode->appendEdge(condTriggerJumpOnGround, jumpNode);
    squatNode->appendEdge(condTailTriggerActionSlow, rollingTailSquatNode);
    squatNode->appendEdge(condTailTriggerActionSquat, rollingTailSlideNode);
    squatNode->appendEdge(condChargedOrFastTriggerAction, rollingSlideNode);
    squatNode->appendEdge(condTriggerActionOnGround, rollingSquatNode);
    squatNode->appendEdge(condNotKeepSquatOnGround, squatEndNode);
    squatNode->appendEdge(condNotKeepSquat, fallNode);

    appendEdges(jumpBackNode, deathEdges);
    appendEdges(jumpBackNode, waterEdges);
    jumpBackNode->appendEdge(condStartStatue, statueNode);
    jumpBackNode->appendEdge(condLandSquat, squatNode);
    jumpBackNode->appendEdge(condEnableStandUpStartHipDrop, hipDropNode);
    jumpBackNode->appendEdge(condEnableStandUpStartWallSlide, wallSlideNode);
    jumpBackNode->appendEdge(condEnableStandUpJumpOnGroundSuperStar, superStarJumpNode);
    jumpBackNode->appendEdge(condEnableStandUpJumpOnGround, jumpNode);
    jumpBackNode->appendEdge(condStopOnGround, wallHitLandNode);
    jumpBackNode->appendEdge(condLand, wallHitLandNode);
    jumpBackNode->appendEdge(condEnableStandUpTrample, trampleJumpNode);
    jumpBackNode->appendEdge(condJumpBackStartFallSlowly, fallSlowlyNode);

    appendEdges(hipDropNode, deathEdges);
    hipDropNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    hipDropNode->appendEdge(condInWater, swimDiveNode);
    hipDropNode->appendEdge(condHipDropLandJumpSuperStar, superStarJumpNode);
    hipDropNode->appendEdge(condTrample, trampleJumpNode);
    hipDropNode->appendEdge(condHipDropLandJump, jumpNode);
    hipDropNode->appendEdge(condHipDropCancelInputMoveOnGround, moveNode);
    hipDropNode->appendEdge(condHipDropEndNotOnGround, fallNode);
    hipDropNode->appendEdge(condHipDropEndOnGround, waitNode);

    appendEdges(wallSlideNode, deathEdges);
    appendEdges(wallSlideNode, waterEdges);
    wallSlideNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    wallSlideNode->appendEdge(condWallSlideLand, landNode);
    wallSlideNode->appendEdge(condTrample, trampleJumpNode);
    wallSlideNode->appendEdge(condLeaveBackWall, wallSlideFallNode);
    wallSlideNode->appendEdge(condJumpAtBackWall, wallJumpNode);

    appendEdges(rollingJumpSquatNode, deathEdges);
    appendEdges(rollingJumpSquatNode, waterEdges);
    rollingJumpSquatNode->appendEdge(condStartStatue, statueNode);
    rollingJumpSquatNode->appendEdge(condHitFrontWall, wallHitNode);
    rollingJumpSquatNode->appendEdge(condLandSquat, squatSlideNode);
    rollingJumpSquatNode->appendEdge(condFallFarOnGround, landStiffenNode);
    rollingJumpSquatNode->appendEdge(condStopOnGround, landNode);
    rollingJumpSquatNode->appendEdge(condLand, moveNode);

    appendEdges(rollingJumpSlideNode, deathEdges);
    appendEdges(rollingJumpSlideNode, waterEdges);
    rollingJumpSlideNode->appendEdge(condStartStatue, statueNode);
    rollingJumpSlideNode->appendEdge(condHitFrontWall, wallHitNode);
    rollingJumpSlideNode->appendEdge(condLandSquat, squatSlideNode);
    rollingJumpSlideNode->appendEdge(condFallFarOnGround, landStiffenNode);
    rollingJumpSlideNode->appendEdge(condStopOnGround, landNode);
    rollingJumpSlideNode->appendEdge(condLand, moveNode);

    appendEdges(rollingJumpDashNode, deathEdges);
    appendEdges(rollingJumpDashNode, waterEdges);
    rollingJumpDashNode->appendEdge(condHitFrontWall, wallHitNode);
    rollingJumpDashNode->appendEdge(condLandSquat, dashSquatSlideNode);
    rollingJumpDashNode->appendEdge(condFallFarOnGround, landStiffenNode);
    rollingJumpDashNode->appendEdge(condStopOnGround, landNode);
    rollingJumpDashNode->appendEdge(condLand, moveNode);

    appendEdges(rollingJumpTailSquatNode, deathEdges);
    appendEdges(rollingJumpTailSquatNode, waterEdges);
    rollingJumpTailSquatNode->appendEdge(condStartStatue, statueNode);
    rollingJumpTailSquatNode->appendEdge(condHitFrontWall, wallHitNode);
    rollingJumpTailSquatNode->appendEdge(condLandSquat, tailSquatSlideNode);
    rollingJumpTailSquatNode->appendEdge(condFallFarOnGround, landStiffenNode);
    rollingJumpTailSquatNode->appendEdge(condStopOnGround, landNode);
    rollingJumpTailSquatNode->appendEdge(condLand, moveNode);

    appendEdges(rollingJumpTailSquatFastNode, deathEdges);
    appendEdges(rollingJumpTailSquatFastNode, waterEdges);
    rollingJumpTailSquatFastNode->appendEdge(condStartStatue, statueNode);
    rollingJumpTailSquatFastNode->appendEdge(condHitFrontWall, wallHitNode);
    rollingJumpTailSquatFastNode->appendEdge(condLandSquat, tailSquatSlideNode);
    rollingJumpTailSquatFastNode->appendEdge(condFallFarOnGround, landStiffenNode);
    rollingJumpTailSquatFastNode->appendEdge(condStopOnGround, landNode);
    rollingJumpTailSquatFastNode->appendEdge(condLand, moveNode);

    appendEdges(wallHitNode, deathEdges);
    appendEdges(wallHitNode, waterEdges);
    wallHitNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    wallHitNode->appendEdge(condLand, wallHitLandNode);
    wallHitNode->appendEdge(condLandSquat, squatNode);
    wallHitNode->appendEdge(condAnimEnd, fallNode);

    appendEdges(wallHitLandNode, deathEdges);
    appendEdges(wallHitLandNode, waterEdges);
    wallHitLandNode->appendEdge(condNotOnGround, squatNode);
    wallHitLandNode->appendEdge(condKeepSquatWallHitLandCancelTriggerJump, jumpBackNode);
    wallHitLandNode->appendEdge(condKeepSquatWallHitLandEnd, squatNode);
    wallHitLandNode->appendEdge(condWallHitLandCancelStartSuperStarJump, superStarJumpNode);
    wallHitLandNode->appendEdge(condWallHitLandCancelTriggerJump, jumpNode);
    wallHitLandNode->appendEdge(condWallHitLandCancelInputMove, moveNode);
    wallHitLandNode->appendEdge(condAnimEnd, waitNode);

    damageSmallNode->appendEdge(condFloorCode2, deadNode);
    damageSmallNode->appendEdge(condFloorCode3, deadNode);
    damageSmallNode->appendEdge(condInDeathArea, fallDownNode);
    damageSmallNode->appendEdge(condLastDamage, deadNode);
    appendEdges(damageSmallNode, waterEdges);
    damageSmallNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    damageSmallNode->appendEdge(condDamageSmallCancel, moveNode);
    damageSmallNode->appendEdge(condDamageSmallEnd, fallNode);

    mBindNode->appendEdge(condBindLastDamage, bindDeadNode);
    mBindNode->appendEdge(condBindDead, bindDeadNode);
    mBindNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    mBindNode->appendEdge(condBindEndInWater, bindEndSwimStandNode);
    mBindNode->appendEdge(condInputMoveBindEndFall, moveNode);
    mBindNode->appendEdge(condBindEndFall, waitNode);
    mBindNode->appendEdge(condBindEndJump, bindEndJumpNode);
    mBindNode->appendEdge(condBindEndSquat, squatNode);
    mBindNode->appendEdge(condBindEnd, bindEndFallNode);

    appendEdges(brakeNode, deathEdges);
    appendEdges(brakeNode, waterEdges);
    brakeNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    brakeNode->appendEdge(condNotOnGround, fallNode);
    brakeNode->appendEdge(condJumpInputBackNotAttack, jumpTurnNode);
    brakeNode->appendEdge(condStartSuperStarJump, superStarJumpNode);
    brakeNode->appendEdge(condTriggerJump, jumpNode);
    brakeNode->appendEdge(condBrakeEndInputBackNotAttack, brakeTurnNode);
    brakeNode->appendEdge(condBrakeEnd, moveNode);

    appendEdges(brakeTurnNode, deathEdges);
    appendEdges(brakeTurnNode, waterEdges);
    brakeTurnNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    brakeTurnNode->appendEdge(condNotOnGround, fallNode);
    brakeTurnNode->appendEdge(condAnimEnd, moveNode);
    brakeTurnNode->appendEdge(condTriggerJump, jumpTurnNode);

    appendEdges(jumpBroadLongNode, deathEdges);
    appendEdges(jumpBroadLongNode, waterEdges);
    jumpBroadLongNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    jumpBroadLongNode->appendEdge(condHitFrontWall, wallHitNode);
    jumpBroadLongNode->appendEdge(condStartStatue, statueNode);
    jumpBroadLongNode->appendEdge(condFallFarOnGround, landStiffenNode);
    jumpBroadLongNode->appendEdge(condLandSquat, dashSquatSlideNode);
    jumpBroadLongNode->appendEdge(condFallOnGroundInputMove, moveNode);
    jumpBroadLongNode->appendEdge(condFallOnGround, landNode);
    jumpBroadLongNode->appendEdge(condTrample, trampleJumpNode);
    jumpBroadLongNode->appendEdge(condJumpBroadStartFallSlowly, fallSlowlyNode);

    appendEdges(jumpBroadShortNode, deathEdges);
    appendEdges(jumpBroadShortNode, waterEdges);
    jumpBroadShortNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    jumpBroadShortNode->appendEdge(condHitFrontWall, wallHitNode);
    jumpBroadShortNode->appendEdge(condStartStatue, statueNode);
    jumpBroadShortNode->appendEdge(condFallFarOnGround, landStiffenNode);
    jumpBroadShortNode->appendEdge(condLandSquat, squatSlideNode);
    jumpBroadShortNode->appendEdge(condFallOnGroundInputMove, moveNode);
    jumpBroadShortNode->appendEdge(condFallOnGround, landNode);
    jumpBroadShortNode->appendEdge(condTrample, trampleJumpNode);
    jumpBroadShortNode->appendEdge(condJumpBroadStartFallSlowly, fallSlowlyNode);

    appendEdges(jumpTurnNode, deathEdges);
    appendEdges(jumpTurnNode, waterEdges);
    jumpTurnNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    jumpTurnNode->appendEdge(condStartStatue, statueNode);
    jumpTurnNode->appendEdge(condFallFarOnGround, landStiffenNode);
    jumpTurnNode->appendEdge(condJumpOnGroundSuperStar, superStarJumpNode);
    jumpTurnNode->appendEdge(condJumpOnGround, jumpNode);
    jumpTurnNode->appendEdge(condStopOnGround, landNode);
    jumpTurnNode->appendEdge(condLand, moveNode);
    jumpTurnNode->appendEdge(condStartWallSlide, wallSlideNode);
    jumpTurnNode->appendEdge(condTrample, trampleJumpNode);
    jumpTurnNode->appendEdge(condStartHipDrop, hipDropNode);
    jumpTurnNode->appendEdge(condStartPropeller, propellerNode);
    jumpTurnNode->appendEdge(condStartFallSlowly, fallSlowlyNode);

    appendEdges(rollingSquatNode, deathEdges);
    appendEdges(rollingSquatNode, waterEdges);
    rollingSquatNode->appendEdge(condHitFrontWall, wallHitNode);
    rollingSquatNode->appendEdge(condRollingSquatEndFall, fallNode);
    rollingSquatNode->appendEdge(condRollingSquatEndSquat, squatSlideNode);
    rollingSquatNode->appendEdge(condRollingSquatEndStandUp, moveNode);
    rollingSquatNode->appendEdge(condStartRollingEndJumpSuperStar, superStarJumpNode);
    rollingSquatNode->appendEdge(condStartRollingEndJump, rollingEndJumpNode);
    rollingSquatNode->appendEdge(condTriggerJumpOnGroundNotWearBox, rollingJumpSquatNode);

    appendEdges(rollingSlideNode, deathEdges);
    appendEdges(rollingSlideNode, waterEdges);
    rollingSlideNode->appendEdge(condHitFrontWall, wallHitNode);
    rollingSlideNode->appendEdge(condRollingSlideEndFall, fallNode);
    rollingSlideNode->appendEdge(condRollingSlideEndSquat, squatSlideNode);
    rollingSlideNode->appendEdge(condRollingSlideEndStandUp, moveNode);
    rollingSlideNode->appendEdge(condStartRollingEndJumpSuperStar, superStarJumpNode);
    rollingSlideNode->appendEdge(condStartRollingEndJump, rollingEndJumpNode);
    rollingSlideNode->appendEdge(condTriggerJumpOnGroundNotWearBox, rollingJumpSlideNode);

    appendEdges(rollingDashNode, deathEdges);
    appendEdges(rollingDashNode, waterEdges);
    rollingDashNode->appendEdge(condHitFrontWall, wallHitNode);
    rollingDashNode->appendEdge(condRollingDashEndFall, fallNode);
    rollingDashNode->appendEdge(condRollingDashEndSquat, dashSquatSlideNode);
    rollingDashNode->appendEdge(condRollingDashEndStandUp, moveNode);
    rollingDashNode->appendEdge(condStartRollingEndJumpSuperStar, superStarJumpNode);
    rollingDashNode->appendEdge(condStartRollingEndJump, rollingEndJumpNode);
    rollingDashNode->appendEdge(condTriggerJumpOnGroundNotWearBox, rollingJumpDashNode);

    appendEdges(rollingTailSquatNode, deathEdges);
    appendEdges(rollingTailSquatNode, waterEdges);
    rollingTailSquatNode->appendEdge(condRollingTailSquatEndFall, fallNode);
    rollingTailSquatNode->appendEdge(condRollingTailSquatEndSquat, tailSquatSlideNode);
    rollingTailSquatNode->appendEdge(condRollingTailSquatEndStandUp, moveNode);
    rollingTailSquatNode->appendEdge(condStartRollingEndJumpSuperStar, superStarJumpNode);
    rollingTailSquatNode->appendEdge(condStartRollingEndJump, rollingEndJumpNode);
    rollingTailSquatNode->appendEdge(condChargedOrFastTriggerJump, rollingJumpTailSquatFastNode);
    rollingTailSquatNode->appendEdge(condTriggerJumpOnGroundNotWearBox, rollingJumpTailSquatNode);

    appendEdges(rollingTailSlideNode, deathEdges);
    appendEdges(rollingTailSlideNode, waterEdges);
    rollingTailSlideNode->appendEdge(condHitFrontWall, wallHitNode);
    rollingTailSlideNode->appendEdge(condRollingTailSlideEndFall, fallNode);
    rollingTailSlideNode->appendEdge(condRollingTailSlideEndSquat, squatSlideNode);
    rollingTailSlideNode->appendEdge(condRollingTailSlideEndStandUp, moveNode);
    rollingTailSlideNode->appendEdge(condStartRollingEndJumpSuperStar, superStarJumpNode);
    rollingTailSlideNode->appendEdge(condStartRollingEndJump, rollingEndJumpNode);
    rollingTailSlideNode->appendEdge(condTriggerJumpOnGroundNotWearBox, rollingJumpSlideNode);

    appendEdges(rollingTailDashNode, deathEdges);
    appendEdges(rollingTailDashNode, waterEdges);
    rollingTailDashNode->appendEdge(condHitFrontWall, wallHitNode);
    rollingTailDashNode->appendEdge(condRollingTailDashEndFall, fallNode);
    rollingTailDashNode->appendEdge(condRollingTailDashEndSquat, squatSlideNode);
    rollingTailDashNode->appendEdge(condRollingTailDashEndStandUp, moveNode);
    rollingTailDashNode->appendEdge(condStartRollingEndJumpSuperStar, superStarJumpNode);
    rollingTailDashNode->appendEdge(condStartRollingEndJump, rollingEndJumpNode);
    rollingTailDashNode->appendEdge(condTriggerJumpOnGroundNotWearBox, rollingJumpDashNode);

    appendEdges(landNode, deathEdges);
    appendEdges(landNode, waterEdges);
    landNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    landNode->appendEdge(condNotOnGround, fallNode);
    landNode->appendEdge(condLandCancelStartSuperStarJump, superStarJumpNode);
    landNode->appendEdge(condTriggerJumpLandCancel, jumpNode);
    landNode->appendEdge(condHoldSquatLandCancel, squatNode);
    landNode->appendEdge(condActionCancelMove, moveNode);
    landNode->appendEdge(condAnimEnd, waitNode);

    appendEdges(swimStandNode, deathEdges);
    swimStandNode->appendEdge(condMiniEndNotEnableStandUp, swimSquatNode);
    swimStandNode->appendEdge(condStartStatueNotOnGround, statueNode);
    swimStandNode->appendEdge(condNotInWater, jumpNode);
    swimStandNode->appendEdge(condSwimStartHipDrop, swimHipDropNode);
    swimStandNode->appendEdge(condStartSwimSquat, swimSquatNode);
    swimStandNode->appendEdge(condNearWaterSurface, swimSurfaceNode);
    swimStandNode->appendEdge(condNotInWaterNoWaterSurface, fallNode);

    appendEdges(bindEndSwimStandNode, deathEdges);
    bindEndSwimStandNode->appendEdge(condStartStatueNotOnGround, statueNode);
    bindEndSwimStandNode->appendEdge(condNotInWater, jumpNode);
    bindEndSwimStandNode->appendEdge(condSwimStartHipDrop, swimHipDropNode);
    bindEndSwimStandNode->appendEdge(condStartSwimSquat, swimSquatNode);
    bindEndSwimStandNode->appendEdge(condNearWaterSurface, swimSurfaceNode);
    bindEndSwimStandNode->appendEdge(condNotInWaterNoWaterSurface, fallNode);

    appendEdges(swimHipDropNode, deathEdges);
    swimHipDropNode->appendEdge(condTrample, swimTrampleNode);
    swimHipDropNode->appendEdge(condSwimHipDropCancelInput, swimStandNode);
    swimHipDropNode->appendEdge(condSwimHipDropEnd, swimStandNode);

    appendEdges(swimDiveNode, deathEdges);
    swimDiveNode->appendEdge(condTrample, swimTrampleNode);
    swimDiveNode->appendEdge(condSwimDiveEnd, swimStandNode);

    appendEdges(swimTrampleNode, deathEdges);
    swimTrampleNode->appendEdge(condSwimTrampleCancelStartHipDrop, swimHipDropNode);
    swimTrampleNode->appendEdge(condSwimTrampleCancelInput, swimStandNode);
    swimTrampleNode->appendEdge(condSwimTrampleEnd, swimStandNode);
    swimTrampleNode->appendEdge(condNearWaterSurface, swimSurfaceNode);

    appendEdges(swimSquatNode, deathEdges);
    swimSquatNode->appendEdge(condNotKeepSquat, swimStandNode);
    swimSquatNode->appendEdge(condEnableStandUpNotOnGround, swimStandNode);
    swimSquatNode->appendEdge(condEnableStandUpInWaterFlow, swimStandNode);

    appendEdges(swimSurfaceNode, deathEdges);
    swimSurfaceNode->appendEdge(condStartStatueNotOnGround, statueNode);
    swimSurfaceNode->appendEdge(condStartSwimJump, swimJumpNode);
    swimSurfaceNode->appendEdge(condTrample, swimJumpNode);
    swimSurfaceNode->appendEdge(condSwimStartHipDrop, swimHipDropNode);
    swimSurfaceNode->appendEdge(condInWaterNotNearWaterSurface, swimStandNode);
    swimSurfaceNode->appendEdge(condNotInWaterNoWaterSurface, fallNode);

    appendEdges(swimJumpNode, deathEdges);
    swimJumpNode->appendEdge(condEnterWaterNoWaterSurface, swimStandNode);
    swimJumpNode->appendEdge(condTrample, swimJumpNode);
    swimJumpNode->appendEdge(condEnterWater, swimSurfaceNode);
    swimJumpNode->appendEdge(condFallInWater, swimStandNode);
    swimJumpNode->appendEdge(condStartStatue, statueNode);
    swimJumpNode->appendEdge(condStartHipDrop, hipDropNode);
    swimJumpNode->appendEdge(condStartWallSlide, wallSlideNode);
    swimJumpNode->appendEdge(condFallFarOnGround, landStiffenNode);
    swimJumpNode->appendEdge(condJumpOnGroundSuperStar, superStarJumpNode);
    swimJumpNode->appendEdge(condJumpOnGround, jumpNode);
    swimJumpNode->appendEdge(condStopOnGround, landNode);
    swimJumpNode->appendEdge(condLand, moveNode);
    swimJumpNode->appendEdge(condStartPropeller, propellerNode);
    swimJumpNode->appendEdge(condStartFallSlowly, fallSlowlyNode);

    appendEdges(pushNode, deathEdges);
    appendEdges(pushNode, waterEdges);
    pushNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    pushNode->appendEdge(condNotOnGround, fallNode);
    pushNode->appendEdge(condStartSuperStarJump, superStarJumpNode);
    pushNode->appendEdge(condTriggerJump, jumpNode);
    pushNode->appendEdge(condHoldSquat, squatNode);
    pushNode->appendEdge(condNotInputMove, waitNode);
    pushNode->appendEdge(condNotInputFront, moveNode);
    pushNode->appendEdge(condNotTouchFrontWall, moveNode);

    appendEdges(fallSlowlyNode, deathEdges);
    appendEdges(fallSlowlyNode, waterEdges);
    fallSlowlyNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    fallSlowlyNode->appendEdge(condStartStatue, statueNode);
    fallSlowlyNode->appendEdge(condStartHipDrop, hipDropNode);
    fallSlowlyNode->appendEdge(condStartWallSlide, wallSlideNode);
    fallSlowlyNode->appendEdge(condJumpOnGroundSuperStar, superStarJumpNode);
    fallSlowlyNode->appendEdge(condJumpOnGround, jumpNode);
    fallSlowlyNode->appendEdge(condStopOnGround, landNode);
    fallSlowlyNode->appendEdge(condLand, moveNode);
    fallSlowlyNode->appendEdge(condTrample, trampleJumpNode);
    fallSlowlyNode->appendEdge(condStartPropeller, propellerNode);
    fallSlowlyNode->appendEdge(condEndFallSlowly, fallNode);

    appendEdges(rollingEndJumpNode, deathEdges);
    appendEdges(rollingEndJumpNode, waterEdges);
    rollingEndJumpNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    rollingEndJumpNode->appendEdge(condStartStatue, statueNode);
    rollingEndJumpNode->appendEdge(condStartHipDrop, hipDropNode);
    rollingEndJumpNode->appendEdge(condStartWallSlide, wallSlideNode);
    rollingEndJumpNode->appendEdge(condFallFarOnGround, landStiffenNode);
    rollingEndJumpNode->appendEdge(condJumpOnGroundSuperStar, superStarJumpNode);
    rollingEndJumpNode->appendEdge(condJumpOnGround, jumpNode);
    rollingEndJumpNode->appendEdge(condStopOnGround, landNode);
    rollingEndJumpNode->appendEdge(condLand, moveNode);
    rollingEndJumpNode->appendEdge(condTrample, trampleJumpNode);
    rollingEndJumpNode->appendEdge(condStartPropeller, propellerNode);
    rollingEndJumpNode->appendEdge(condStartFallSlowly, fallSlowlyNode);

    appendEdges(wallSlideFallNode, deathEdges);
    appendEdges(wallSlideFallNode, waterEdges);
    wallSlideFallNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    wallSlideFallNode->appendEdge(condStartStatue, statueNode);
    wallSlideFallNode->appendEdge(condStartHipDrop, hipDropNode);
    wallSlideFallNode->appendEdge(condStartWallSlide, wallSlideNode);
    wallSlideFallNode->appendEdge(condFallFarOnGround, landStiffenNode);
    wallSlideFallNode->appendEdge(condJumpOnGroundSuperStar, superStarJumpNode);
    wallSlideFallNode->appendEdge(condJumpOnGround, jumpNode);
    wallSlideFallNode->appendEdge(condStopOnGround, landNode);
    wallSlideFallNode->appendEdge(condLand, moveNode);
    wallSlideFallNode->appendEdge(condTrample, trampleJumpNode);
    wallSlideFallNode->appendEdge(condStartPropeller, propellerNode);
    wallSlideFallNode->appendEdge(condStartFallSlowly, fallSlowlyNode);

    appendEdges(propellerNode, deathEdges);
    appendEdges(propellerNode, waterEdges);
    propellerNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    propellerNode->appendEdge(condStartHipDrop, hipDropNode);
    propellerNode->appendEdge(condStartWallSlide, wallSlideNode);
    propellerNode->appendEdge(condStopOnGroundPropellerCancel, landNode);
    propellerNode->appendEdge(condLandPropellerCancel, moveNode);
    propellerNode->appendEdge(condTrample, trampleJumpNode);
    propellerNode->appendEdge(condNotWearPropeller, fallNode);

    statueNode->appendEdge(condFloorCode2, deadNode);
    statueNode->appendEdge(condFloorCode3, deadNode);
    statueNode->appendEdge(condInDeathArea, fallDownNode);
    statueNode->appendEdge(condStatueCancelOnGroundInWater, swimStandNode);
    statueNode->appendEdge(condStatueEndInWater, swimStandNode);
    statueNode->appendEdge(condStatueCancelOnGround, waitNode);
    statueNode->appendEdge(condStatueEnd, waitNode);
    statueNode->appendEdge(condTrample, trampleJumpNode);
    statueNode->appendEdge(condNotFigureRaccoonDogSpecial, waitNode);

    appendEdges(landStiffenNode, deathEdges);
    appendEdges(landStiffenNode, waterEdges);
    landStiffenNode->appendEdge(condMiniEndNotEnableStandUp, squatNode);
    landStiffenNode->appendEdge(condNotOnGround, fallNode);
    landStiffenNode->appendEdge(condAnimEnd, waitNode);

    PlayerActionGraph* graph = new PlayerActionGraph();
    graph->mCurrentNode = waitNode;
    return graph;
}

PlayerActionGraphBuilder::PlayerActionGraphBuilder()
{
    mBindNode = NULL;
    mDeadNode = NULL;
    mMoveNode = NULL;
    mBindEndListener = NULL;
    mMoveDash = NULL;
    mPropeller = NULL;
    mSwimStandNode = NULL;
    mSwimNode = NULL;
}

void PlayerBindableSensorList::append(al::HitSensor* sensor, f32 depth)
{
    sead::PtrArrayImpl* freeList = mFreeList;
    s32 ptrNum = freeList->mPtrNum;
    if (ptrNum < 0) freeList = NULL;
    if (ptrNum != 0) {
        if (ptrNum > 0) {
            void** ptrs = freeList->mPtrs;
            freeList->mPtrNum = ptrNum - 1;
            freeList = (sead::PtrArrayImpl*)ptrs[ptrNum - 1];
        }
        freeList->mPtrNum = (s32)sensor;
        (f32&)freeList->mPtrNumMax = depth;
        sead::PtrArrayImpl* usedList = mUsedList;
        s32 ptrNum2 = usedList->mPtrNum;
        if (ptrNum2 < usedList->mPtrNumMax) {
            usedList->mPtrs[ptrNum2] = freeList;
            usedList->mPtrNum++;
        }
    }
}

PlayerBindableSensorList::PlayerBindableSensorList()
{
    void* usedList = operator new(0xC);
    if (usedList) {
        field<s32>(usedList, 0x0) = 0;
        field<s32>(usedList, 0x4) = 0;
        field<s32>(usedList, 0x8) = 0;
    } else {
        usedList = NULL;
    }
    mUsedList = (sead::PtrArrayImpl*)usedList;
    void* newFreeList = operator new(0xC);
    if (newFreeList) {
        field<s32>(newFreeList, 0x0) = 0;
        field<s32>(newFreeList, 0x4) = 0;
        field<s32>(newFreeList, 0x8) = 0;
    }
    mFreeList = (sead::PtrArrayImpl*)newFreeList;
    sead::allocatePtrArrayBuffer(mUsedList, toInt(data_003EFAE0), NULL, 4);
    sead::allocatePtrArrayBuffer(mFreeList, toInt(data_003EFAE0), NULL, 4);
    s32 i = 0;
    if (0.0f < data_003EFAE0) {
        do {
            sead::PtrArrayImpl* freeList = mFreeList;
            void* newSensor = operator new(8);
            s32 ptrNum = freeList->mPtrNum;
            if (ptrNum < freeList->mPtrNumMax) {
                freeList->mPtrs[ptrNum] = newSensor;
                freeList->mPtrNum++;
            }
            i++;
        } while ((f32)i < data_003EFAE0);
    }
}

void PlayerCountdown::update()
{
    s32 frame = mFrame;
    if (frame != 0) mFrame = frame - 1;
}

PlayerCountdown::PlayerCountdown()
{
    mFrame = 0;
}

// In water a bubble comes out each time the player has moved far enough.
void PlayerWaterEffect::updateBubble(bool isInWater)
{
    sead::Vector3f appearPosTmp;
    sead::Vector3f frontOffset;
    sead::Vector3f appearPos;
    sead::Vector3f frontOffsetTmp;
    void* deadBubble;
    sead::PtrArrayImpl* liveBubbles = mLiveBubbles;
    void* bubble = (void*)isInWater;
    if (liveBubbles->mPtrNum != 0) {
        sortPtrArray(liveBubbles, (void*)&rp::compareBreathBubble);
        for (;;) {
            sead::PtrArrayImpl* liveBubbles2 = mLiveBubbles;
            s32 ptrNum = liveBubbles2->mPtrNum;
            if (ptrNum == 0) break;
            void* lastBubble = (u32)ptrNum > (u32)(ptrNum - 1) ? liveBubbles2->mPtrs[ptrNum - 1] : NULL;
            if (field<s8>(lastBubble, 0x54) == 0) break;
            sead::PtrArrayImpl* liveBubbles4 = mLiveBubbles;
            s32 ptrNum4 = liveBubbles4->mPtrNum;
            if (ptrNum4 <= 0) {
                deadBubble = NULL;
            } else {
                void** ptrs2 = liveBubbles4->mPtrs;
                liveBubbles4->mPtrNum = ptrNum4 - 1;
                deadBubble = ptrs2[ptrNum4 - 1];
            }
            sead::PtrArrayImpl* freeBubbles2 = mFreeBubbles;
            s32 ptrNum5 = freeBubbles2->mPtrNum;
            if (ptrNum5 < freeBubbles2->mPtrNumMax) {
                freeBubbles2->mPtrs[ptrNum5] = deadBubble;
                freeBubbles2->mPtrNum++;
            }
        }
    }
    if (bubble) {
        PlayerProperty* property = mProperty;
        f32 velocityX = property->mVelocity.x;
        f32 velocityY = property->mVelocity.y;
        f32 velocityZ = property->mVelocity.z;
        f32 restDistance = mBubbleDistance - (__builtin_sqrtf(velocityX * velocityX + velocityY * velocityY + velocityZ * velocityZ) + 5.0f);
        mBubbleDistance = restDistance;
        if (!(restDistance > 0.0f)) {
            sead::PtrArrayImpl* freeBubbles = mFreeBubbles;
            s32 ptrNum2 = freeBubbles->mPtrNum;
            if (ptrNum2 < 0) bubble = NULL;
            if (ptrNum2 != 0) {
                if (ptrNum2 > 0) {
                    void** ptrs = freeBubbles->mPtrs;
                    freeBubbles->mPtrNum = ptrNum2 - 1;
                    bubble = ptrs[ptrNum2 - 1];
                }
                PlayerProperty* property2 = mProperty;
                frontOffsetTmp.setMul(property2->mFrontVec, 50.0f);
                frontOffset = frontOffsetTmp;
                appearPosTmp.setAdd(property2->mPosition, frontOffset);
                appearPos = appearPosTmp;
                al::setTrans((al::LiveActor*)bubble, appearPos);
                al::setVelocity((al::LiveActor*)bubble, mProperty->mVelocity);
                vcall<void>(bubble, 0xC);
                sead::PtrArrayImpl* liveBubbles3 = mLiveBubbles;
                s32 ptrNum3 = liveBubbles3->mPtrNum;
                if (ptrNum3 < liveBubbles3->mPtrNumMax) {
                    liveBubbles3->mPtrs[ptrNum3] = bubble;
                    liveBubbles3->mPtrNum++;
                }
                s32 bubbleIndex = mBubbleIndex;
                f32 nextDistance = data_003EFF58[bubbleIndex];
                mBubbleIndex = bubbleIndex + 1;
                mBubbleDistance = nextDistance;
                if (bubbleIndex + 1 >= 8) mBubbleIndex = 0;
            }
        }
    }
}

void PlayerWaterEffect::updateWaterColumn(bool isInWater)
{
    void* deadWaterColumn;
    sead::PtrArrayImpl* freeWaterColumns2;
    s32 ptrNum3;
    sead::PtrArrayImpl* liveWaterColumns = mLiveWaterColumns;
    void* waterColumn = (void*)isInWater;
    if (liveWaterColumns->mPtrNum != 0) {
        sortPtrArray(liveWaterColumns, (void*)&rp::compareWaterColumn);
        for (;;) {
            sead::PtrArrayImpl* liveWaterColumns2 = mLiveWaterColumns;
            s32 ptrNum = liveWaterColumns2->mPtrNum;
            if (ptrNum == 0) break;
            void* lastWaterColumn = (u32)ptrNum > (u32)(ptrNum - 1) ? liveWaterColumns2->mPtrs[ptrNum - 1] : NULL;
            if (field<s8>(lastWaterColumn, 0x54) == 0) break;
            sead::PtrArrayImpl* liveWaterColumns3 = mLiveWaterColumns;
            s32 ptrNum4 = liveWaterColumns3->mPtrNum;
            if (ptrNum4 <= 0) {
                deadWaterColumn = NULL;
            } else {
                void** ptrs2 = liveWaterColumns3->mPtrs;
                liveWaterColumns3->mPtrNum = ptrNum4 - 1;
                deadWaterColumn = ptrs2[ptrNum4 - 1];
            }
            sead::PtrArrayImpl* freeWaterColumns3 = mFreeWaterColumns;
            s32 ptrNum5 = freeWaterColumns3->mPtrNum;
            if (ptrNum5 < freeWaterColumns3->mPtrNumMax) {
                freeWaterColumns3->mPtrs[ptrNum5] = deadWaterColumn;
                freeWaterColumns3->mPtrNum++;
            }
        }
    }
    if ((u32)mIsInWater != (u32)(s32)waterColumn) {
        sead::PtrArrayImpl* freeWaterColumns = mFreeWaterColumns;
        s32 ptrNum2 = freeWaterColumns->mPtrNum;
        if (ptrNum2 < 0) waterColumn = NULL;
        if (ptrNum2 != 0) {
            if (ptrNum2 > 0) {
                void** ptrs = freeWaterColumns->mPtrs;
                freeWaterColumns->mPtrNum = ptrNum2 - 1;
                waterColumn = ptrs[ptrNum2 - 1];
            }
            PlayerProperty* property = mProperty;
            bool isAppeared = ((EffectObjWaterColumn*)waterColumn)->tryAppear(property->mPosition, property->mVelocity);
            if (!isAppeared) {
                freeWaterColumns2 = mFreeWaterColumns;
                ptrNum3 = freeWaterColumns2->mPtrNum;
                if (ptrNum3 >= freeWaterColumns2->mPtrNumMax) return;
            } else {
                freeWaterColumns2 = mLiveWaterColumns;
                ptrNum3 = freeWaterColumns2->mPtrNum;
                if (ptrNum3 >= freeWaterColumns2->mPtrNumMax) return;
            }
            freeWaterColumns2->mPtrs[ptrNum3] = waterColumn;
            freeWaterColumns2->mPtrNum++;
        }
    }
}

void PlayerWaterEffect::update()
{
    bool v = al::isInWater(mProperty->mPosition);
    updateBubble(v);
    updateWaterColumn(v);
    mIsInWater = v;
    updateRipple();
}

void PlayerWaterEffect::updateRipple()
{
    sead::Vector3f surfacePosTmp;
    sead::Vector3f surfaceOffset;
    sead::Vector3f surfaceOffsetTmp;
    sead::Vector3f surfacePos;
    PlayerWaterHeightChecker* waterHeightChecker = mWaterHeightChecker;
    if (waterHeightChecker->isFoundSurface()) {
        PlayerWaterHeightChecker* waterHeightChecker2 = mWaterHeightChecker;
        if (waterHeightChecker2->getHeight() <= 150.0f) {
            PlayerWaterHeightChecker* waterHeightChecker3 = mWaterHeightChecker;
            if (!(0.0f > waterHeightChecker3->getHeight())) {
                PlayerWaterHeightChecker* waterHeightChecker4 = mWaterHeightChecker;
                PlayerProperty* property = mProperty;
                surfaceOffsetTmp.setMul(property->mOppositeGravity, waterHeightChecker4->getHeight());
                surfaceOffset = surfaceOffsetTmp;
                surfacePosTmp.setAdd(property->mPosition, surfaceOffset);
                surfacePos = surfacePosTmp;
                al::setTrans(mRipple, surfacePos);
                if (!mRipple->mFlags.mIsDead) return;
                al::EffectObj* ripple = mRipple;
                ripple->appear();
                return;
            }
        }
    }
    if (!mRipple->mFlags.mIsDead) {
        al::EffectObj* ripple2 = mRipple;
        ripple2->kill();
    }
}

PlayerWaterEffect::PlayerWaterEffect(PlayerProperty* property, const al::ActorInitInfo& info, PlayerWaterHeightChecker* waterHeightChecker)
{
    void* newFreeBubbles = operator new(0xC);
    if (newFreeBubbles) {
        field<s32>(newFreeBubbles, 0x0) = 0;
        field<s32>(newFreeBubbles, 0x4) = 0;
        field<s32>(newFreeBubbles, 0x8) = 0;
    } else {
        newFreeBubbles = NULL;
    }
    mFreeBubbles = (sead::PtrArrayImpl*)newFreeBubbles;
    void* newLiveBubbles = operator new(0xC);
    if (newLiveBubbles) {
        field<s32>(newLiveBubbles, 0x0) = 0;
        field<s32>(newLiveBubbles, 0x4) = 0;
        field<s32>(newLiveBubbles, 0x8) = 0;
    }
    mLiveBubbles = (sead::PtrArrayImpl*)newLiveBubbles;
    mBubbleDistance = 0.0f;
    mBubbleIndex = 0;
    void* newFreeWaterColumns = operator new(0xC);
    if (newFreeWaterColumns) {
        field<s32>(newFreeWaterColumns, 0x0) = 0;
        field<s32>(newFreeWaterColumns, 0x4) = 0;
        field<s32>(newFreeWaterColumns, 0x8) = 0;
    }
    mFreeWaterColumns = (sead::PtrArrayImpl*)newFreeWaterColumns;
    void* newLiveWaterColumns = operator new(0xC);
    if (newLiveWaterColumns) {
        field<s32>(newLiveWaterColumns, 0x0) = 0;
        field<s32>(newLiveWaterColumns, 0x4) = 0;
        field<s32>(newLiveWaterColumns, 0x8) = 0;
    }
    mLiveWaterColumns = (sead::PtrArrayImpl*)newLiveWaterColumns;
    mProperty = property;
    mIsInWater = false;
    mWaterHeightChecker = waterHeightChecker;
    void* newRipple = operator new(0x90);
    void* rippleMem = newRipple;
    if (rippleMem) {
        new (rippleMem) al::EffectObj("EffectObjRipple");
        newRipple = rippleMem;
    }
    mRipple = (al::EffectObj*)newRipple;
    sead::allocatePtrArrayBuffer(mFreeBubbles, 8, NULL, 4);
    sead::allocatePtrArrayBuffer(mLiveBubbles, 8, NULL, 4);
    for (;;) {
        sead::PtrArrayImpl* freeBubbles = mFreeBubbles;
        if (freeBubbles->mPtrNum >= freeBubbles->mPtrNumMax) break;
        EffectObjBreathBubble* newBubble = new EffectObjBreathBubble("EffectObjBreathBubble");
        void* bubble = newBubble;
        al::initCreateActorNoPlacementInfo((al::LiveActor*)newBubble, info);
        sead::PtrArrayImpl* freeBubbles2 = mFreeBubbles;
        s32 ptrNum = freeBubbles2->mPtrNum;
        if (ptrNum < freeBubbles2->mPtrNumMax) {
            freeBubbles2->mPtrs[ptrNum] = bubble;
            freeBubbles2->mPtrNum++;
        }
    }
    sead::allocatePtrArrayBuffer(mFreeWaterColumns, 4, NULL, 4);
    sead::allocatePtrArrayBuffer(mLiveWaterColumns, 4, NULL, 4);
    for (;;) {
        sead::PtrArrayImpl* freeWaterColumns = mFreeWaterColumns;
        if (freeWaterColumns->mPtrNum >= freeWaterColumns->mPtrNumMax) break;
        EffectObjWaterColumn* newWaterColumn = new EffectObjWaterColumn("EffectObjWaterColumn");
        void* waterColumn = newWaterColumn;
        al::initCreateActorNoPlacementInfo((al::LiveActor*)newWaterColumn, info);
        sead::PtrArrayImpl* freeWaterColumns2 = mFreeWaterColumns;
        s32 ptrNum2 = freeWaterColumns2->mPtrNum;
        if (ptrNum2 < freeWaterColumns2->mPtrNumMax) {
            freeWaterColumns2->mPtrs[ptrNum2] = waterColumn;
            freeWaterColumns2->mPtrNum++;
        }
    }
    initActorEffectObj(mRipple, info, "EffectObjRipple");
    al::EffectObj* ripple = mRipple;
    ripple->makeActorDead();
}

void PlayerActionResetter::reset()
{
    mActionGraph->mNextNode = mNode;
    PlayerLandTrigger* landTrigger = mLandTrigger;
    landTrigger->mIsForceLand = true;
    landTrigger->mIsOnGroundBefore = true;
    landTrigger->mIsLand = false;
}

PlayerActionResetter::PlayerActionResetter()
{
    mActionGraph = NULL;
    mNode = NULL;
    mLandTrigger = NULL;
}

void PlayerMoveEffect::emitEffect()
{
    s32 string3[2];
    s32 string2[2];
    s32 string[2];
    PlayerEffect* effect;
    PlayerEffect* effect2;
    PlayerEffect* effect3;
    PlayerEffect* effect4;
    PlayerEffect* effect5;
    PlayerEffect* effect6;
    PlayerSound* sound3;
    switch (mMoveAnim) {
    case cPlayerMoveAnim_Walk:
        effect = mEffect;
        effect->emit("Walk");
        return;
    case cPlayerMoveAnim_Run:
        effect2 = mEffect;
        effect2->emit("Run");
        return;
    case cPlayerMoveAnim_Dash:
        if (mLandFrame <= 0 && mIsRequestDashSe) {
            PlayerSound* sound = mSound;
            new (((sead::SafeString*)string2)) sead::SafeString("SePmDashLoopStart");
            sound->startSe((*(sead::SafeString*)string2));
            mIsRequestDashSe = false;
        }
        effect3 = mEffect;
        effect3->emit("DashOneTime");
        effect4 = mEffect;
        effect4->emit("DashLoop");
        return;
    case cPlayerMoveAnim_SuperStarDash:
        effect5 = mEffect;
        effect5->emit("SuperStarDash");
        return;
    case cPlayerMoveAnim_DashStart:
        effect6 = mEffect;
        effect6->emit("DashStart");
        if (mDashVoiceInterval <= 0) {
            PlayerSound* sound2 = mSound;
            new (((sead::SafeString*)string)) sead::SafeString("SePvDashLoopStart");
            sound2->startSe((*(sead::SafeString*)string));
            mDashVoiceInterval = 0x14;
        }
        sound3 = mSound;
        new (((sead::SafeString*)string3)) sead::SafeString("SePmLandS");
        al::setSeVolume((al::SoundVolumeControl*)sound3->startSe((*(sead::SafeString*)string3)), 1.4f);
        break;
    default:
        break;
    }
}

void PlayerMoveEffect::setOnGround(bool isOnGround)
{
    bool isOnGround2 = mIsOnGround;
    mIsOnGround = isOnGround;
    mIsOnGroundBefore = isOnGround2;
    if (!isOnGround2 && isOnGround) mLandFrame = 2;
}

void PlayerMoveEffect::update()
{
    s32 string2[2];
    s32 string[2];
    s32 isNotMove;
    if (rp::isPadTriggerXY(0)) mIsRequestDashSe = true;
    PlayerAnimator* animator = mAnimator;
    new (((sead::SafeString*)string2)) sead::SafeString("Move");
    if (!animator->isAnim((*(sead::SafeString*)string2))) {
        isNotMove = 1;
    } else {
        isNotMove = 0;
    }
    if (isNotMove == 0) {
        PlayerModelHolder* modelHolder = mModelHolder;
        s32 moveAnim = 0;
        PlayerModel* model = modelHolder->mModels[modelHolder->mFigure];
        PlayerAnimator* animator2 = mAnimator;
        f32 weightMax = animator2->getBlendWeight(moveAnim);
        for (s32 i = 1; (u32)i < 5; i++) {
            PlayerAnimator* animator3 = mAnimator;
            if (animator3->getBlendWeight(i) > weightMax) {
                PlayerAnimator* animator4 = mAnimator;
                moveAnim = i;
                weightMax = animator4->getBlendWeight(moveAnim);
            }
        }
        if (mMoveAnim == moveAnim) {
            if (mModel != model) {
                emitEffect();
                mModel = model;
            }
        } else {
            deleteEffect();
            mMoveAnim = (PlayerMoveAnim)moveAnim;
            emitEffect();
        }
        s32 landFrame = mLandFrame;
        if (landFrame >= 0) mLandFrame = landFrame - 1;
        s32 dashVoiceInterval = mDashVoiceInterval;
        if (dashVoiceInterval >= 0) mDashVoiceInterval = dashVoiceInterval - 1;
        if (!al::isPadReleaseY(0) && !al::isPadReleaseX(0)) return;
    } else {
        if (mMoveAnim == cPlayerMoveAnim_None) return;
        deleteEffect();
        mMoveAnim = cPlayerMoveAnim_None;
        mIsRequestDashSe = true;
    }
    PlayerSound* sound = mSound;
    new (((sead::SafeString*)string)) sead::SafeString("SePmDashLoopStart");
    sound->stopSe((*(sead::SafeString*)string), 0);
}

PlayerMoveEffect::PlayerMoveEffect()
{
    mAnimator = NULL;
    mEffect = NULL;
    mSound = NULL;
    mModelHolder = NULL;
    mModel = NULL;
    mMoveAnim = cPlayerMoveAnim_None;
    mIsOnGround = false;
    mIsOnGroundBefore = false;
    mDashVoiceInterval = 0;
    mLandFrame = -1;
    mIsRequestDashSe = false;
}

bool al::sendMsg62(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x3E, sender, receiver);
}

bool rp::isMsgBindEnd(u32 msg)
{
    return (s32)msg == 0x39 ? 1 : 0;
}

bool al::isPadReleaseY(s32 port)
{
    return al::isPadRelease(port, 16);
}

al::HitSensor* al::addHitSensorEye(al::LiveActor* actor, const char* name, s32 maxSensorNum, const sead::Vector3f& offset, f32 radius)
{
    al::HitSensorKeeper* hitSensorKeeper = actor->mHitSensorKeeper;
    al::HitSensor* hitSensor = hitSensorKeeper->addSensor(actor, name, cHitSensorType_Eye, radius, maxSensorNum, al::getTransPtr(actor), NULL, offset);
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mHitSensorDirector->setHitGroup(hitSensor);
    return hitSensor;
}

bool al::isMsg42(u32 msg)
{
    return (s32)msg == 0x2A ? 1 : 0;
}

void al::BgmDirector::stopStarBgm(s32 fadeFrames)
{
    mLineDirector->stopStarLine(fadeFrames);
}

void rp::setBgmInWater(bool isInWater)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->mLineDirector->setInWater(isInWater);
}

const char* rp::getFloorMaterialName(const al::Triangle& triangle)
{
    s32 b1020;
    JMapInfoIter jMapInfoIter;
    al::getSoundCode(triangle);
    s32 v4 = al::getSoundCode(triangle);
    al::getTriangleAttributes(&jMapInfoIter, triangle);
    JMapInfo* info = jMapInfoIter.mInfo;
    s32 index = jMapInfoIter.mIndex;
    s32 v6 = 0;
    if (info && index >= 0) {
        JMapData* data = info->mData;
        if (data) data = (JMapData*)data->mEntryNum;
        if ((s32)data > index) {
            s32 v7 = v6;
            b1020 = v6;
            s32 v8 = info->searchItemInfo("Floor_code");
            if (v8 >= 0 && info->getValueFast(index, v8, &b1020)) {
                v6 = b1020;
            } else {
                v6 = v7;
            }
        }
    }
    return al::getMaterialCodeName(v6, v4);
}

bool al::isMsg43(u32 msg)
{
    return (s32)msg == 0x2B ? 1 : 0;
}

bool rp::sendMsgItemGet(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x1A, sender, receiver);
}

void al::sendMsgPlayerTailAttack(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    parentActor->receiveMsg(0x12, sender, receiver);
}

bool al::sendMsg3(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(3, sender, receiver);
}

void al::initExecutorPlayer(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    al::registerExecutorActor(actor, info.mExecuteDirector, "\203\166\203\214\203\103\203\204\201\133[Movement]" /* プレイヤー[Movement] */, "\203\166\203\214\203\103\203\204\201\133[Movement]" /* プレイヤー[Movement] */);
}

bool al::sendMsg15(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0xF, sender, receiver);
}

bool al::sendMsg7(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(7, sender, receiver);
}

bool al::sendMsg10(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0xA, sender, receiver);
}

bool al::sendMsg11(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0xB, sender, receiver);
}

void al::BgmLineDirector::setInWater(bool isInWater)
{
    mStageLine->mPlayer->setInWater(isInWater);
}

void al::validateHitSensor(al::LiveActor* actor, const char* name)
{
    actor->mHitSensorKeeper->getSensor(name)->validate();
}

void PlayerLandListenerHolder::append(void* listener)
{
    PlayerLandListenerList* list = mList;
    void* newNode = operator new(0xC);
    if (newNode) {
        field<s32>(newNode, 0x4) = 0;
        field<s32>(newNode, 0x0) = (s32)listener;
        field<s32>(newNode, 0x8) = 0;
    }
    list->mList.insertFront((sead::ListNode*)((u8*)newNode + list->mNodeOffset));
    list->mNum++;
}

bool al::isPadTriggerR(s32 port)
{
    return al::isPadTrigger(port, 0x4000);
}

bool al::isPadTriggerL(s32 port)
{
    return al::isPadTrigger(port, 0x2000);
}

void sortPtrArray(sead::PtrArrayImpl* array, void* compare)
{
    s32 lastSwap;
    s32 ptrNum = array->mPtrNum;
    void** ptrs = array->mPtrs;
    if (ptrNum > 1) {
        s32 first = 0;
        s32 last = ptrNum - 1;
        do {
            lastSwap = first;
            s32 upIndex = lastSwap;
            if (first < last) {
                do {
                    void** upItem = &ptrs[upIndex];
                    if (((s32 (*)(s32, s32))compare)((s32)ptrs[upIndex], (s32)upItem[1]) > 0) {
                        void* upItemNext = upItem[1];
                        lastSwap = upIndex;
                        upItem[1] = ptrs[upIndex];
                        ptrs[upIndex] = upItemNext;
                    }
                    upIndex++;
                } while (upIndex < last);
            }
            last = lastSwap;
            if (first == last) break;
            s32 downIndex = lastSwap;
            if (lastSwap > first) {
                do {
                    void** downItem = &ptrs[downIndex];
                    if (((s32 (*)(s32, s32))compare)((s32)ptrs[downIndex], (s32)downItem[-1]) < 0) {
                        void* downItemBefore = downItem[-1];
                        lastSwap = downIndex;
                        downItem[-1] = ptrs[downIndex];
                        ptrs[downIndex] = downItemBefore;
                    }
                    downIndex--;
                } while (downIndex > first);
            }
            first = lastSwap;
        } while (lastSwap != last);
    }
}

void PlayerActionNode::appendEdge(PlayerActionCondition* condition, PlayerActionNode* nextNode)
{
    void* newEdge = operator new(0x18);
    if (newEdge) {
        field<s32>(newEdge, 0x0) = 0;
        field<s32>(newEdge, 0x4) = 0;
        field<s32>(newEdge, 0x8) = (s32)newEdge;
        field<s32>(newEdge, 0xC) = 0;
        field<s32>(newEdge, 0x10) = (s32)condition;
        field<s32>(newEdge, 0x14) = (s32)nextNode;
    }
    s32 edgeList = field<s32>(newEdge, 0xC);
    if (edgeList != 0) {
        field<s32>(newEdge, 0xC) = 0;
        ((sead::ListNode*)newEdge)->erase();
        field<s32>(edgeList, 0x8)--;
    }
    field<s32>(newEdge, 0xC) = (s32)&mEdgeList;
    mEdgeList.insertFront((sead::ListNode*)newEdge);
    mEdgeNum++;
}

void PlayerActionMultiConditionOr::append(PlayerActionCondition* condition)
{
    void* newNode = operator new(0xC);
    if (newNode) {
        field<s32>(newNode, 0x4) = 0;
        field<s32>(newNode, 0x0) = (s32)condition;
        field<s32>(newNode, 0x8) = 0;
    }
    mConditionList.insertFront((sead::ListNode*)((u8*)newNode + mNodeOffset));
    mConditionNum++;
}

void PlayerActionMultiCondition::append(PlayerActionCondition* condition)
{
    void* newNode = operator new(0xC);
    if (newNode) {
        field<s32>(newNode, 0x4) = 0;
        field<s32>(newNode, 0x0) = (s32)condition;
        field<s32>(newNode, 0x8) = 0;
    }
    mConditionList.insertFront((sead::ListNode*)((u8*)newNode + mNodeOffset));
    mConditionNum++;
}

void al::stopStarBgm(s32 fadeFrames)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->stopStarBgm(fadeFrames);
}

bool PlayerActionGraph::tryChangeNode()
{
    s32 nextNode = (s32)mNextNode;
    if (nextNode != 0) {
        PlayerAction* action = mCurrentNode->mAction;
        vcall<void>(action, 0x18);
        PlayerActionNode* nextNode2 = mNextNode;
        mCurrentNode = nextNode2;
        mNextNode = NULL;
        PlayerAction* action2 = nextNode2->mAction;
        vcall<void>(action2, 0x14);
        sead::ListNode* next = mCurrentNode->mEdgeList.mNext;
        while (next != &mCurrentNode->mEdgeList) {
            s32 condition = field<s32>(field<s32>(next, 0x8), 0x10);
            vcall<void>(condition, 0xC);
            next = next->mNext;
        }
        nextNode = 1;
    }
    return nextNode;
}

bool rp::isInPlayerControlOffArea(const sead::Vector3f& position)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    s32 isInArea = (s32)liveActorKit->mAreaObjDirector->findAreaObj("PlayerControlOffArea", position);
    if (isInArea != 0) isInArea = 1;
    return isInArea;
}

void PlayerCollisionHitIterator::next()
{
    mIndex++;
}

void PlayerCollisionHitIterator::get(PlayerCollisionHit* hit)
{
    PlayerCollision* collision = mCollision;
    switch (mIndex) {
    case 1:
        collision->getCeilingHit(hit);
        return;
    case 2:
        collision->getFrontWallHit(hit);
        return;
    case 3:
        collision->getBackWallHit(hit);
        return;
    case 4:
        collision->getRightWallHit(hit);
        return;
    case 5:
        collision->getLeftWallHit(hit);
        return;
    case 0: default:
        collision->getGroundHit(hit);
        return;
    }
}

bool PlayerCollisionHitIterator::isCollided()
{
    PlayerCollision* collision = mCollision;
    switch (mIndex) {
    case 1:
        return collision->isTouchCeiling();
    case 2:
        return collision->isTouchFrontWall();
    case 3:
        return collision->isTouchBackWall();
    case 4:
        return collision->isTouchRightWall();
    case 5:
        return collision->isTouchLeftWall();
    case 0: default:
        return collision->isOnGround();
    }
}

bool PlayerCollisionHitIterator::isEnd()
{
    return mIndex == 6 ? 1 : 0;
}

void PlayerCollisionHitIterator::init(PlayerCollision* collision)
{
    mCollision = collision;
    mIndex = 0;
}

al::AreaObj* al::findAreaObj(const char* name, const sead::Vector3f& position)
{
    return al::getLiveActorKit()->mAreaObjDirector->findAreaObj(name, position);
}

bool al::isExistSceneAudio()
{
    return al::isExistSceneObj(cSceneObjId_SceneAudio);
}

bool PlayerSound::isPassFrame(s32 frame)
{
    PlayerModelHolder* modelHolder = mModelHolder;
    f32 currentFrame = al::getSklAnimFrame(modelHolder->mModels[modelHolder->mFigure], 0);
    f32 lastMoveFrame = mLastMoveFrame;
    if ((!(lastMoveFrame < (f32)frame) || !(currentFrame >= (f32)frame)) && (!(lastMoveFrame > currentFrame) || (!(lastMoveFrame < (f32)frame) && !((f32)frame <= currentFrame)))) return false;
    return true;
}

const char* al::getPlayingActionName(al::LiveActor* actor)
{
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) {
        al::ActionAnimCtrl* animCtrl = actorActionKeeper->mAnimCtrl;
        if (animCtrl) {
            const char* actionName = animCtrl->getPlayingActionName();
            if (actionName) return actionName;
        }
    }
    return al::getPlayingAnimName(actor);
}

void PlayerMoveEffect::deleteEffect()
{
    PlayerEffect* effect2;
    PlayerEffect* effect3;
    PlayerEffect* effect4;
    PlayerEffect* effect5;
    PlayerEffect* effect;
    switch (mMoveAnim) {
    case cPlayerMoveAnim_Walk:
        effect = mEffect;
        effect->tryDelete("Walk");
        return;
    case cPlayerMoveAnim_Run:
        effect2 = mEffect;
        effect2->tryDelete("Run");
        return;
    case cPlayerMoveAnim_Dash:
        effect3 = mEffect;
        effect3->tryDelete("DashLoop");
        return;
    case cPlayerMoveAnim_SuperStarDash:
        effect4 = mEffect;
        effect4->tryDelete("SuperStarDash");
        return;
    case cPlayerMoveAnim_DashStart:
        effect5 = mEffect;
        effect5->tryDelete("DashStart");
        return;
    default:
        return;
    }
}

void PlayerFigureStatus::update()
{
    PlayerFigure figure = mFigure;
    PlayerFigure nextFigure = mNextFigure;
    mAppliedChangeState = 0;
    if (figure == nextFigure) {
        mChangeState = 0;
    } else {
        u8 changeState = mChangeState;
        if (changeState != 1) {
            PlayerSound* sound = mSound;
            if (sound) {
                s32 systemSeKind = data_003A8C68[mFigure * 7 + mNextFigure];
                if (systemSeKind < 0) {
                    sound->clearPowerUpInRoom();
                } else {
                    sound->startSystemSe(systemSeKind);
                }
            }
            changeState = mChangeState;
            if (changeState == 0) return;
        }
        mFigure = mNextFigure;
        mChangeState = 0;
        mAppliedChangeState = changeState;
    }
}

PlayerConst* rp::getPlayerConst()
{
    return sPlayerConstHolder->mPlayerConst;
}

void PlayerFigureBlinker::update()
{
    PlayerFigure figure;
    PlayerFigureStatus* figureStatus = mFigureStatus;
    u8 appliedChangeState = figureStatus->mAppliedChangeState;
    if (appliedChangeState != 0) {
        if (appliedChangeState == 2 || appliedChangeState == 3) mBlinkFrame = 0x3F;
        mFigure = figureStatus->mFigure;
    }
    s32 blinkFrame = mBlinkFrame;
    if (blinkFrame != 0) {
        s32 restFrame = blinkFrame - 1;
        s32 lastFrame = restFrame + 1;
        mBlinkFrame = restFrame;
        if (lastFrame != 1) restFrame--;
        s32 patternFrame = restFrame;
        if (lastFrame != 1) mBlinkFrame = restFrame;
        PlayerModelHolder* modelHolder = mModelHolder;
        if ((u32)(patternFrame & 7) >= (u32)restFrame >> 3) {
            figure = mFigure;
            modelHolder->changeFigure(figure);
        } else {
            figure = mShownFigure;
            modelHolder->changeFigure(figure);
        }
        if (mBlinkFrame != 0) return;
    }
    if (mShownFigure != mFigure) {
        PlayerModelHolder* modelHolder2 = mModelHolder;
        figure = mFigure;
        modelHolder2->changeFigure(figure);
        mShownFigure = mFigure;
    }
}

void PlayerActor::updateHitSensors()
{
    sead::Matrix34f poseMtx;
    sead::Vector3f sideVec;
    sead::Vector3f trans;
    s32 animName[4];
    PlayerParts* parts = mParts;
    PlayerFigure figure = parts->mFigureStatus->mFigure;
    PlayerCollisionSizeChanger* collisionSizeChanger = parts->mCollisionSizeChanger;
    PlayerHitSensorParams* params = &sPlayerHitSensorParams[figure];
    if (collisionSizeChanger->isSmall()) params = &sPlayerHitSensorParams[1];
    snprintf((const char*)animName, 0xB, "%.10s", al::getPlayingSklAnimName(this, 0));
    if (al::isEqualString((const char*)animName, "SquarePole")) {
        PlayerFigure figure2 = mParts->mFigureStatus->mFigure;
        params = &sPlayerHitSensorParamsPole[figure2];
    }
    PlayerProperty* property = mParts->mProperty;
    crossProduct(&sideVec, &property->mUpVec, &property->mFrontVec);
    makeIdentity(&poseMtx);
    poseMtx.m[0][0] = sideVec.x;
    poseMtx.m[1][0] = sideVec.y;
    poseMtx.m[2][0] = sideVec.z;
    poseMtx.m[0][1] = property->mUpVec.x;
    poseMtx.m[1][1] = property->mUpVec.y;
    poseMtx.m[2][1] = property->mUpVec.z;
    poseMtx.m[0][2] = property->mFrontVec.x;
    poseMtx.m[1][2] = property->mFrontVec.y;
    poseMtx.m[2][2] = property->mFrontVec.z;
    sead::Vector3f* transPtr = &al::getTrans(this);
    f32 transX = transPtr->x;
    f32 transY = transPtr->y;
    trans.z = transPtr->z;
    trans.x = transX;
    trans.y = transY;
    rotateVector(&mHeadSensorPosition, &poseMtx, &params->mHead.mOffset);
    mHeadSensorPosition.setAdd(mHeadSensorPosition, trans);
    rotateVector(&mBodySensorPosition, &poseMtx, &params->mBody.mOffset);
    mBodySensorPosition.setAdd(mBodySensorPosition, trans);
    rotateVector(&mFootSensorPosition, &poseMtx, &params->mFoot.mOffset);
    mFootSensorPosition.setAdd(mFootSensorPosition, trans);
    al::setSensorRadius(this, "Head", params->mHead.mRadius);
    al::setSensorRadius(this, "Body", params->mBody.mRadius);
    al::setSensorRadius(this, "Foot", params->mFoot.mRadius);
}

PlayerModelHideRequest* PlayerModelHideRequester::createRequest()
{
    void* newRequest = operator new(16);
    if (newRequest) {
        field<s32>(newRequest, 0x0) = (s32)data_003D5908;
        field<u8>(newRequest, 0x4) = 0;
        field<s32>(newRequest, 0x8) = 0;
        field<s32>(newRequest, 0xC) = 0;
    }
    ((sead::ListNode*)this)->insertFront((sead::ListNode*)((u8*)newRequest + mNodeOffset));
    mRequestNum++;
    return (PlayerModelHideRequest*)newRequest;
}

al::HitSensor* al::addHitSensorPlayer(al::LiveActor* actor, const char* name, s32 maxSensorNum, const sead::Vector3f& offset, f32 radius)
{
    al::HitSensorKeeper* hitSensorKeeper = actor->mHitSensorKeeper;
    al::HitSensor* hitSensor = hitSensorKeeper->addSensor(actor, name, cHitSensorType_Player, radius, maxSensorNum, al::getTransPtr(actor), NULL, offset);
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mHitSensorDirector->setHitGroup(hitSensor);
    return hitSensor;
}

void makeQuat(sead::Quatf* out, f32 angleX, f32 angleY, f32 angleZ)
{
    f32 halfZ = angleZ * 0.5f;
    f32 halfY = angleY * 0.5f;
    f32 cosZ = cosF(halfZ);
    f32 halfX = angleX * 0.5f;
    f32 cosY = cosF(halfY);
    f32 cosX = cosF(halfX);
    f32 sinZ = sinF(halfZ);
    f32 sinY = sinF(halfY);
    f32 sinX = sinF(halfX);
    out->z = sinZ * cosY * cosX - cosZ * sinY * sinX;
    out->w = cosZ * cosY * cosX + sinZ * sinY * sinX;
    out->x = cosZ * cosY * sinX - sinZ * sinY * cosX;
    out->y = cosZ * sinY * cosX + sinZ * cosY * sinX;
}

sead::Vector3f& al::getRotate(al::LiveActor* actor)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    return *(sead::Vector3f*)vcall<s32>(poseKeeper, 0x0);
}

f32 asinF(f32 x)
{
    f32 x4;
    f32 x5;
    f32 x2 = x;
    f32 x3 = 0.0f;
    s32 v = bits(x2);
    if ((u32)((v << 1) + (s32)(s32)0x8E000000) > 0xD000000) {
        if (0x72000000 > (u32)(v << 1)) {
            if (classifyFloat(bits(x2)) == 4) underflowF();
            return x2;
        }
        if ((u32)(s32)(s32)0xFF000000 < (u32)(v << 1)) return x2 + x2;
        setErrno(1);
        return x3 / x3;
    }
    if (0x7E000000 >= (u32)(v << 1)) {
        x4 = x3;
        x5 = x2 * x2;
    } else {
        x5 = (1.0f - __builtin_fabsf(x2)) * 0.5f;
        f32 x7 = flt(sqrtBits(bits(x5)));
        if ((v & (s32)0x80000000) != 0) {
            x3 = -1.5703125f;
            x4 = -0.0004838268f;
            x7 = -x7;
        } else {
            x3 = 1.5703125f;
            x4 = 0.0004838268f;
        }
        x2 = x7 * -2.0f;
    }
    return x4 + x2 + x2 * x5 * (0.16666673f + x5 * (0.07498761f + x5 * (0.045020215f + x5 * (0.026433362f + x5 * 0.038328305f)))) + x3;
}

bool al::sendMsgPlayerKick(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x13, sender, receiver);
}

bool al::sendMsgPlayerStatueTouch(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0xC, sender, receiver);
}

bool al::sendMsgPlayerTrample(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(1, sender, receiver);
}

bool al::sendMsg9(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(9, sender, receiver);
}

bool al::sendMsgPlayerHipDrop(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(6, sender, receiver);
}

bool al::isSensorKickKoura(al::HitSensor* sensor)
{
    return sensor->mType == cHitSensorType_KickKoura ? 1 : 0;
}

bool al::isSensorBindable(al::HitSensor* sensor)
{
    return sensor->mType == cHitSensorType_Bindable ? 1 : 0;
}

bool PlayerTrigger::isOn(PlayerSensorTrigger trigger)
{
    s32 v = unk0 & lsl(1, trigger);
    if (v != 0) v = 1;
    return v;
}

bool al::isSensorValid(al::HitSensor* sensor)
{
    return !sensor->mIsValid || !sensor->mIsValidBySystem ? 0 : 1;
}

bool al::sendMsgPlayerInvincibleAttack(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(16, sender, receiver);
}

bool PlayerFigureStatus::isRaccoonDog()
{
    return mFigure != cPlayerFigure_RaccoonDog && mFigure != cPlayerFigure_RaccoonDogSpecial && mFigure != cPlayerFigure_RaccoonDogWhite ? 0 : 1;
}

bool rp::isActionBind(PlayerAction* action)
{
    if (!sead::IsDerivedFrom<PlayerActionDead>(action)) {
        if (!sead::IsDerivedFrom<PlayerActionFallDown>(action)) return false;
    }
    return true;
}

void PlayerTrigger::set(PlayerSensorTrigger trigger)
{
    unk0 |= lsl(1, trigger);
}

bool rp::isMsgEnemyAttack(u32 msg)
{
    return (s32)msg == 0x2D || (s32)msg == 0x32 ? 1 : 0;
}

bool al::isSensorEye(al::HitSensor* sensor)
{
    return sensor->mType == cHitSensorType_Eye ? 1 : 0;
}

void al::sendMsg58(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    parentActor->receiveMsg(0x3A, sender, receiver);
}

PlayerActor::PlayerActor(sead::LookAtCamera* camera)
    : al::MapObjActor("\203\166\203\214\203\103\203\204\201\133" /* プレイヤー */)
{
    mCamera = camera;
    mParts = NULL;
    mInput = NULL;
    mSound = NULL;
    mBindableSensorList = new PlayerBindableSensorList();
    mBindSensor = NULL;
    mBodySensor = NULL;
    mBindPuppet = NULL;
    mStateInfo = NULL;
    mAreaChecker = NULL;
    mWaterHeightChecker = new PlayerWaterHeightChecker();
    mModelHolder = NULL;
    mModelHideRequester = NULL;
    mFigureBlinker = NULL;
    mInvincibleBlinker = NULL;
    mHeadSensorPosition.x = 0.0f;
    mHeadSensorPosition.y = 0.0f;
    mHeadSensorPosition.z = 0.0f;
    mBodySensorPosition.x = 0.0f;
    mBodySensorPosition.y = 0.0f;
    mBodySensorPosition.z = 0.0f;
    mFootSensorPosition.x = 0.0f;
    mFootSensorPosition.y = 0.0f;
    mFootSensorPosition.z = 0.0f;
    mSoundNameWithMaterial = NULL;
    mFireBallHolder = NULL;
    mBoomerang = NULL;
    mTailAttackFlags = 0;
    mIsTailAttack = 0;
    mTailAttackFrame = 0;
    mCameraPosition = NULL;
    mBindJudge = (PlayerBindJudge*)operator new(1);
    mTrampleCombo = NULL;
    mInvincibleCombo = NULL;
    mWaterEffect = NULL;
    mStatue = NULL;
    mCollisionMsgSender = NULL;
    mMoveEffect = new PlayerMoveEffect();
    mFootPrint = NULL;
    mFootPrintRaccoonDog = NULL;
    mLookAtController = new PlayerLookAtController();
    mLookAtFrame = -1;
    mLookAtSensor = NULL;
    mTailOffset = *&sead::Vector3f::zero;
    mIsPuppet = false;
    mIsDamaged = false;
    mIsValidItemGet = true;
    mUpperPunchChecker = NULL;
    mRollingChecker = NULL;
    unk144 = NULL;
    mFloorTouchMsgSender = NULL;
    mHipDropMsgSender = NULL;
    mTouchMsgSender = NULL;
    mUpperPunchMsgSender = NULL;
    mRollingMsgSender = NULL;
    mTailAttackFlags = 0;
}

void rp::createPlayerConst()
{
    s32* p4;
    if (!sPlayerConstHolder) {
        void* p = allocFromHeap(0x14, NULL, 4);
        void* p2 = p;
        if (!p2) {
            sPlayerConstHolderDisposer = (PlayerConstHolderDisposer*)p2;
            p2 = NULL;
        } else {
            new (p) sead::IDisposer();
            field<s32>(p, 0x0) = (s32)data_003D582C;
            sPlayerConstHolderDisposer = (PlayerConstHolderDisposer*)p;
            if (rp::isPlayerLuigi()) {
                p4 = &data_003EFF54;
            } else {
                p4 = &data_003EFF50;
            }
            field<s32>(p2, 0x10) = (s32)p4;
        }
        sPlayerConstHolder = (PlayerConstHolder*)p2;
    }
}

PlayerConstHolder* rp::getPlayerConstHolder()
{
    return sPlayerConstHolder;
}

bool rp::isPadHoldLR(s32 port)
{
    bool v2;
    if (!al::isPadHoldL(port)) {
        v2 = al::isPadHoldR(port);
        if (!v2) return v2;
    }
    v2 = true;
    return v2;
}

bool rp::isPadHoldStatue(s32 port)
{
    bool v2;
    if (!al::isPadHoldL(port)) {
        v2 = al::isPadHoldR(port);
        if (!v2) return v2;
    }
    v2 = true;
    return v2;
}

bool rp::isPadHoldAction(s32 port)
{
    bool v2;
    if (!al::isPadHoldY(port)) {
        v2 = al::isPadHoldX(port);
        if (!v2) return v2;
    }
    v2 = true;
    return v2;
}

bool rp::isPadTriggerSquat(s32 port)
{
    bool v2;
    if (!al::isPadTriggerL(port)) {
        v2 = al::isPadTriggerR(port);
        if (!v2) return v2;
    }
    v2 = true;
    return v2;
}

bool rp::isPadTriggerLR(s32 port)
{
    bool v2;
    if (!al::isPadTriggerL(port)) {
        v2 = al::isPadTriggerR(port);
        if (!v2) return v2;
    }
    v2 = true;
    return v2;
}

bool rp::isPadTriggerStatue(s32 port)
{
    bool v2;
    if (!al::isPadTriggerL(port)) {
        v2 = al::isPadTriggerR(port);
        if (!v2) return v2;
    }
    v2 = true;
    return v2;
}

bool rp::isPadTriggerAction(s32 port)
{
    s32 v2;
    if (!al::isPadTriggerY(port)) {
        v2 = (s32)al::isPadTriggerX(port);
        if (v2 == 0) return v2;
    }
    v2 = 1;
    return v2;
}

void rp::setShadowSizeRateInAir(al::LiveActor* actor)
{
    al::setShadowSizeRateAll(actor, sShadowSizeRateInAir);
}

void rp::setShadowSizeRateOnGround(al::LiveActor* actor)
{
    al::setShadowSizeRateAll(actor, sShadowSizeRateOnGround);
}

// Sets variable 1 of the sound sequences to -1; called while the player stands still.
void rp::resetPlayerSeqVariable()
{
    nw::snd::writeSequenceGlobalVariable(1, -1);
}

bool al::isPadReleaseX(s32 port)
{
    return al::isPadRelease(port, 8);
}

bool al::isPadRelease(s32 port, u32 mask)
{
    sead::ControllerBase* controllerBase = al::getPadReplayInput(port);
    sead::ControllerBase* controllerBase2 = controllerBase;
    s32 v2 = 0;
    if ((u32)(s32)controllerBase2 == (u32)v2) {
        sead::ControllerMgr* sControllerMgr2 = sControllerMgr;
        controllerBase2 = (sead::ControllerBase*)sControllerMgr2->mControllers.mPtrNum;
        v2 = port;
        if ((u32)(s32)controllerBase2 > (u32)v2) {
            sead::Controller* p = sControllerMgr2->mControllers.unsafeAt(port);
            controllerBase2 = (sead::ControllerBase*)p;
            v2 = 0;
            if ((u32)(s32)controllerBase2 != (u32)v2) {
                controllerBase = &p->mBase;
                goto L11;
            }
        }
        controllerBase = NULL;
    }
L11:;
    s32 v3 = controllerBase->mPadRelease & mask;
    if (v3 != 0) v3 = 1;
    return v3;
}

void PlayerParts::updateSound()
{
    s32 b5c[18];
    if (mLandTrigger->mIsLand) {
        PlayerSound* sound = mSound;
        new ((void*)((s32)b5c + 4)) sead::SafeString("SePmLandS");
        sound->startSe(*(sead::SafeString*)((s32)b5c + 4));
    }
    if (mFigureStatus->mFigure == cPlayerFigure_RaccoonDogWhite) {
        PlayerSound* sound2 = mSound;
        new ((void*)((s32)b5c + 4)) sead::SafeString("SePmLvSuperTanookiBlink");
        sound2->holdSe(*(sead::SafeString*)((s32)b5c + 4), 2);
    }
    PlayerAnimator* animator = mAnimator;
    new ((void*)((s32)b5c + 0x24)) sead::SafeString("Wait");
    if (animator->isAnim(*(sead::SafeString*)((s32)b5c + 0x24))) rp::resetPlayerSeqVariable();
    PlayerProperty* property = mProperty;
    s32 positionX = bits(property->mPosition.x);
    s32 positionY = bits(property->mPosition.y);
    field<s32>(b5c, 0x34) = bits(property->mPosition.z);
    field<s32>(b5c, 0x2C) = positionX;
    field<s32>(b5c, 0x30) = positionY;
    sead::Vector3f* upVec = &mProperty->mUpVec;
    if (mFigureStatus->mFigure == cPlayerFigure_Mini) {
        PlayerConst* playerConst = rp::getPlayerConst();
        ((sead::Vector3f*)((s32)b5c + 0x38))->setMul(*upVec, playerConst->getBodyHeight());
        copy<3>((void*)((s32)b5c + 0xC), (void*)((s32)b5c + 0x38));
        ((sead::Vector3f*)((s32)b5c + 0x38))->setMul(*(sead::Vector3f*)((s32)b5c + 0xC), 0.5f);
        copy<3>(b5c, (void*)((s32)b5c + 0x38));
        ((sead::Vector3f*)((s32)b5c + 0x2C))->setAdd(*(sead::Vector3f*)((s32)b5c + 0x2C), *(sead::Vector3f*)b5c);
    } else {
        PlayerConst* playerConst2 = rp::getPlayerConst();
        ((sead::Vector3f*)((s32)b5c + 16))->setMul(*upVec, playerConst2->getBodyHeight());
        copy<3>(b5c, (void*)((s32)b5c + 16));
        ((sead::Vector3f*)((s32)b5c + 0x2C))->setAdd(*(sead::Vector3f*)((s32)b5c + 0x2C), *(sead::Vector3f*)b5c);
    }
    PlayerAreaChecker* areaChecker = mAreaChecker;
    if (areaChecker->isInWaterFall(*(sead::Vector3f*)((s32)b5c + 0x2C))) {
        PlayerSound* sound3 = mSound;
        new ((void*)((s32)b5c + 4)) sead::SafeString("SeAtLvWaterFallIn");
        sound3->holdSe(*(sead::SafeString*)((s32)b5c + 4), 2);
    }
}

void PlayerParts::updateEffect()
{
    s32 b48[14];
    if (mLandTrigger->mIsLand) {
        PlayerAreaChecker* areaChecker = mAreaChecker;
        if (!areaChecker->isInWater(mProperty->mPosition)) {
            PlayerEffect* effect = mEffect;
            effect->emit("Land");
        }
    }
    copy<3>((void*)((s32)b48 + 0x14), mProperty);
    sead::Vector3f* upVec = &mProperty->mUpVec;
    if (mFigureStatus->mFigure == cPlayerFigure_Mini) {
        PlayerConst* playerConst = rp::getPlayerConst();
        ((sead::Vector3f*)b48)->setMul(*upVec, playerConst->getBodyHeight());
        copy<3>((void*)((s32)b48 + 0x2C), b48);
        ((sead::Vector3f*)b48)->setMul(*(sead::Vector3f*)((s32)b48 + 0x2C), 0.5f);
        copy<3>((void*)((s32)b48 + 32), b48);
        ((sead::Vector3f*)((s32)b48 + 0x14))->setAdd(*(sead::Vector3f*)((s32)b48 + 0x14), *(sead::Vector3f*)((s32)b48 + 32));
    } else {
        PlayerConst* playerConst2 = rp::getPlayerConst();
        ((sead::Vector3f*)((s32)b48 + 4))->setMul(*upVec, playerConst2->getBodyHeight());
        copy<3>((void*)((s32)b48 + 32), (void*)((s32)b48 + 4));
        ((sead::Vector3f*)((s32)b48 + 0x14))->setAdd(*(sead::Vector3f*)((s32)b48 + 0x14), *(sead::Vector3f*)((s32)b48 + 32));
    }
    PlayerAreaChecker* areaChecker2 = mAreaChecker;
    bool isInWaterFall = areaChecker2->isInWaterFall(*(sead::Vector3f*)((s32)b48 + 0x14));
    PlayerEffect* effect2 = mEffect;
    if (!isInWaterFall) {
        if (effect2->isAlive("FallSplash")) {
            PlayerEffect* effect3 = mEffect;
            effect3->tryDelete("FallSplash");
        }
    } else if (!effect2->isAlive("FallSplash")) {
        PlayerEffect* effect4 = mEffect;
        effect4->emit("FallSplash");
    }
    PlayerEffect* effect5 = mEffect;
    if (mFigureStatus->mFigure == cPlayerFigure_RaccoonDogWhite) {
        if (!effect5->isAlive("RaccoonDogWhite")) {
            PlayerEffect* effect6 = mEffect;
            effect6->emit("RaccoonDogWhite");
        }
    } else if (effect5->isAlive("RaccoonDogWhite")) {
        PlayerEffect* effect7 = mEffect;
        effect7->tryDelete("RaccoonDogWhite");
    }
}

void PlayerParts::hitCeiling(f32 fallSpeed)
{
    s32 b40[11];
    PlayerAnimator* animator4;
    PlayerProperty* property = mProperty;
    al::verticalizeVec(&property->mVelocity, property->mGravity, property->mVelocity);
    PlayerProperty* property2 = mProperty;
    ((sead::Vector3f*)((s32)b40 + 0x18))->setMul(property2->mGravity, fallSpeed);
    copy<3>(b40, (void*)((s32)b40 + 0x18));
    property2->mVelocity.setAdd(property2->mVelocity, *(sead::Vector3f*)b40);
    PlayerAnimator* animator = mAnimator;
    new ((void*)((s32)b40 + 16)) sead::SafeString("Jump");
    if (!animator->isAnim(*(sead::SafeString*)((s32)b40 + 16))) {
        PlayerAnimator* animator2 = mAnimator;
        new ((void*)((s32)b40 + 0x18)) sead::SafeString("Jump2");
        if (!animator2->isAnim(*(sead::SafeString*)((s32)b40 + 0x18))) {
            PlayerAnimator* animator3 = mAnimator;
            new ((void*)((s32)b40 + 32)) sead::SafeString("Jump3");
            if (!animator3->isAnim(*(sead::SafeString*)((s32)b40 + 32))) goto L3D;
        }
    }
    animator4 = mAnimator;
    animator4->setAnimFrame(8.0f);
L3D:;
    PlayerAnimator* animator5 = mAnimator;
    animator5->cancelInterp();
}

void PlayerParts::setDamageListener(IUsePlayerDamage* listener)
{
    mDamageJudge->mListener = listener;
}

PlayerActionFlag_4* PlayerParts::getActionFlag()
{
    s32 v = (s32)unk7C;
    if (v != 0) v += 4;
    return (PlayerActionFlag_4*)v;
}

void PlayerParts::updateCollisionSize()
{
    PlayerFigureStatus* figureStatus = mFigureStatus;
    if (figureStatus->mAppliedChangeState == 0) return;
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    if (figureStatus->mFigure == cPlayerFigure_Mini) {
        collisionSizeChanger->changeSmall();
        return;
    }
    collisionSizeChanger->changeNormal();
}

void PlayerParts::update()
{
    mIsActionChanged = false;
    unkE0->update();
    PlayerProperty* property = mProperty;
    mGroundHeightChecker->update(property->mPosition, property->mUpVec);
    mJumpCounter->update();
    mDamageInvalidTimer->update();
    mFigureStatus->update();
    PlayerFigureStatus* figureStatus = mFigureStatus;
    if (figureStatus->mAppliedChangeState != 0) {
        PlayerDamageInvalidTimer* damageInvalidTimer = mDamageInvalidTimer;
        s32 v9 = field<s32>(damageInvalidTimer, 0x0);
        ((void (*)(s32))(figureStatus->mFigure == cPlayerFigure_RaccoonDogWhite ? field<s32>(v9, 0x10) : field<s32>(v9, 0x14)))((s32)damageInvalidTimer);
    }
    PlayerFigureStatus* figureStatus2 = mFigureStatus;
    if (figureStatus2->mAppliedChangeState != 0) {
        PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
        s32 v12 = field<s32>(collisionSizeChanger, 0x0);
        ((void (*)(s32))(figureStatus2->mFigure == cPlayerFigure_Mini ? field<s32>(v12, 0x0) : field<s32>(v12, 0x4)))((s32)collisionSizeChanger);
    }
    mBinder->update();
    mMiniEndTrigger->update();
    bool isChanged = mActionGraph->tryChangeNode();
    s32 v20 = mIsActionChanged | isChanged;
    if (v20 != 0) v20 = 1;
    mIsActionChanged = v20;
    if (!mIsFirstUpdate && v20 == 0) {
        mActionGraph->findNextNode();
        bool isChangedAgain = mActionGraph->tryChangeNode();
        s32 v25 = isChangedAgain | mIsActionChanged;
        if (v25 != 0) v25 = 1;
        mIsActionChanged = v25;
    }
    mIsFirstUpdate = false;
    mFallDistance->update();
    mActionGraph->moveCollision();
    mTrigger->clearCollisionTrigger();
    PlayerAfterMoveUpdater* afterMoveUpdater = mAfterMoveUpdater;
    if (afterMoveUpdater) vcall<void>(afterMoveUpdater, 0x0);
    mUpperPunchTimer->update(mTrigger);
    mCeilingHitCounter->update(mTrigger);
    mMoveDistance->update();
    mDamageJudge->update();
    mAttack->update();
    mStandUpChecker->update();
    PlayerProperty* property2 = mProperty;
    s32 limitFlags = 0;
    bool isRollingAttackAccepted = mIsRollingAttackAccepted;
    s32 isRising = property2->mVelocity.x * property2->mOppositeGravity.x + property2->mVelocity.y * property2->mOppositeGravity.y + property2->mVelocity.z * property2->mOppositeGravity.z > 0.0f ? 1 : 0;
    PlayerVerticalLimitSkipFlag* playerVerticalLimitSkipFlag = unkBC;
    if (isRollingAttackAccepted) limitFlags = 4;
    bool v47 = playerVerticalLimitSkipFlag->isOn();
    PlayerCollision* collision = mCollision;
    if (v47) limitFlags |= 1;
    collision->limitVelocity(limitFlags);
    bool isUpperPunch = mTrigger->isOn(cPlayerSensorTrigger_UpperPunch);
    if (!isUpperPunch && !mTrigger->isOn(cPlayerCollisionTrigger_UpperPunch)) {
        PlayerCollision* collision2 = mCollision;
        bool isTouchCeiling = collision2->isTouchCeiling();
        if ((isTouchCeiling & isRising) != 0) hitCeiling(0.0f);
    } else {
        PlayerConst* playerConst = rp::getPlayerConst();
        hitCeiling(playerConst->getCeilingHitFallSpeed());
    }
    mSuperStarDashCounter->update();
    mBodyTilt->update();
    mGroundSpeedAverage->update();
    mJumpHeight->update();
    mLandListenerHolder->update();
    mActionGraph->move();
    mBindFrameCounter->update();
    mSuperStar->update();
    mLandTrigger->update();
    updateEffect();
    updateSound();
    mTrigger->clearSensorTrigger();
    mFrame++;
}

PlayerParts::PlayerParts(PlayerInput* input, IUsePlayerInputFrame* inputTriggerResetter, PlayerAnimator* animator, PlayerEffect* effect, PlayerSound* sound, IUsePlayerBind* bindable, PlayerAreaChecker* areaChecker, PlayerSphereChecker* a8, PlayerSphereMoveChecker* spaceChecker, PlayerArrowChecker* a10, void* fireBallShooter, void* boomerangShooter, IUsePlayerTailAttack* tailAttack, PlayerCameraPosition* cameraPosition, PlayerBindPuppetInfo* bindPuppetInfo, PlayerCollisionPartsMtxGetter* a16, PlayerWaterFlow* waterFlow, void* a18, PlayerWaterHeightChecker* waterHeightChecker, PlayerStatue* statue, IUsePlayerHipDropLand* a21)
{
    PlayerWallTouchInfo_4* playerWallTouchInfo_4;
    mProperty = new PlayerProperty();
    unk4 = a8;
    mCollision = NULL;
    unk8 = a10;
    mInput = input;
    mCollisionSizeChanger = NULL;
    mInputTriggerResetter = inputTriggerResetter;
    mAnimator = animator;
    mTrigger = new PlayerTrigger();
    mSound = sound;
    mBinder = NULL;
    mAreaChecker = areaChecker;
    mBindFrameCounter = NULL;
    mGroundHeightChecker = new PlayerGroundHeightChecker();
    mDamageInvalidTimer = new PlayerDamageInvalidTimer();
    mIsRollingAttackAccepted = false;
    PlayerFigureStatus* p5 = new PlayerFigureStatus(sound);
    mBindable = bindable;
    mFigureStatus = p5;
    mDeadStarter = NULL;
    mActionGraph = NULL;
    mDamageKeeper = new PlayerDamageKeeper(mFigureStatus, mDamageInvalidTimer, sound);
    mSuperStar = new PlayerSuperStar(animator, effect, sound, mDamageInvalidTimer, mFigureStatus);
    mCameraPosition = cameraPosition;
    mEffect = effect;
    mAttack = NULL;
    mIsActionChanged = false;
    mStandUpChecker = new PlayerStandUpChecker(spaceChecker, mProperty, mFigureStatus);
    mBindPuppetInfo = bindPuppetInfo;
    mLandTrigger = NULL;
    mJumpCounter = new PlayerJumpCounter();
    unk78 = flt((s32)a18);
    unk7C = new PlayerActionFlag();
    mDamageJudge = NULL;
    mSuperStarDashCounter = new PlayerSuperStarDashCounter();
    mActionResetter = new PlayerActionResetter();
    mWaterFlow = waterFlow;
    mAfterMoveUpdater = NULL;
    mWaterHeightChecker = waterHeightChecker;
    mBodyTilt = NULL;
    mWallTouchInfo = new PlayerWallTouchInfo();
    mGroundSpeedAverage = new PlayerGroundSpeedAverage();
    mJumpHeight = new PlayerJumpHeight(mProperty);
    mMiniEndTrigger = new PlayerMiniEndTrigger(mFigureStatus);
    mWearBox = new PlayerWearBox();
    mStatue = statue;
    mHipDropListener = a21;
    unkB8 = new PlayerFallSlowlyState();
    void* p19 = operator new(8);
    if (p19) {
        field<u8>(p19, 0x4) = 0;
        field<s32>(p19, 0x0) = (s32)data_003D1254;
    }
    unkBC = (PlayerVerticalLimitSkipFlag*)p19;
    mFallDistance = new PlayerFallDistance();
    unkC4 = new PlayerPropellerFlownFlag();
    mMoveDistance = new PlayerMoveDistance(mProperty);
    mLandListenerHolder = new PlayerLandListenerHolder();
    mUpperPunchTimer = new PlayerUpperPunchTimer();
    mCeilingHitCounter = new PlayerCeilingHitCounter();
    mTailAttack = tailAttack;
    mPropeller = NULL;
    unkE0 = new PlayerCountdown();
    mIsFirstUpdate = true;
    unkE8 = 0.0f;
    mFrame = 0;
    mGroundHeightChecker->mArrowChecker = a10;
    PlayerCollision* p27 = new PlayerCollision(a16);
    mCollision = p27;
    field<s32>(p27, 0xC) = (s32)mProperty;
    mCollision->mSphereChecker = a8;
    mCollision->unk14 = (s32)spaceChecker;
    mCollision->mArrowChecker = a10;
    mCollisionSizeChanger = new PlayerCollisionSizeChanger(mCollision);
    mLandTrigger = new PlayerLandTrigger(mCollision);
    mAttack = new PlayerAttack(input, animator, effect, mFigureStatus, (IPlayerThrower*)fireBallShooter, (IPlayerThrower*)boomerangShooter, tailAttack, mStandUpChecker, mWearBox, mCollision);
    mBodyTilt = new PlayerBodyTilt(mProperty, mWaterFlow, mFigureStatus);
    PlayerActionGraphBuilder playerActionGraphBuilder;
    mActionGraph = playerActionGraphBuilder.build(this);
    mBinder = new PlayerBinder(bindable, playerActionGraphBuilder.mBindEndListener, mActionGraph, playerActionGraphBuilder.mBindNode);
    mBindFrameCounter = new PlayerBindFrameCounter(mActionGraph);
    void* p34 = operator new(8);
    if (p34) {
        PlayerActionNode* deadNode = playerActionGraphBuilder.mDeadNode;
        field<s32>(p34, 0x0) = (s32)mActionGraph;
        field<s32>(p34, 0x4) = (s32)deadNode;
    }
    mDeadStarter = (PlayerDeadStarter*)p34;
    mSwimStandNode = playerActionGraphBuilder.mSwimStandNode;
    mSwimNode = playerActionGraphBuilder.mSwimNode;
    mJumpCounter->mActionGraph = mActionGraph;
    mDamageJudge = new PlayerDamageJudge(mActionGraph, mTrigger, mWearBox, mDamageInvalidTimer, mEffect, mDamageKeeper);
    mSuperStarDashCounter->init(mActionGraph, mSuperStar, mInput, mProperty);
    mActionResetter->mActionGraph = mActionGraph;
    mActionResetter->mNode = playerActionGraphBuilder.mResetNode;
    mActionResetter->mLandTrigger = mLandTrigger;
    PlayerProperty* property = mProperty;
    mFallDistance->init(property, mActionGraph, mCollision);
    PlayerFallSlowlyState* playerFallSlowlyState2 = unkB8;
    if (playerFallSlowlyState2) property = (PlayerProperty*)&((PlayerFallSlowlyState_4&)*playerFallSlowlyState2);
    PlayerLandListenerHolder* landListenerHolder = mLandListenerHolder;
    if (!playerFallSlowlyState2) property = NULL;
    landListenerHolder->append(property);
    PlayerActionGraph* actionGraph = mActionGraph;
    unkC4->mActionGraph = actionGraph;
    PlayerPropellerFlownFlag* playerPropellerFlownFlag2 = unkC4;
    if (playerPropellerFlownFlag2) actionGraph = (PlayerActionGraph*)&((PlayerPropellerFlownFlag_4&)*playerPropellerFlownFlag2);
    PlayerLandListenerHolder* landListenerHolder2 = mLandListenerHolder;
    if (!playerPropellerFlownFlag2) actionGraph = NULL;
    landListenerHolder2->append(actionGraph);
    PlayerWallTouchInfo* wallTouchInfo = mWallTouchInfo;
    if (wallTouchInfo) playerWallTouchInfo_4 = &((PlayerWallTouchInfo_4&)*wallTouchInfo);
    PlayerLandListenerHolder* landListenerHolder3 = mLandListenerHolder;
    if (!wallTouchInfo) playerWallTouchInfo_4 = NULL;
    landListenerHolder3->append(playerWallTouchInfo_4);
    mLandListenerHolder->mLandTrigger = mLandTrigger;
    mLandListenerHolder->mTrigger = mTrigger;
    mLandListenerHolder->mActionGraph = mActionGraph;
    mPropeller = playerActionGraphBuilder.mPropeller;
    mGroundSpeedAverage->mProperty = mProperty;
    mGroundSpeedAverage->mCollision = mCollision;
    if (0 == 0) {
        rp::getPlayerConstHolder();
        operator new(1);
    }
}

bool PlayerActor::isLostLookAtTarget()
{
    sead::Vector3f diff;
    s32 isLost;
    if ((mLookAtFrame < 0x14 || (!mLookAtSensor->mParentActor->mFlags.mIsDead && al::isSensorValid(mLookAtSensor))) && !mIsPuppet) {
        PlayerStateInfo* stateInfo = mStateInfo;
        if (!stateInfo->isBindAction()) {
            PlayerStateInfo* stateInfo2 = mStateInfo;
            if (!stateInfo2->isBind()) {
                PlayerStateInfo* stateInfo3 = mStateInfo;
                if (!stateInfo3->isBlinkFigure()) {
                    sead::Vector3f* targetPosition = &mLookAtSensor->mPosition;
                    diff.setSub(*targetPosition, al::getHitSensor(this, "Eye")->mPosition);
                    f32 diffX = diff.x;
                    f32 diffY = diff.y;
                    f32 diffZ = diff.z;
                    if (diffX * diffX + diffY * diffY + diffZ * diffZ <= 160000.0f) {
                        PlayerStateInfo* stateInfo4 = mStateInfo;
                        if (stateInfo4->isWaitOrMove()) {
                            isLost = 0;
                            return isLost;
                        }
                    }
                }
            }
        }
    }
    isLost = 1;
    return isLost;
}

bool PlayerActor::isHipDrop()
{
    s32 hipDropName[2];
    s32 swimHipDropName[2];
    s32 swimDiveName[2];
    bool isPlaying;
    PlayerAnimator* animator = mAnimator;
    new (((sead::SafeString*)hipDropName)) sead::SafeString("HipDrop");
    if (!animator->isAnim((*(sead::SafeString*)hipDropName))) {
        PlayerAnimator* animator2 = mAnimator;
        new (((sead::SafeString*)swimHipDropName)) sead::SafeString("SwimHipDrop");
        if (!animator2->isAnim((*(sead::SafeString*)swimHipDropName))) {
            PlayerAnimator* animator3 = mAnimator;
            new (((sead::SafeString*)swimDiveName)) sead::SafeString("SwimDive");
            isPlaying = animator3->isAnim((*(sead::SafeString*)swimDiveName));
            if (!isPlaying) return isPlaying;
        }
    }
    isPlaying = true;
    return isPlaying;
}

const char* FootPrintInfo::getAnimName(s32 index)
{
    const char* b10;
    al::ByamlIter byamlIter2;
    mIter->tryGetIterByKey(&byamlIter2, "FootPrint");
    al::ByamlIter byamlIter;
    s32 v5 = byamlIter2.tryGetIterByIndex(&byamlIter, index);
    if (v5 != 0) {
        v5 = byamlIter.tryGetStringByKey(&b10, "AnimName");
        if (v5 != 0) v5 = (s32)b10;
    }
    return (const char*)v5;
}

const char* FootPrintInfo::getAnimType(s32 index)
{
    const char* b10;
    al::ByamlIter byamlIter2;
    mIter->tryGetIterByKey(&byamlIter2, "FootPrint");
    al::ByamlIter byamlIter;
    s32 v5 = byamlIter2.tryGetIterByIndex(&byamlIter, index);
    if (v5 != 0) {
        v5 = byamlIter.tryGetStringByKey(&b10, "AnimType");
        if (v5 != 0) v5 = (s32)b10;
    }
    return (const char*)v5;
}

const char* FootPrintInfo::getMaterialName(s32 index)
{
    s32 b10;
    s32 v7;
    al::ByamlIter byamlIter2;
    mIter->tryGetIterByKey(&byamlIter2, "FootPrint");
    al::ByamlIter byamlIter;
    if (byamlIter2.tryGetIterByIndex(&byamlIter, index) && byamlIter.tryGetStringByKey((const char**)&b10, "Material")) {
        v7 = b10;
    } else {
        v7 = 0;
    }
    return (const char*)v7;
}

s32 FootPrintInfo::getNum()
{
    al::ByamlIter* iter = mIter;
    if (iter) {
        al::ByamlIter byamlIter;
        iter = (al::ByamlIter*)mIter->tryGetIterByKey(&byamlIter, "FootPrint");
        if (iter) iter = (al::ByamlIter*)byamlIter.getSize();
    }
    return (s32)iter;
}

bool FootPrintInfo::isExist()
{
    s32 iter = (s32)mIter;
    if (iter != 0) {
        al::ByamlIter byamlIter;
        iter = mIter->tryGetIterByKey(&byamlIter, "FootPrint");
        if (iter != 0) {
            if (byamlIter.getSize() <= 0) {
                iter = 0;
            } else {
                iter = 1;
            }
        }
    }
    return iter;
}

const char* FootPrintInfo::getModelName(s32 index)
{
    s32 b10;
    s32 v7;
    al::ByamlIter byamlIter2;
    mIter->tryGetIterByKey(&byamlIter2, "FootPrint");
    al::ByamlIter byamlIter;
    if (byamlIter2.tryGetIterByIndex(&byamlIter, index) && byamlIter.tryGetStringByKey((const char**)&b10, "Model")) {
        v7 = b10;
    } else {
        v7 = 0;
    }
    return (const char*)v7;
}

void rp::calcFigureAfterDamage(PlayerFigure* outFigure, s32 self, const PlayerFigure& figure)
{
    *outFigure = sFigureAfterDamage[figure];
}
