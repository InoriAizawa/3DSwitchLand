#include "Player/PlayerModelHolderParts.hpp"

#include "Enemy/KuriboTail.hpp"
#include "Layout/ButtonGroupValidate.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Joint/JointLookAtAppend.hpp"
#include "Library/LiveActor/ActorMatAnimExist.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorSensorTypeCheck.hpp"
#include "Library/LiveActor/ActorSensorUtil.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/JointLookAtAppend.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModelParts.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Model/AnimPlayerSklFrame.hpp"
#include "Library/Model/JointScaler.hpp"
#include "Library/Nerve/NerveSmoothValue.hpp"
#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/AnimInterpolator.hpp"
#include "Library/Nw/SkeletalModel.hpp"
#include "Library/Nw/TransformAnimEvaluator.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Shadow/ShadowMaskConeCube.hpp"
#include "Library/Sound/SeParts.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAnimArchiveNames.hpp"
#include "Player/PlayerAnimator.hpp"
#include "Player/PlayerArchiveNames.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Player/PlayerDecoration.hpp"
#include "Player/PlayerDecorationCreate.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerModel.hpp"
#include "Player/PlayerModelHolder.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerSoundNameWithMaterial.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

PlayerModel* rp::createPlayerModelFire(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, bool* isHideParts)
{
    PlayerModel* p2;
    PlayerAnimArchiveNames* animArchiveNames = playerInfo.mAnimArchiveNames;
    PlayerArchiveNames* archiveNames = playerInfo.mArchiveNames;
    p2 = new PlayerModel("\203\164\203\100\203\103\203\101\203\202\203\146\203\213" /* ファイアモデル */, archiveNames->mFire, archiveNames->mFireSilhouette, animArchiveNames->mAnim, animArchiveNames->mEffect, animArchiveNames->mSe, info, trans, rotate, soundNameWithMaterial, 2);
    rp::appendPlayerHands(p2, info, archiveNames, isHideParts);
    return p2;
}

PlayerModel* rp::createPlayerModelRaccoonDogWhite(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, bool* isHideParts, sead::Vector3f* tailOffset)
{
    PlayerModel* model;
    PlayerAnimArchiveNames* animArchiveNames = playerInfo.mAnimArchiveNames;
    PlayerArchiveNames* archiveNames = playerInfo.mArchiveNames;
    model = new PlayerModel("\202\250\217\225\202\257\203\202\203\146\203\213" /* お助けモデル */, archiveNames->mRaccoonDogWhite, archiveNames->mRaccoonDogWhiteSilhouette, animArchiveNames->mAnim, animArchiveNames->mEffect, animArchiveNames->mSe, info, trans, rotate, soundNameWithMaterial, 3);
    rp::appendPlayerHands(model, info, archiveNames, isHideParts);
    PlayerDecoration* tail = rp::createPlayerTail("\202\265\202\301\202\333\203\160\201\133\203\143" /* しっぽパーツ */, archiveNames->mRaccoonDogWhiteTail, animArchiveNames->mTailAnim, info, (al::LiveActor*)model, "Hip", false, NULL, "Wait");
    tail->mOffset = tailOffset;
    tail->setLightTransByModel(model);
    (model)->appendSubActor(tail);
    al::setShadowBaseMtx((al::LiveActor*)model, al::getJointMtxPtr(tail, "Tail1"), "Tail");
    return model;
}

