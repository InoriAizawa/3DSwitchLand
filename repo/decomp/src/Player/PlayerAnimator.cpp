#include "Player/PlayerAnimator.hpp"

#include "Item/ItemAppearPopUpAbove.hpp"
#include "Library/Anim/AnimResourceInit.hpp"
#include "Library/Animation/AnimInterpTableStart.hpp"
#include "Library/Area/AreaObjFind.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimEnd.hpp"
#include "Library/Model/AnimPlayerMat.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Nw/AnimInterpolator.hpp"
#include "Library/Nw/C_003D91E8.hpp"
#include "Library/Nw/TransformAnimEvaluator.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/BlockQuestionFlying.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAnimatorTypes.hpp"
#include "Player/PlayerModel.hpp"
#include "Player/PlayerModelHolder.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPropertyFront.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerAnimator::endSubAnim()
{
    mIsPlayingSubAnim = false;
    const char* p = rp::getPlayerAnimName(mAnimFrameCtrl->mAnimName);
    al::tryStartAction(mActor, p);
    al::setSklAnimFrameAll(mActor, true, mAnimFrameCtrl->mFrame);
    al::setSklAnimFrameRate(mActor, true, mAnimFrameCtrl->mFrameRate);
    PlayerModelHolder* modelHolder = mModelHolder;
    PlayerModel* models = modelHolder->mModels[modelHolder->mFigure];
    bool v9 = al::tryStartActionIfExist(models, rp::getPlayerAnimName(mAnimFrameCtrl->mAnimName));
    mIsExistModelAnim = v9;
    if (v9) {
        al::setSklAnimFrameAll(models, true, mAnimFrameCtrl->mFrame);
        al::setSklAnimFrameRate(models, true, mAnimFrameCtrl->mFrameRate);
        if (mIsExistModelAnim && mIsSetBlendWeight) {
            PlayerModelHolder* modelHolder2 = mModelHolder;
            al::setSklAnimBlendWeightQuintuple(modelHolder2->mModels[modelHolder2->mFigure], mBlendWeight[0], mBlendWeight[1], mBlendWeight[2], mBlendWeight[3], mBlendWeight[4]);
        }
    }
}

void PlayerAnimator::setAnimRate(f32 rate)
{
    mAnimFrameCtrl->mFrameRate = rate;
    if (!mIsPlayingSubAnim) {
        al::setSklAnimFrameRate(mActor, true, rate);
        if (mIsExistModelAnim) {
            PlayerModelHolder* modelHolder = mModelHolder;
            PlayerModel* models = modelHolder->mModels[modelHolder->mFigure];
            if (al::isExistSklAnim(models)) al::setSklAnimFrameRate(models, true, rate);
        }
    }
}

void PlayerAnimator::setAnimFrame(f32 frame)
{
    mAnimFrameCtrl->setFrame(frame);
    if (!mIsPlayingSubAnim) {
        al::setSklAnimFrameAll(mActor, true, frame);
        if (mIsExistModelAnim) {
            PlayerModelHolder* modelHolder = mModelHolder;
            PlayerModel* models = modelHolder->mModels[modelHolder->mFigure];
            if (al::isExistSklAnim(models)) al::setSklAnimFrameAll(models, true, frame);
        }
    }
}

void PlayerAnimator::startSubAnim(const sead::SafeString& name)
{
    sead::FixedSafeString<128> string;
    rp::makePlayerAnimName(&string, name, mActor, mIsUseReverseAnim);
    const char* p = string.cstr();
    al::tryStartAction(mActor, p);
    const char* p2 = string.cstr();
    PlayerModelHolder* modelHolder = mModelHolder;
    al::tryStartActionIfExist(modelHolder->mModels[modelHolder->mFigure], p2);
    mIsPlayingSubAnim = true;
}

void PlayerAnimator::setBlendWeight(f32 weight0, f32 weight1, f32 weight2, f32 weight3, f32 weight4)
{
    bool isPlayingSubAnim = mIsPlayingSubAnim;
    mBlendWeight[0] = weight0;
    mBlendWeight[1] = weight1;
    mBlendWeight[2] = weight2;
    mBlendWeight[3] = weight3;
    mBlendWeight[4] = weight4;
    mIsSetBlendWeight = true;
    if (isPlayingSubAnim || !mIsExistModelAnim) return;
    PlayerModelHolder* modelHolder = mModelHolder;
    al::setSklAnimBlendWeightQuintuple(modelHolder->mModels[modelHolder->mFigure], weight0, weight1, weight2, weight3, weight4);
}

