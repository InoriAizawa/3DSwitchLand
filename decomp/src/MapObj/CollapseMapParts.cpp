#include "MapObj/CollapseMapParts.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Action/ActionAnimCtrlPlayingAction.hpp"
#include "Library/Action/ActionAnimType.hpp"
#include "Library/Anim/AnimResourceInit.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Area/AreaObjFind.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Model/AnimPlayerMat.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Nerve/CollapseMapPartsNrvBreak.hpp"
#include "Library/Nerve/CollapseMapPartsNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchInitKill.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/CollapseMapPartsFallSign.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/PatanBoardParts.hpp"
#include "MapObj/Plant.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BD80C;
extern s32 data_003BD810;
extern s32 data_003BD814;
extern s32 data_003BD818;

f32 al::getActionFrameMax(al::LiveActor* actor, const char* actionName)
{
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) {
        al::ActionAnimCtrl* animCtrl = actorActionKeeper->mAnimCtrl;
        if (animCtrl) return animCtrl->getActionFrameMax(actionName);
    }
    return al::getAnimFrameMax(actor, actionName, cActionAnimType_None);
}

f32 al::getAnimFrameMax(al::LiveActor* actor, const char* animName, ActionAnimType animType)
{
    if (animType == cActionAnimType_None) {
        al::AnimPlayerSkl* sklAnim = actor->mModelKeeper->mModelCtr->mSklAnim;
        if (sklAnim && sklAnim->isAnimExist(animName)) return actor->mModelKeeper->mModelCtr->mSklAnim->getAnimFrameMax(animName);
        al::AnimPlayerSimple* mclAnim = actor->mModelKeeper->mModelCtr->mMclAnim;
        if (mclAnim && mclAnim->isAnimExist(animName)) return actor->mModelKeeper->mModelCtr->mMclAnim->getAnimFrameMax(animName);
        al::AnimPlayerSimple* mtpAnim = actor->mModelKeeper->mModelCtr->mMtpAnim;
        if (mtpAnim && mtpAnim->isAnimExist(animName)) return actor->mModelKeeper->mModelCtr->mMtpAnim->getAnimFrameMax(animName);
        al::AnimPlayerSimple* mtsAnim = actor->mModelKeeper->mModelCtr->mMtsAnim;
        if (mtsAnim && mtsAnim->isAnimExist(animName)) return actor->mModelKeeper->mModelCtr->mMtsAnim->getAnimFrameMax(animName);
        al::AnimPlayerMat* matAnim = actor->mModelKeeper->mModelCtr->mMatAnim;
        if (matAnim && matAnim->isAnimExist(animName)) return actor->mModelKeeper->mModelCtr->mMatAnim->getAnimFrameMax(animName);
        al::AnimPlayerSimple* visAnim = actor->mModelKeeper->mModelCtr->mVisAnim;
        if (visAnim && visAnim->isAnimExist(animName)) return actor->mModelKeeper->mModelCtr->mVisAnim->getAnimFrameMax(animName);
    } else {
        if (animType == cActionAnimType_Skl) return actor->mModelKeeper->mModelCtr->mSklAnim->getAnimFrameMax(animName);
        if (animType == cActionAnimType_Mcl) return actor->mModelKeeper->mModelCtr->mMclAnim->getAnimFrameMax(animName);
        if (animType == cActionAnimType_Mtp) return actor->mModelKeeper->mModelCtr->mMtpAnim->getAnimFrameMax(animName);
        if (animType == cActionAnimType_Mts) return actor->mModelKeeper->mModelCtr->mMtsAnim->getAnimFrameMax(animName);
        if (animType == cActionAnimType_Mat) return actor->mModelKeeper->mModelCtr->mMatAnim->getAnimFrameMax(animName);
        if (animType == cActionAnimType_Vis) return actor->mModelKeeper->mModelCtr->mVisAnim->getAnimFrameMax(animName);
    }
    return 1.0f;
}