PlayerModel* rp::createPlayerModelMini(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, bool* isHideParts)
{
    void* model;
    const char* silhouetteName;
    PlayerArchiveNames* archiveNames = playerInfo.mArchiveNames;
    PlayerAnimArchiveNames* animArchiveNames = playerInfo.mAnimArchiveNames;
    void* p = operator new(0x70);
    if (!p) {
        model = NULL;
    } else {
        if (rp::getPlayerLeftNum() == 0x456) {
            silhouetteName = archiveNames->mMiniSilhouetteCounterStop;
        } else {
            silhouetteName = archiveNames->mMiniSilhouette;
        }
        new (p) PlayerModel("\202\277\202\321\203\202\203\146\203\213" /* ちびモデル */, archiveNames->mMini, silhouetteName, animArchiveNames->mMiniAnim, animArchiveNames->mMiniEffect, animArchiveNames->mMiniSe, info, trans, rotate, soundNameWithMaterial, 2);
        model = p;
    }
    al::hideMaterialMesh((al::LiveActor*)model, "MarioHand");
    ((PlayerModel*)model)->appendSubActor(rp::createPlayerHand("\215\266\216\350" /* 左手 */, archiveNames->mMiniHandL, NULL, info, 0.0f, (al::LiveActor*)model, "HandL", false, isHideParts, archiveNames->mMiniHandLControlName, "PartsControl", 0x4C));
    ((PlayerModel*)model)->appendSubActor(rp::createPlayerHand("\211\105\216\350" /* 右手 */, archiveNames->mMiniHandR, NULL, info, -29.0f, (al::LiveActor*)model, "HandR", false, isHideParts, archiveNames->mMiniHandRControlName, "PartsControl", 0x52));
    if (rp::getPlayerLeftNum() != 0x456) {
        al::startVisAnim((al::LiveActor*)model, "Normal");
    } else {
        al::startVisAnim((al::LiveActor*)model, "CounterStop");
    }
    return (PlayerModel*)model;
}

// With all lives there can be (1110), the player loses the cap.
PlayerModel* rp::createPlayerModelSuper(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, bool* isHideParts)
{
    s32 b40[5];
    void* model;
    const char* silhouetteName;
    PlayerArchiveNames* archiveNames = playerInfo.mArchiveNames;
    PlayerAnimArchiveNames* animArchiveNames = playerInfo.mAnimArchiveNames;
    void* p = operator new(0x70);
    if (!p) {
        model = NULL;
    } else {
        if (rp::getPlayerLeftNum() == 0x456) {
            silhouetteName = archiveNames->mSuperSilhouetteCounterStop;
        } else {
            silhouetteName = archiveNames->mSuperSilhouette;
        }
        field<s32>(b40, 0x0) = (s32)&trans;
        field<s32>(b40, 0x4) = (s32)&rotate;
        field<s32>(b40, 0x8) = (s32)soundNameWithMaterial;
        field<s32>(b40, 0xC) = 2;
        new (p) PlayerModel("\203\130\201\133\203\160\201\133\203\202\203\146\203\213" /* スーパーモデル */, archiveNames->mSuper, silhouetteName, animArchiveNames->mAnim, animArchiveNames->mEffect, animArchiveNames->mSe, info, *(sead::Vector3f*)field<s32>(b40, 0x0), *(sead::Vector3f*)field<s32>(b40, 0x4), (PlayerSoundNameWithMaterial*)field<s32>(b40, 0x8), field<s32>(b40, 0xC));
        model = p;
    }
    rp::appendPlayerHands((PlayerModel*)model, info, archiveNames, isHideParts);
    if (rp::getPlayerLeftNum() != 0x456) {
        al::startVisAnim((al::LiveActor*)model, "Normal");
    } else {
        al::startVisAnim((al::LiveActor*)model, "CounterStop");
    }
    return (PlayerModel*)model;
}

PlayerModel* rp::createPlayerModelBoomerang(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, bool* isHideParts)
{
    PlayerModel* p2;
    PlayerAnimArchiveNames* animArchiveNames = playerInfo.mAnimArchiveNames;
    PlayerArchiveNames* archiveNames = playerInfo.mArchiveNames;
    p2 = new PlayerModel("\203\165\201\133\203\201\203\211\203\223\203\202\203\146\203\213" /* ブーメランモデル */, archiveNames->mBoomerang, archiveNames->mBoomerangSilhouette, animArchiveNames->mAnim, animArchiveNames->mEffect, animArchiveNames->mSe, info, trans, rotate, soundNameWithMaterial, 2);
    rp::appendPlayerHands(p2, info, archiveNames, isHideParts);
    return p2;
}