void PlayerAnimator::startMclAnim(const sead::SafeString& name)
{
    const char* p = name.cstr();
    PlayerModelHolder* modelHolder = mModelHolder;
    mIsExistMclAnim = al::tryStartMclAnimIfExist(modelHolder->mModels[modelHolder->mFigure], p);
}

void PlayerAnimator::cancelInterp()
{
    if (mIsPlayingSubAnim) return;
    PlayerModelHolder* modelHolder = mModelHolder;
    al::cancelSklAnimInterp(modelHolder->mModels[modelHolder->mFigure]);
}

void PlayerAnimator::startAnim(const sead::SafeString& name)
{
    sead::Vector3f vector;
    al::calcSideDir(&vector, mActor);
    sead::FixedSafeString<128> string;
    rp::makePlayerAnimName(&string, name, mActor, mIsUseReverseAnim);
    mAnimFrameCtrl->start(mActor, string);
    if (!mIsPlayingSubAnim) {
        const char* p = string.cstr();
        al::tryStartAction(mActor, p);
        PlayerModelHolder* modelHolder = mModelHolder;
        PlayerModel* models = modelHolder->mModels[modelHolder->mFigure];
        mIsExistModelAnim = al::tryStartActionIfExist(models, string.cstr());
    }
    setAnimRate(1.0f);
    mIsSetBlendWeight = false;
}

PlayerAnimator::PlayerAnimator(al::LiveActor* a1, PlayerModelHolder* a2)
{
    mActor = a1;
    mIsExistModelAnim = false;
    mIsExistMclAnim = false;
    mModelHolder = a2;
    PlayerAnimFrameCtrl* p = new PlayerAnimFrameCtrl();
    mIsPlayingSubAnim = false;
    mAnimFrameCtrl = p;
    mIsUseReverseAnim = true;
}

void PlayerAnimFrameCtrl::start(al::LiveActor* actor, const sead::SafeString& animName)
{
    ((sead::BufferedSafeString*)this)->copy(animName);
    mIsLoop = al::isActionOneTime(actor, animName.cstr()) ^ 1;
    mFrame = 0.0f;
    mFrameMax = al::getActionFrameMax(actor, animName.cstr());
    mFrameRate = 1.0f;
    mIsStart = true;
}

void PlayerAnimFrameCtrl::setFrame(f32 frame)
{
    f32 frameMax = mFrameMax;
    if (!mIsLoop) {
        f32 frame2 = mFrame;
        if (!(frame2 > frameMax)) frameMax = frame2;
        mFrame = frameMax;
    } else {
        mFrame = frame - (f32)(u32)toUInt(frame / frameMax) * frameMax;
    }
    mIsStart = true;
}

bool al::isActionOneTime(al::LiveActor* actor, const char* actionName)
{
    if (al::isSklAnimExist(actor, actionName)) return al::isSklAnimOneTime(actor, actionName);
    if (al::isMclAnimExist(actor, actionName)) return al::isMclAnimOneTime(actor, actionName);
    if (al::isMtpAnimExist(actor, actionName)) return al::isMtpAnimOneTime(actor, actionName);
    if (al::isMtsAnimExist(actor, actionName)) return al::isMtsAnimOneTime(actor, actionName);
    if (al::isMatAnimExist(actor, actionName)) return al::isMatAnimOneTime(actor, actionName);
    if (!al::isVisAnimExist(actor, actionName)) return true;
    return al::isVisAnimOneTime(actor, actionName);
}

void al::AnimInterpTable::cancelInterp()
{
    mInterpFrameMax = 0;
    mRestInterpFrame = 0;
}

void al::cancelSklAnimInterp(al::LiveActor* actor)
{
    actor->mModelKeeper->mModelCtr->mSklAnim->mInterpTable->cancelInterp();
}

void al::setSklAnimBlendWeightQuintuple(al::LiveActor* actor, f32 weight0, f32 weight1, f32 weight2, f32 weight3, f32 weight4)
{
    actor->mModelKeeper->mModelCtr->mSklAnim->setBlendWeight(0, weight0);
    actor->mModelKeeper->mModelCtr->mSklAnim->setBlendWeight(1, weight1);
    actor->mModelKeeper->mModelCtr->mSklAnim->setBlendWeight(2, weight2);
    actor->mModelKeeper->mModelCtr->mSklAnim->setBlendWeight(3, weight3);
    actor->mModelKeeper->mModelCtr->mSklAnim->setBlendWeight(4, weight4);
}