bool CollapseMapParts::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (al::isMsgPlayerFloorTouch(msg) && mIsFallByTouch && al::isNerve(this, &sCollapseMapPartsNrvWait)) {
        al::invalidateClipping(this);
        if (mFallDelay <= mFallSignTime) {
            al::startNerveAction(this, "FallSign");
        } else {
            al::startNerveAction(this, "Touch");
        }
        return true;
    }
    if (al::isMsg53(msg) && mIsBreakable && !al::isNerve(this, &sCollapseMapPartsNrvBreak)) {
        sead::Vector3f* trans = &al::getTrans(this);
        f32 x21 = trans->x;
        f32 y = trans->y;
        mInitTrans.z = trans->z;
        mInitTrans.x = x21;
        mInitTrans.y = y;
        al::startNerveAction(this, "Break");
        al::invalidateClipping(this);
    }
    return false;
}

void CollapseMapParts::init(const al::ActorInitInfo& info)
{
    s32 b50[14];
    al::initNerveAction(this, "Wait", &sCollapseMapPartsNerveActionCollector, 0);
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    sead::Vector3f* vector3f = &al::getTrans(this);
    mInitTrans.x = vector3f->x;
    mInitTrans.y = vector3f->y;
    mInitTrans.z = vector3f->z;
    al::calcUpDir((sead::Vector3f*)((s32)b50 + 0x18), this);
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    f32 x17 = -field<f32>(b50, 0x20);
    f32 x18 = -field<f32>(b50, 0x1C);
    field<f32>(b50, 0xC) = -field<f32>(b50, 0x18);
    field<f32>(b50, 0x10) = x18;
    field<f32>(b50, 0x14) = x17;
    ((sead::Vector3f*)((s32)b50 + 0x24))->setMul(*(sead::Vector3f*)((s32)b50 + 0xC), al::getClippingRadius(this) * 0.5f);
    copy<3>(b50, (void*)((s32)b50 + 0x24));
    ((sead::Vector3f*)((s32)b50 + 0x24))->setAdd(*vector3f2, *(sead::Vector3f*)b50);
    copy<3>(&mClippingCenter, (void*)((s32)b50 + 0x24));
    al::setClippingInfo(this, &mClippingCenter, al::getClippingRadius(this));
    al::tryGetArg0(&mFallTime, info);
    al::tryGetArg1(&mFallDelay, info);
    if (al::tryGetArg2((f32*)&unk78, info)) (f32&)unk78.unk0 = flt(unk78.unk0) * 0.01f;
    al::tryGetArg3(&mIsBreakable, info);
    al::tryGetArg4(&mIsFallByTouch, info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
    if (al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info)) {
        s32 v29 = data_003BD80C;
        s32 v30 = data_003BD810;
        field<s32>(b50, 0x2C) = (s32)this;
        field<s32>(b50, 0x28) = (s32)data_003D5C5C;
        field<s32>(b50, 0x30) = v29;
        field<s32>(b50, 0x34) = v30;
        al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), *(al::FunctorBase*)((s32)b50 + 0x28));
    }
    if (al::initStageSwitchB(&((al::IUseStageSwitch&)*this), info)) {
        s32 v34 = data_003BD814;
        s32 v35 = data_003BD818;
        field<s32>(b50, 0x2C) = (s32)this;
        field<s32>(b50, 0x28) = (s32)data_003D5C5C;
        field<s32>(b50, 0x30) = v34;
        field<s32>(b50, 0x34) = v35;
        al::listenStageSwitchOnB(&((al::IUseStageSwitch&)*this), *(al::FunctorBase*)((s32)b50 + 0x28));
    }
    if (al::initStageSwitchKill(&((al::IUseStageSwitch&)*this), info)) al::trySyncStageSwitchKill(this);
    bool v41 = al::isExistAction(this, "FallSign");
    mIsExistFallSign = v41;
    if (v41) mFallSignTime = toInt(al::getActionFrameMax(this, "FallSign"));
    mIsExistBreak = al::isExistAction(this, "Break");
}