PlayerModel* rp::createPlayerModelRaccoonDog(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, bool* isHideParts, sead::Vector3f* tailOffset)
{
    PlayerModel* model;
    PlayerAnimArchiveNames* animArchiveNames = playerInfo.mAnimArchiveNames;
    PlayerArchiveNames* archiveNames = playerInfo.mArchiveNames;
    model = new PlayerModel("\202\275\202\312\202\253\203\202\203\146\203\213" /* たぬきモデル */, archiveNames->mRaccoonDog, archiveNames->mRaccoonDogSilhouette, animArchiveNames->mAnim, animArchiveNames->mEffect, animArchiveNames->mSe, info, trans, rotate, soundNameWithMaterial, 3);
    rp::appendPlayerHands(model, info, archiveNames, isHideParts);
    PlayerDecoration* tail = rp::createPlayerTail("\202\265\202\301\202\333\203\160\201\133\203\143" /* しっぽパーツ */, archiveNames->mRaccoonDogTail, animArchiveNames->mTailAnim, info, (al::LiveActor*)model, "Hip", false, NULL, "Wait");
    tail->mOffset = tailOffset;
    tail->setLightTransByModel(model);
    (model)->appendSubActor(tail);
    al::setShadowBaseMtx((al::LiveActor*)model, al::getJointMtxPtr(tail, "Tail1"), "Tail");
    return model;
}

PlayerModel* rp::createPlayerModelRaccoonDogSpecial(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, bool* isHideParts, sead::Vector3f* tailOffset)
{
    PlayerModel* model;
    PlayerAnimArchiveNames* animArchiveNames = playerInfo.mAnimArchiveNames;
    PlayerArchiveNames* archiveNames = playerInfo.mArchiveNames;
    model = new PlayerModel("\223\301\216\352\202\275\202\312\202\253\203\202\203\146\203\213" /* 特殊たぬきモデル */, archiveNames->mRaccoonDogSpecial, archiveNames->mRaccoonDogSpecialSilhouette, animArchiveNames->mAnim, animArchiveNames->mEffect, animArchiveNames->mSe, info, trans, rotate, soundNameWithMaterial, 3);
    rp::appendPlayerHands(model, info, archiveNames, isHideParts);
    PlayerDecoration* tail = rp::createPlayerTail("\202\265\202\301\202\333\203\160\201\133\203\143" /* しっぽパーツ */, archiveNames->mRaccoonDogSpecialTail, animArchiveNames->mTailAnim, info, (al::LiveActor*)model, "Hip", false, NULL, "Wait");
    tail->mOffset = tailOffset;
    tail->setLightTransByModel(model);
    (model)->appendSubActor(tail);
    al::setShadowBaseMtx((al::LiveActor*)model, al::getJointMtxPtr(tail, "Tail1"), "Tail");
    return model;
}

void PlayerModelHolder::hideShadow()
{
    mIsHideShadow = true;
    if (mModels[mFigure]->mFlags.mIsHideShadow) return;
    al::hideShadow(mModels[mFigure]);
}

void PlayerModelHolder::hideSilhouette()
{
    if (!mIsHideSilhouette) {
        al::hideSilhouetteModel(mModels[mFigure]);
        mIsHideSilhouette = true;
    }
}

void PlayerModelHolder::showShadow()
{
    mIsHideShadow = false;
    if (!mModels[mFigure]->mFlags.mIsHideShadow) return;
    al::showShadow(mModels[mFigure]);
}

void PlayerModelHolder::hideModel()
{
    if (!mIsHideModel) {
        al::hideModel(mModels[mFigure]);
        mIsHideModel = true;
    }
}

void PlayerModelHolder::showModel()
{
    if (mIsHideModel) {
        al::showModel(mModels[mFigure]);
        mIsHideModel = false;
    }
}