void al::AnimPlayerSkl::setBlendWeight(s32 index, f32 weight)
{
    nw::gfx::AnimInterpolator* blender = mBlender;
    blender->mWeightsBegin[index] = weight;
    blender->mNormalizedWeightsBegin[index] = weight;
    blender->mIsWeightDirty = true;
}

bool al::isMclAnimOneTime(al::LiveActor* actor, const char* animName)
{
    return actor->mModelKeeper->mModelCtr->mMclAnim->isAnimOneTime(animName);
}

// Luigi's own animation is taken if there is one ("Luigi..."), and the one for the mirrored model ("...Reverse").
void rp::makePlayerAnimName(sead::BufferedSafeString* outName, const sead::SafeString& animName, al::LiveActor* actor, bool isUseReverse)
{
    copyString(outName, animName, -1);
    if (rp::isPlayerLuigi()) {
        sead::FormatFixedSafeString<128> altName("Luigi%s", outName->cstr());
        if (al::isExistAction(actor, altName.cstr())) copyString(outName, altName, -1);
    }
    if (isUseReverse) {
        sead::FormatFixedSafeString<128> altName2("%sReverse", outName->cstr());
        if (al::isExistAction(actor, altName2.cstr())) copyString(outName, altName2, -1);
    }
}

bool al::isExistSklAnim(al::LiveActor* actor)
{
    s32 sklAnim = (s32)actor->mModelKeeper->mModelCtr->mSklAnim;
    if (sklAnim != 0) sklAnim = 1;
    return sklAnim;
}

// Sets the first animation's frame; the blended ones get the same frame or, with isSameRate, the same part of their length.
void al::setSklAnimFrameAll(al::LiveActor* actor, bool isSameRate, f32 frame)
{
    al::AnimPlayerSkl* sklAnim = actor->mModelKeeper->mModelCtr->mSklAnim;
    sklAnim->setAnimFrame(0, frame);
    if (!isSameRate) {
        s32 i = 1;
        if (sklAnim->getAnimObjNum() > 1) {
            do {
                if (actor->mModelKeeper->mModelCtr->mSklAnim->isExistAnimObj(i)) actor->mModelKeeper->mModelCtr->mSklAnim->setAnimFrame(i, frame);
                i++;
            } while (sklAnim->getAnimObjNum() > i);
        }
    } else {
        f32 frameRate = frame / sklAnim->getFrameMax(0);
        s32 j = 1;
        if (sklAnim->getAnimObjNum() > 1) {
            do {
                if (actor->mModelKeeper->mModelCtr->mSklAnim->isExistAnimObj(j)) {
                    f32 blendFrameMax = sklAnim->getFrameMax(j);
                    actor->mModelKeeper->mModelCtr->mSklAnim->setAnimFrame(j, blendFrameMax * frameRate);
                }
                j++;
            } while (sklAnim->getAnimObjNum() > j);
        }
    }
}

const char* rp::getPlayerAnimName(const sead::SafeString& animName)
{
    return animName.cstr();
}

bool PlayerAnimator::isSubAnimEnd()
{
    bool v;
    if (mIsPlayingSubAnim) {
        v = al::isActionEnd(mActor);
        if (!v) return v;
    }
    v = true;
    return v;
}

f32 PlayerAnimator::getAnimFrameMaxByName(const sead::SafeString& name)
{
    const char* p = name.cstr();
    PlayerModelHolder* modelHolder = mModelHolder;
    if (!al::isSklAnimExist(modelHolder->mModels[modelHolder->mFigure], p)) return al::getSklAnimFrameMax(mActor, name.cstr());
    const char* p2 = name.cstr();
    PlayerModelHolder* modelHolder2 = mModelHolder;
    return al::getSklAnimFrameMax(modelHolder2->mModels[modelHolder2->mFigure], p2);
}

f32 PlayerAnimator::getAnimFrameMax()
{
    return mAnimFrameCtrl->mFrameMax;
}

f32 PlayerAnimator::getSubAnimFrame()
{
    return al::getActionFrame(mActor);
}

