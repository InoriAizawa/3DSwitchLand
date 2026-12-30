#include "Demo/DemoPlayerParts.hpp"

#include "Demo/DemoPlayer.hpp"
#include "Demo/DemoSceneObj.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Clipping/ClippingActorInfoList.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModelParts.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Placement/PlacementStringArg.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SeParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAnimArchiveNames.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerModel.hpp"
#include "Player/PlayerModelCreate.hpp"
#include "Player/PlayerModelHolder.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Sound/PlayerSoundReplacer.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern PlayerAnimArchiveNames sPlayerAnimArchiveNamesKoopa;

PlayerAnimArchiveNames* rp::getPlayerAnimArchiveNamesDemo()
{
    return &sPlayerAnimArchiveNamesDemo;
}

PlayerAnimArchiveNames* rp::getPlayerAnimArchiveNamesKoopa()
{
    return &sPlayerAnimArchiveNamesKoopa;
}

PlayerAnimArchiveNames* rp::getPlayerAnimArchiveNamesKoopaLast()
{
    return &sPlayerAnimArchiveNamesKoopaLast;
}

void DemoPlayer::startCut(s32 cut)
{
    const char* actionName = getActionName(cut);
    mCut = cut;
    if (!rp::isDemoActionHideModel(actionName)) {
        if (!rp::isDemoActionShowModel(actionName)) {
            if (actionName) {
                if (!mIsUseModelHolder) {
                    if (mModel->mFlags.mIsHideModel) al::showModel(mModel);
                } else {
                    PlayerModelHolder* modelHolder = mModelHolder;
                    modelHolder->showModel();
                }
                if (!mIsUseModelHolder) {
                    al::tryStartAction(mModel, actionName);
                    return;
                }
                PlayerModelHolder* modelHolder2 = mModelHolder;
                al::tryStartAction(modelHolder2->mModels[modelHolder2->mFigure], actionName);
            }
        } else {
            if (mIsUseModelHolder) {
                PlayerModelHolder* modelHolder3 = mModelHolder;
                modelHolder3->showModel();
                return;
            }
            if (mModel->mFlags.mIsHideModel) al::showModel(mModel);
        }
    } else {
        if (mIsUseModelHolder) {
            PlayerModelHolder* modelHolder4 = mModelHolder;
            modelHolder4->hideModel();
            return;
        }
        if (!mModel->mFlags.mIsHideModel) al::hideModel(mModel);
    }
}

void DemoPlayer::setFigure(s32 figure, s32 unused1, s32 unused2)
{
    PlayerFigure b8;
    if (!mIsUseModelHolder) return;
    b8 = (PlayerFigure)unused2;
    PlayerModelHolder* modelHolder = mModelHolder;
    if (modelHolder) {
        b8 = (PlayerFigure)figure;
        modelHolder->changeFigure(b8);
    }
}

void DemoPlayer::init(const al::ActorInitInfo& info, const al::ActorInitInfo& parentInfo)
{
    const char* modelName;
    s32 playerInfo[3];
    s32 figure[2];
    PlayerAnimArchiveNames* selectedNames;
    DemoSceneObj::init(info, parentInfo);
    s32 actionNum = mActionNum;
    mCutNum = actionNum;
    mCutEndFrames = (s32*)operator new[](actionNum << 2);
    for (s32 i = 0; mCutNum > i; i++) {
        mCutEndFrames[i] = -1;
        al::tryGetArg(&mCutEndFrames[i], info, i);
    }
    f32 m = mBaseMtx.m[2][0];
    f32 m2 = mBaseMtx.m[0][0];
    f32 m3 = mBaseMtx.m[1][0];
    f32 m4 = mBaseMtx.m[2][1];
    f32 m5 = mBaseMtx.m[2][2];
    f32 absValue = m;
    if (!(m > 0.0f)) absValue = -absValue;
    if (1.0f - absValue >= 1.1920929e-7f) {
        mRotate.x = atan2F(m4, m5);
        mRotate.y = asinF(-m);
        mRotate.z = atan2F(m3, m2);
    } else {
        f32 m6 = mBaseMtx.m[0][2];
        f32 m7 = mBaseMtx.m[0][1];
        mRotate.x = 0.0f;
        mRotate.y = m / absValue * -1.5707964f;
        mRotate.z = atan2F(-m7, -(m * m6));
    }
    f32 x26 = mRotate.y * 57.295776f;
    f32 x27 = mRotate.z * 57.295776f;
    mRotate.x *= 57.295776f;
    mRotate.y = x26;
    mRotate.z = x27;
    mTrans.x = mBaseMtx.m[0][3];
    mTrans.y = mBaseMtx.m[1][3];
    mTrans.z = mBaseMtx.m[2][3];
    if (!mIsGivenModel) {
        modelName = "Game";
        PlayerAnimArchiveNames* playerAnimArchiveNames = rp::getPlayerAnimArchiveNames();
        if (al::tryGetStringArg(&modelName, info, "ModelName")) {
            if (!al::isEqualString(modelName, "Game")) {
                if (!al::isEqualString(modelName, "Demo")) {
                    if (!al::isEqualString(modelName, "Koopa")) {
                        if (!al::isEqualString(modelName, "KoopaLast")) goto L88;
                        selectedNames = rp::getPlayerAnimArchiveNamesKoopaLast();
                    } else {
                        selectedNames = rp::getPlayerAnimArchiveNamesKoopa();
                    }
                } else {
                    selectedNames = rp::getPlayerAnimArchiveNamesDemo();
                }
            } else {
                selectedNames = rp::getPlayerAnimArchiveNames();
            }
            playerAnimArchiveNames = selectedNames;
        }
    L88:;
        PlayerSoundReplacer* playerSoundReplacer = rp::getPlayerSoundReplacer();
        ((PlayerActorInitInfo*)playerInfo)->mArchiveNames = rp::getPlayerArchiveNames();
        ((PlayerActorInitInfo*)playerInfo)->mAnimArchiveNames = playerAnimArchiveNames;
        ((PlayerActorInitInfo*)playerInfo)->mSoundReplacer = playerSoundReplacer;
        if (!mIsUseModelHolder) {
            al::LiveActor* model = rp::createPlayerModel((PlayerFigure)mFigure, info, (*(PlayerActorInitInfo*)playerInfo), mTrans, mRotate, NULL, NULL);
            mModel = model;
            model->makeActorDead();
            return;
        }
        PlayerModelHolder* modelHolder = new PlayerModelHolder(info, (*(PlayerActorInitInfo*)playerInfo), mTrans, mRotate, NULL, NULL);
        mModelHolder = modelHolder;
        field<s32>(figure, 0x0) = mFigure;
        vcall<void>(modelHolder, 0x0, (s32)figure);
        mModelHolder->kill();
    }
}