void PlayerModelHolder::changeFigure(const PlayerFigure& figure)
{
    PlayerFigure oldFigure = mFigure;
    if (oldFigure != figure) {
        sead::Vector3f* trans = &al::getTrans(mModels[oldFigure]);
        al::setTrans(mModels[figure], *trans);
        sead::Vector3f* rotate = &al::getRotate(mModels[mFigure]);
        al::updatePoseRotate(mModels[figure], *rotate);
        al::resetPosition(mModels[figure]);
        if (al::isExistAnyAnim(mModels[mFigure]) && al::isExistAnyAnim(mModels[figure])) {
            const char* actionName = al::getPlayingActionName(mModels[mFigure]);
            if (actionName && al::tryStartActionIfExist(mModels[figure], actionName)) {
                if (al::isExistSklAnim(mModels[mFigure]) && al::isExistSklAnim(mModels[figure])) {
                    al::copySklAnimFrameRate(mModels[figure], mModels[mFigure]);
                    al::copySklAnimFrame(mModels[figure], mModels[mFigure]);
                    al::copySklAnimBlendWeight(mModels[figure], mModels[mFigure]);
                }
                if (al::isExistMtpAnim(mModels[mFigure]) && al::isExistMtpAnim(mModels[figure])) {
                    f32 x33 = al::getMtpAnimFrameRate(mModels[mFigure]);
                    al::setMtpAnimFrameRate(mModels[figure], x33);
                    f32 x38 = al::getMtpAnimFrame(mModels[mFigure]);
                    al::setMtpAnimFrame(mModels[figure], x38);
                }
            }
        }
        if (al::isExistMclAnim(mModels[mFigure]) && al::isExistMclAnim(mModels[figure])) {
            const char* mclAnimName = al::getPlayingMclAnimName(mModels[mFigure]);
            if (mclAnimName && al::tryStartMclAnimIfExist(mModels[figure], mclAnimName)) {
                f32 mclAnimFrameRate = al::getMclAnimFrameRate(mModels[mFigure]);
                al::setMclAnimFrameRate(mModels[figure], mclAnimFrameRate);
                f32 mclAnimFrame = al::getMclAnimFrame(mModels[mFigure]);
                al::setMclAnimFrame(mModels[figure], mclAnimFrame);
            }
        }
        PlayerModel* oldModel = mModels[mFigure];
        oldModel->makeActorDead();
        if (mIsAlive) {
            PlayerFigure figure3 = figure;
            if (figure3 == cPlayerFigure_Mini) {
                nw::snd::writeSequenceGlobalVariable(0, 1);
            } else {
                nw::snd::writeSequenceGlobalVariable(0, 0);
            }
            PlayerModel* models2 = mModels[figure3];
            models2->makeActorAppeared();
            PlayerModel* models3 = mModels[figure];
            models3->calcAnim();
        }
        PlayerModel* models4 = mModels[figure];
        if (!mIsHideModel) {
            if (models4->mFlags.mIsHideModel) al::showModel(mModels[figure]);
            s32 i = 0;
            for (;;) {
                PlayerModel* models5 = mModels[figure];
                if ((u32)models5->mSubActorNum <= (u32)i) break;
                al::LiveActor* subActor = models5->getSubActor(i);
                if (subActor->mFlags.mIsHideModel) al::showModel(mModels[figure]->getSubActor(i));
                i++;
            }
        } else {
            if (!models4->mFlags.mIsHideModel) al::hideModel(mModels[figure]);
            s32 j = 0;
            for (;;) {
                PlayerModel* models6 = mModels[figure];
                if ((u32)models6->mSubActorNum <= (u32)j) break;
                al::LiveActor* subActor2 = models6->getSubActor(j);
                if (!subActor2->mFlags.mIsHideModel) al::hideModel(mModels[figure]->getSubActor(j));
                j++;
            }
        }
        PlayerModel* models7 = mModels[figure];
        if (!mIsHideSilhouette) {
            if (al::isHideSilhouetteModel(models7)) al::showSilhouetteModel(mModels[figure]);
        } else if (!al::isHideSilhouetteModel(models7)) {
            al::hideSilhouetteModel(mModels[figure]);
        }
        PlayerModel* models8 = mModels[mFigure];
        if (!mIsHideShadow) {
            if (models8->mFlags.mIsHideShadow) al::showShadow(mModels[mFigure]);
        } else if (!models8->mFlags.mIsHideShadow) {
            al::hideShadow(mModels[mFigure]);
        }
        mFigure = figure;
    }
}