void CollapseMapParts::kill()
{
    al::LiveActor::kill();
}

void CollapseMapPartsNrvBreak::execute(al::NerveKeeper* a1)
{
    ((CollapseMapParts*)a1->mHost)->exeBreak();
}

CollapseMapParts::CollapseMapParts(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mFallSignTime = 0;
    mFallDelay = 0xA;
    mFallTime = 0x3C;
    (f32&)unk78.unk0 = 1.0f;
    mIsExistFallSign = false;
    mIsExistBreak = false;
    mIsBreakable = false;
    mIsFallByTouch = true;
    mClippingCenter = *&sead::Vector3f::zero;
}

f32 al::getMtpAnimFrameMax(al::LiveActor* actor, const char* animName)
{
    return actor->mModelKeeper->mModelCtr->mMtpAnim->getAnimFrameMax(animName);
}

f32 al::getMtsAnimFrameMax(al::LiveActor* actor, const char* animName)
{
    return actor->mModelKeeper->mModelCtr->mMtsAnim->getAnimFrameMax(animName);
}

f32 al::getVisAnimFrameMax(al::LiveActor* actor, const char* animName)
{
    return actor->mModelKeeper->mModelCtr->mVisAnim->getAnimFrameMax(animName);
}

al::AnimResource* al::AnimResourceTable::tryFind(const char* name)
{
    al::AnimResource* animResource;
    s32 i = 0;
    if (mResourceNum > 0) {
        for (;;) {
            animResource = &mResources[i];
            if (al::isEqualString(animResource->mName, name)) break;
            i++;
            if (mResourceNum <= i) return NULL;
        }
        return animResource;
    }
    return NULL;
}

f32 al::getMatAnimFrameMax(al::LiveActor* actor, const char* animName)
{
    return actor->mModelKeeper->mModelCtr->mMatAnim->getAnimFrameMax(animName);
}

f32 al::AnimPlayerMat::getAnimFrameMax(const char* animName)
{
    al::AnimResource* animResource = mResourceTable->find(animName);
    return field<f32>(animResource->mResource, 0x14);
}

bool al::AnimPlayerMat::isAnimExist(const char* animName)
{
    s32 v = (s32)mResourceTable->tryFind(animName);
    if (v != 0) v = 1;
    return v;
}

f32 al::getMclAnimFrameMax(al::LiveActor* actor, const char* animName)
{
    return actor->mModelKeeper->mModelCtr->mMclAnim->getAnimFrameMax(animName);
}

f32 al::AnimPlayerSimple::getAnimFrameMax(const char* animName)
{
    al::AnimResource* animResource = mResourceTable->find(animName);
    return field<f32>(animResource->mResource, 0x14);
}

bool al::AnimPlayerSimple::isAnimExist(const char* animName)
{
    s32 v = (s32)mResourceTable->tryFind(animName);
    if (v != 0) v = 1;
    return v;
}

f32 al::getSklAnimFrameMax(al::LiveActor* actor, const char* animName)
{
    return actor->mModelKeeper->mModelCtr->mSklAnim->getAnimFrameMax(animName);
}

f32 al::AnimPlayerSkl::getAnimFrameMax(const char* animName)
{
    al::AnimResource* animResource = mResourceTable->find(animName);
    return field<f32>(animResource->mResource, 0x14);
}

bool al::AnimPlayerSkl::isAnimExist(const char* animName)
{
    s32 v = (s32)mResourceTable->tryFind(animName);
    if (v != 0) v = 1;
    return v;
}