bool PlayerAnimator::isMclAnimEnd()
{
    if (!mIsExistMclAnim) return true;
    PlayerModelHolder* modelHolder = mModelHolder;
    return al::isMclAnimEnd(modelHolder->mModels[modelHolder->mFigure]);
}

bool PlayerAnimator::isAnim(const sead::SafeString& name)
{
    bool isEqual;
    sead::FixedSafeString<128> animName;
    rp::makePlayerAnimName(&animName, name, mActor, false);
    sead::FixedSafeString<128> reverseName;
    al::LiveActor* actor = mActor;
    sead::FormatFixedSafeString<128> reverseFormat("%sReverse", animName.cstr());
    if (al::isExistAction(actor, reverseFormat.cstr())) copyString(&reverseName, reverseFormat, -1);
    const char* p2 = animName.cstr();
    if (!al::isEqualString(rp::getPlayerAnimName(mAnimFrameCtrl->mAnimName), p2)) {
        const char* p3 = reverseName.cstr();
        isEqual = al::isEqualString(rp::getPlayerAnimName(mAnimFrameCtrl->mAnimName), p3);
        if (!isEqual) return isEqual;
    }
    isEqual = true;
    return isEqual;
}

f32 PlayerAnimator::getBlendWeight(s32 index)
{
    return mBlendWeight[index];
}

bool PlayerAnimator::isSubAnim(const sead::SafeString& name)
{
    bool isPlayingSubAnim = mIsPlayingSubAnim;
    if (isPlayingSubAnim) {
        sead::FixedSafeString<128> animName;
        rp::makePlayerAnimName(&animName, name, mActor, false);
        sead::FixedSafeString<128> reverseName;
        al::LiveActor* actor = mActor;
        sead::FormatFixedSafeString<128> reverseFormat("%sReverse", animName.cstr());
        if (al::isExistAction(actor, reverseFormat.cstr())) copyString(&reverseName, reverseFormat, -1);
        const char* p2 = animName.cstr();
        if (!al::isEqualString(al::getPlayingSklAnimName(mActor, 0), p2)) {
            const char* p3 = reverseName.cstr();
            isPlayingSubAnim = al::isEqualString(al::getPlayingSklAnimName(mActor, 0), p3);
            if (!isPlayingSubAnim) return isPlayingSubAnim;
        }
        isPlayingSubAnim = true;
    }
    return isPlayingSubAnim;
}

bool PlayerAnimator::isAnimEnd()
{
    PlayerAnimFrameCtrl* animFrameCtrl = mAnimFrameCtrl;
    return !animFrameCtrl->mIsLoop && animFrameCtrl->mFrame >= animFrameCtrl->mFrameMax ? 1 : 0;
}

f32 PlayerAnimator::getAnimFrame()
{
    return mAnimFrameCtrl->getCurrentFrame();
}

bool al::isMatAnimOneTime(al::LiveActor* actor, const char* animName)
{
    al::AnimResource* animResource = actor->mModelKeeper->mModelCtr->mMatAnim->mResourceTable->find(animName);
    return field<u8>(animResource->mResource, 0x10) == 0 ? 1 : 0;
}

f32 al::AnimPlayerMat::getAnimFrameRate(s32 index)
{
    return field<f32>((u32)mAnims.mPtrNum > (u32)index ? mAnims.mPtrs[index] : NULL, 0x40);
}

const char* al::AnimPlayerMat::getPlayingAnimName(s32 index)
{
    s32 v = field<s32>((u32)mAnims.mPtrNum > (u32)index ? mAnims.mPtrs[index] : NULL, 0x54);
    s32 v2 = field<s32>(v, 0x8);
    return v2 != 0 ? (const char*)(v + v2 + 8) : NULL;
}

bool al::isSklAnimEnd(al::LiveActor* actor, s32 index)
{
    C_003D91E8* c_003D91E8 = &actor->mModelKeeper->mModelCtr->mSklAnim->getAnimObj(index)->unk30;
    return field<f32>(c_003D91E8, 0x18) <= field<f32>(c_003D91E8, 0x8) ? 1 : 0;
}

bool al::isSklAnimOneTime(al::LiveActor* actor, const char* animName)
{
    al::AnimResource* animResource = actor->mModelKeeper->mModelCtr->mSklAnim->mResourceTable->find(animName);
    return field<u8>(animResource->mResource, 0x10) == 0 ? 1 : 0;
}