PlayerModelHolder::PlayerModelHolder(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, sead::Vector3f* tailOffset)
{
    mFigure = cPlayerFigure_Super;
    mIsAlive = false;
    mIsHideModel = false;
    mIsHideShadow = false;
    mIsHideSilhouette = false;
    PlayerModel* playerModel = rp::createPlayerModelSuper(info, playerInfo, trans, rotate, soundNameWithMaterial, &mIsHideShadow);
    rp::initPlayerJointScaler(playerModel, &mIsHideShadow);
    mModels[0] = playerModel;
    mLookAtControllers[0] = rp::initPlayerHeadLookAt(playerModel);
    PlayerModel* playerModel2 = rp::createPlayerModelMini(info, playerInfo, trans, rotate, soundNameWithMaterial, &mIsHideShadow);
    rp::initPlayerJointScaler(playerModel2, &mIsHideShadow);
    mModels[1] = playerModel2;
    mLookAtControllers[1] = rp::initPlayerHeadLookAt(playerModel2);
    PlayerModel* playerModel3 = rp::createPlayerModelFire(info, playerInfo, trans, rotate, soundNameWithMaterial, &mIsHideShadow);
    rp::initPlayerJointScaler(playerModel3, &mIsHideShadow);
    mModels[2] = playerModel3;
    mLookAtControllers[2] = rp::initPlayerHeadLookAt(playerModel3);
    PlayerModel* playerModel4 = rp::createPlayerModelRaccoonDog(info, playerInfo, trans, rotate, soundNameWithMaterial, &mIsHideShadow, tailOffset);
    rp::initPlayerJointScaler(playerModel4, &mIsHideShadow);
    mModels[3] = playerModel4;
    mLookAtControllers[3] = rp::initPlayerHeadLookAt(playerModel4);
    PlayerModel* playerModel5 = rp::createPlayerModelBoomerang(info, playerInfo, trans, rotate, soundNameWithMaterial, &mIsHideShadow);
    rp::initPlayerJointScaler(playerModel5, &mIsHideShadow);
    mModels[4] = playerModel5;
    mLookAtControllers[4] = rp::initPlayerHeadLookAt(playerModel5);
    PlayerModel* playerModel6 = rp::createPlayerModelRaccoonDogSpecial(info, playerInfo, trans, rotate, soundNameWithMaterial, &mIsHideShadow, tailOffset);
    rp::initPlayerJointScaler(playerModel6, &mIsHideShadow);
    mModels[5] = playerModel6;
    mLookAtControllers[5] = rp::initPlayerHeadLookAt(playerModel6);
    PlayerModel* playerModel7 = rp::createPlayerModelRaccoonDogWhite(info, playerInfo, trans, rotate, soundNameWithMaterial, &mIsHideShadow, tailOffset);
    rp::initPlayerJointScaler(playerModel7, &mIsHideShadow);
    mModels[6] = playerModel7;
    mLookAtControllers[6] = rp::initPlayerHeadLookAt(playerModel7);
    nw::snd::writeSequenceGlobalVariable(0, 0);
    PlayerModel* models = mModels[0];
    models->makeActorAppeared();
    mFigure = cPlayerFigure_Super;
    mIsAlive = true;
}

bool al::isHideSilhouetteModel(al::LiveActor* actor)
{
    return actor->mModelKeeper->mSilhouetteModel->mFlags.mIsHideModel;
}

bool al::isExistAnyAnim(al::LiveActor* actor)
{
    bool v;
    if (!al::isExistSklAnim(actor) && !al::isExistMclAnim(actor) && !al::isExistMtpAnim(actor) && !al::isExistMtsAnim(actor) && !al::isExistMatAnim(actor)) {
        v = al::isExistVisAnim(actor);
        if (!v) return v;
    }
    v = true;
    return v;
}

void al::copySklAnimFrame(al::LiveActor* actor, al::LiveActor* source)
{
    s32 i = 0;
    al::AnimPlayerSkl* sklAnim = source->mModelKeeper->mModelCtr->mSklAnim;
    if (sklAnim->getAnimObjNum() > 0) {
        do {
            if (actor->mModelKeeper->mModelCtr->mSklAnim->isExistAnimObj(i)) {
                f32 animFrame3 = source->mModelKeeper->mModelCtr->mSklAnim->getAnimFrame(i);
                actor->mModelKeeper->mModelCtr->mSklAnim->setAnimFrame(i, animFrame3);
            }
            i++;
        } while (sklAnim->getAnimObjNum() > i);
    }
}