f32 al::ActionAnimCtrl::getActionFrameMax(const char* actionName)
{
    const char* name;
    al::ActionAnimInfo* infos;
    s32 i = 0;
    if (mInfoNum > 0) {
        for (;;) {
            infos = mInfos[i];
            if (al::isEqualString(infos->mActionName, actionName)) break;
            i++;
            if (mInfoNum <= i) return al::getAnimFrameMax(mActor, actionName, cActionAnimType_None);
        }
        if (infos) {
            ActionAnimType actionAnimType = infos->mActionAnimType;
            if (actionAnimType == cActionAnimType_None) {
                for (s32 j = 0; infos->mSklAnimNum > j; j++) {
                    name = infos->mSklAnims[j].mName;
                    al::LiveActor* actor = mActor;
                    if (!name) name = infos->mActionName;
                    if (al::isSklAnimExist(actor, name)) return al::getSklAnimFrameMax(mActor, name);
                }
                const char* name2 = infos->mMatAnim.mName;
                al::LiveActor* actor2 = mActor;
                if (!name2) name2 = infos->mActionName;
                if (al::isMatAnimExist(actor2, name2)) return al::getMatAnimFrameMax(mActor, name2);
                const char* name3 = infos->mMclAnim.mName;
                al::LiveActor* actor3 = mActor;
                if (!name3) name3 = infos->mActionName;
                if (al::isMclAnimExist(actor3, name3)) return al::getMclAnimFrameMax(mActor, name3);
                const char* name4 = infos->mMtpAnim.mName;
                al::LiveActor* actor4 = mActor;
                if (!name4) name4 = infos->mActionName;
                if (al::isMtpAnimExist(actor4, name4)) return al::getMtpAnimFrameMax(mActor, name4);
                const char* name5 = infos->mMtsAnim.mName;
                al::LiveActor* actor5 = mActor;
                if (!name5) name5 = infos->mActionName;
                if (al::isMtsAnimExist(actor5, name5)) return al::getMtsAnimFrameMax(mActor, name5);
                const char* name6 = infos->mVisAnim.mName;
                al::LiveActor* actor6 = mActor;
                if (!name6) name6 = infos->mActionName;
                if (!al::isVisAnimExist(actor6, name6)) return 1.0f;
                return al::getVisAnimFrameMax(mActor, name6);
            }
            if (actionAnimType == cActionAnimType_Skl) {
                for (s32 k = 0; infos->mSklAnimNum > k; k++) {
                    name = infos->mSklAnims[k].mName;
                    al::LiveActor* actor7 = mActor;
                    if (!name) name = infos->mActionName;
                    if (al::isSklAnimExist(actor7, name)) return al::getSklAnimFrameMax(mActor, name);
                }
                return 0.0f;
            }
            if (actionAnimType == cActionAnimType_Mcl) {
                const char* name7 = infos->mMclAnim.mName;
                al::LiveActor* actor8 = mActor;
                if (!name7) name7 = infos->mActionName;
                return al::getMclAnimFrameMax(actor8, name7);
            }
            if (actionAnimType == cActionAnimType_Mtp) {
                const char* name8 = infos->mMtpAnim.mName;
                al::LiveActor* actor9 = mActor;
                if (!name8) name8 = infos->mActionName;
                return al::getMtpAnimFrameMax(actor9, name8);
            }
            if (actionAnimType == cActionAnimType_Mts) {
                const char* name9 = infos->mMtsAnim.mName;
                al::LiveActor* actor10 = mActor;
                if (!name9) name9 = infos->mActionName;
                return al::getMtsAnimFrameMax(actor10, name9);
            }
            if (actionAnimType == cActionAnimType_Mat) {
                const char* name10 = infos->mMatAnim.mName;
                al::LiveActor* actor11 = mActor;
                if (!name10) name10 = infos->mActionName;
                return al::getMatAnimFrameMax(actor11, name10);
            }
            if (actionAnimType != cActionAnimType_Vis) return 1.0f;
            const char* name11 = infos->mVisAnim.mName;
            al::LiveActor* actor12 = mActor;
            if (!name11) name11 = infos->mActionName;
            return al::getVisAnimFrameMax(actor12, name11);
        }
    }
    return al::getAnimFrameMax(mActor, actionName, cActionAnimType_None);
}

const char* CollapseMapPartsNrvBreak::vf08()
{
    return "Break";
}