void DemoPlayer::end()
{
    if (mIsUseModelHolder) {
        mModelHolder->kill();
        return;
    }
    if (mIsGivenModel) return;
    al::LiveActor* model = mModel;
    model->makeActorDead();
}

void DemoPlayer::setBaseMtx(sead::Matrix34f* mtx)
{
    sead::Matrix34f matrix;
    al::multMtx(&matrix, *mtx, mBaseMtx);
    if (mIsUseModelHolder) {
        mModelHolder->appear();
        PlayerModelHolder* modelHolder = mModelHolder;
        modelHolder->hideSilhouette();
        PlayerModelHolder* modelHolder2 = mModelHolder;
        al::updatePoseMtx(modelHolder2->mModels[modelHolder2->mFigure], &matrix);
        return;
    }
    if (mFigure == 1) {
        nw::snd::writeSequenceGlobalVariable(0, 1);
    } else {
        nw::snd::writeSequenceGlobalVariable(0, 0);
    }
    al::LiveActor* model = mModel;
    model->makeActorAppeared();
    al::hideSilhouetteModel(mModel);
    al::updatePoseMtx(mModel, &matrix);
}

DemoPlayer::DemoPlayer(s32 figure, al::LiveActor* model, bool isUseModelHolder)
{
    f32 x;
    mModelHolder = NULL;
    mModel = model;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mTrans.x = sead::Vector3f::zero.x;
    mTrans.y = y;
    mTrans.z = z;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mRotate.x = sead::Vector3f::zero.x;
    mRotate.y = y2;
    mRotate.z = z2;
    f32 y3 = sead::Vector3f::zero.y;
    f32 z3 = sead::Vector3f::zero.z;
    unk5C = sead::Vector3f::zero.x;
    unk60 = y3;
    unk64 = z3;
    copy<3>((u8*)this + 0x68, (void*)&sead::Vector3f::ez);
    x = flt((s32)data_004305D8);
    f32 x2 = data_004305DC;
    unk74 = sead::Vector3f::ey.x;
    unk78 = x;
    unk7C = x2;
    mFigure = figure;
    mIsGivenModel = false;
    mIsUseModelHolder = isUseModelHolder;
    mCutEndFrames = NULL;
    mCutNum = 0;
    mCut = -1;
    mIsGivenModel = model ? 1 : 0;
}

void PlayerModelHolder::kill()
{
    if (mIsAlive) {
        PlayerModel* models = mModels[mFigure];
        models->makeActorDead();
        mIsAlive = false;
    }
}

void PlayerModelHolder::appear()
{
    if (!mIsAlive) {
        PlayerFigure figure = mFigure;
        if (figure == cPlayerFigure_Mini) {
            nw::snd::writeSequenceGlobalVariable(0, 1);
        } else {
            nw::snd::writeSequenceGlobalVariable(0, 0);
        }
        PlayerModel* models = mModels[figure];
        models->makeActorAppeared();
        mIsAlive = true;
    }
}

bool DemoPlayer::isCutEnd()
{
    s32 v;
    al::LiveActor* model;
    if (!mIsUseModelHolder) {
        model = mModel;
    } else {
        PlayerModelHolder* modelHolder = mModelHolder;
        model = modelHolder->mModels[modelHolder->mFigure];
    }
    if (!model->mFlags.mIsHideModel) {
        s32 cut = mCut;
        if (cut >= 0 && mCutNum > cut) {
            s32 cutEndFrames = mCutEndFrames[cut];
            if (cutEndFrames >= 0 && al::getActionFrame(model) > (f32)cutEndFrames) {
                v = 1;
                return v;
            }
        }
        return al::isActionEnd(model);
    }
    v = 0;
    return v;
}

al::LiveActor* DemoPlayer::getActor()
{
    al::LiveActor* model;
    if (!mIsUseModelHolder) {
        model = mModel;
    } else {
        PlayerModelHolder* modelHolder = mModelHolder;
        model = modelHolder->mModels[modelHolder->mFigure];
    }
    return model;
}