f32 al::getMtpAnimFrameRate(al::LiveActor* actor)
{
    return actor->mModelKeeper->mModelCtr->mMtpAnim->getFrameRate();
}

void al::copySklAnimFrameRate(al::LiveActor* actor, al::LiveActor* source)
{
    s32 i = 0;
    al::AnimPlayerSkl* sklAnim = source->mModelKeeper->mModelCtr->mSklAnim;
    if (sklAnim->getAnimObjNum() > 0) {
        do {
            if (actor->mModelKeeper->mModelCtr->mSklAnim->isExistAnimObj(i)) {
                f32 animFrameRate3 = source->mModelKeeper->mModelCtr->mSklAnim->getAnimFrameRate(i);
                actor->mModelKeeper->mModelCtr->mSklAnim->setAnimFrameRate(i, animFrameRate3);
            }
            i++;
        } while (sklAnim->getAnimObjNum() > i);
    }
}

void al::copySklAnimBlendWeight(al::LiveActor* actor, al::LiveActor* source)
{
    s32 i = 0;
    al::AnimPlayerSkl* sklAnim = source->mModelKeeper->mModelCtr->mSklAnim;
    if (sklAnim->getAnimObjNum() > 0) {
        do {
            if (actor->mModelKeeper->mModelCtr->mSklAnim->isExistAnimObj(i) && source->mModelKeeper->mModelCtr->mSklAnim->isExistAnimObj(i)) {
                f32 blendWeight2 = source->mModelKeeper->mModelCtr->mSklAnim->getBlendWeight(i);
                actor->mModelKeeper->mModelCtr->mSklAnim->setBlendWeight(i, blendWeight2);
            }
            i++;
        } while (sklAnim->getAnimObjNum() > i);
    }
}

void al::AnimPlayerSkl::setAnimFrameRate(s32 index, f32 frameRate)
{
    nw::gfx::TransformAnimEvaluator* animObj = getAnimObj(index);
    animObj->mAnimFrameController.mStepFrame = frameRate;
    if (frameRate == 0.0f) {
        animObj->mIsCacheDirty = true;
        animObj->updateCache();
    }
    nw::gfx::TransformAnimEvaluator* animObj7 = mAnimObj;
    if (animObj7) {
        nw::gfx::SkeletalModel* modelObj = mGfxModel;
        nw::gfx::AnimBinding* animBinding = modelObj->mAnimBinding;
        s32 visibleIndex = modelObj->mSkeletalAnimGroupIndex;
        s32 maxAnimObjectNumPerGroup = animBinding->mMaxAnimObjectNumPerGroup;
        void** animObjectsBegin = animBinding->mAnimObjectsBegin;
        if (!animObjectsBegin[visibleIndex * maxAnimObjectNumPerGroup] && visibleIndex >= 0 && visibleIndex < (s32)((u8*)animBinding->mAnimGroupsEnd + -(s32)animBinding->mAnimGroupsBegin) >> 2 && maxAnimObjectNumPerGroup > 0) animObjectsBegin[visibleIndex * maxAnimObjectNumPerGroup] = animObj7;
    }
    mIsPlaying = true;
}

void al::setMtpAnimFrameRate(al::LiveActor* actor, f32 frameRate)
{
    actor->mModelKeeper->mModelCtr->mMtpAnim->setFrameRate(frameRate);
}

void al::AnimPlayerSkl::setAnimFrame(s32 index, f32 frame)
{
    nw::gfx::TransformAnimEvaluator* animObj = getAnimObj(index);
    f32 playedFrame = ((f32 (*)(s32, f32, f32, f32))animObj->mAnimFrameController.mPlayPolicy)((s32)animObj->mAnimFrameController.mUserData, animObj->mAnimFrameController.mStartFrame, animObj->mAnimFrameController.mEndFrame, frame);
    animObj->mAnimFrameController.mLastFrame = animObj->mAnimFrameController.mFrame;
    animObj->mAnimFrameController.mFrame = playedFrame;
    animObj->mIsCacheDirty = true;
    nw::gfx::TransformAnimEvaluator* animObj7 = mAnimObj;
    if (animObj7) {
        nw::gfx::SkeletalModel* gfxModel = mGfxModel;
        nw::gfx::AnimBinding* animBinding = gfxModel->mAnimBinding;
        s32 skeletalAnimGroupIndex = gfxModel->mSkeletalAnimGroupIndex;
        s32 maxAnimObjectNumPerGroup = animBinding->mMaxAnimObjectNumPerGroup;
        void** animObjectsBegin = animBinding->mAnimObjectsBegin;
        if (!animObjectsBegin[skeletalAnimGroupIndex * maxAnimObjectNumPerGroup] && skeletalAnimGroupIndex >= 0 && skeletalAnimGroupIndex < (s32)((u8*)animBinding->mAnimGroupsEnd + -(s32)animBinding->mAnimGroupsBegin) >> 2 && maxAnimObjectNumPerGroup > 0) animObjectsBegin[skeletalAnimGroupIndex * maxAnimObjectNumPerGroup] = animObj7;
    }
    mIsUpdated = true;
    mIsPlaying = true;
}

void al::setMtpAnimFrame(al::LiveActor* actor, f32 frame)
{
    actor->mModelKeeper->mModelCtr->mMtpAnim->setFrame(frame);
}

al::JointLookAtController* rp::initPlayerHeadLookAt(al::LiveActor* model)
{
    sead::Vector3f vector3;
    sead::Vector2f vector2;
    sead::Vector2f vector;
    al::JointLookAtController* jointLookAtController = al::initJointLookAtController(model, 1);
    f32 x5 = -flt((s32)data_004305D8);
    f32 x6 = -data_004305DC;
    vector3.x = -sead::Vector3f::ey.x;
    vector3.y = x5;
    vector3.z = x6;
    vector.x = -10.0f;
    vector.y = 50.0f;
    vector2.x = -45.0f;
    vector2.y = 45.0f;
    al::appendJointLookAt(jointLookAtController, model, "Head", &vector2, 0.15f, &vector, &sead::Vector3f::ex, &vector3);
    return jointLookAtController;
}

void rp::initPlayerJointScaler(al::LiveActor* model, bool* isValid)
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    al::JointScaler* jointScaler = al::initJointScaler(model, isValid, 6);
    vector.x = 0.1f;
    vector.y = 0.1f;
    vector.z = 0.1f;
    jointScaler->addJoint(model, "Head", vector);
    vector2.x = 0.1f;
    vector2.y = 0.1f;
    vector2.z = 0.1f;
    jointScaler->addJoint(model, "ArmL1", vector2);
    vector3.x = 0.1f;
    vector3.y = 0.1f;
    vector3.z = 0.1f;
    jointScaler->addJoint(model, "ArmR1", vector3);
    vector4.x = 0.1f;
    vector4.y = 0.1f;
    vector4.z = 0.1f;
    jointScaler->addJoint(model, "HandL", vector4);
    vector5.x = 0.1f;
    vector5.y = 0.1f;
    vector5.z = 0.1f;
    jointScaler->addJoint(model, "HandR", vector5);
    vector6.x = 0.8f;
    vector6.y = 0.8f;
    vector6.z = 0.8f;
    jointScaler->addJoint(model, "Spine", vector6);
}

bool al::isExistMclAnim(al::LiveActor* actor)
{
    s32 mclAnim = (s32)actor->mModelKeeper->mModelCtr->mMclAnim;
    if (mclAnim != 0) mclAnim = 1;
    return mclAnim;
}

bool al::isExistMtpAnim(al::LiveActor* actor)
{
    s32 mtpAnim = (s32)actor->mModelKeeper->mModelCtr->mMtpAnim;
    if (mtpAnim != 0) mtpAnim = 1;
    return mtpAnim;
}

al::LiveActor* PlayerModel::getSubActor(s32 index)
{
    return mSubActors[index];
}

f32 al::getMtpAnimFrame(al::LiveActor* actor)
{
    return actor->mModelKeeper->mModelCtr->mMtpAnim->getFrame();
}

bool PlayerModelHolder::isHideSilhouette()
{
    return mIsHideSilhouette;
}

bool PlayerModelHolder::isHideModel()
{
    return mIsHideModel;
}

f32 al::AnimPlayerSkl::getBlendWeight(s32 index)
{
    return mBlender->mWeightsBegin[index];
}
