#include "Player/PlayerDecorationCreate.hpp"

#include "Layout/FileInfo.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Execute/ExecutorActorModelDrawModelCache.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorSensorUtil.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Player/PlayerArchiveNames.hpp"
#include "Player/PlayerCharacter.hpp"
#include "Player/PlayerCharacterGet.hpp"
#include "Player/PlayerDecoration.hpp"
#include "Player/PlayerDecorationCtrlHolder.hpp"
#include "Player/PlayerDecorationMclAnimCtrl.hpp"
#include "Player/PlayerHandControlJoint.hpp"
#include "Player/PlayerHandVisAnimCtrl.hpp"
#include "Player/PlayerModel.hpp"
#include "Player/PlayerTailSklAnimCtrl.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool rp::isPlayerCharacterLuigi()
{
    PlayerCharacter* playerCharacter = getPlayerCharacter();
    return playerCharacter->mIsLuigi;
}

void WipeHolder::closeEndFadeBlack()
{
    mFadeBlack->closeEnd();
}

void WipeHolder::tryStartOpenCurtain()
{
    mFadeBlack->kill();
    mFadeWhite->kill();
    mWipeRing->kill();
    mWipeKinopio->kill();
    mWipeBox->kill();
    mWipeSpecialDokan->tryStartOpen(-1);
    mWipeCurtain->tryStartOpen(-1);
}

void ProductSequence::clearCurrentScene()
{
    mCurrentScene = NULL;
}

void openNextRoad(s32 courseIndex)
{
    getGameDataHolder()->getCurrentFile()->onCourseFlag(courseIndex, "\216\237\203\130\203\145\201\133\203\127\202\326\202\314\223\271\203\111\201\133\203\166\203\223" /* 次ステージへの道オープン */);
}

void setMysteryBoxEmpty(s32 courseIndex, s32 worldIndex)
{
    getGameDataHolder()->getCurrentFile()->getMysteryBox(courseIndex)->setEmpty(worldIndex);
}

void PlayerDecorationCtrlHolder::append(void* ctrl)
{
    sead::PtrArrayImpl* ctrls = mCtrls;
    s32 ptrNum = ctrls->mPtrNum;
    if (ptrNum < ctrls->mPtrNumMax) {
        ctrls->mPtrs[ptrNum] = ctrl;
        ctrls->mPtrNum++;
    }
}

PlayerDecoration* rp::createPlayerHand(const char* name, const char* archiveName, const char* animArchiveName, const al::ActorInitInfo& info, f32 frameOffset, al::LiveActor* model, const char* jointName, bool isUseShadow, bool* isHide, const char* visAnimName, const char* controlJointName, s32 controlIndex)
{
    PlayerHandControlJoint* controlJoint;
    PlayerDecorationCtrlHolder* ctrlHolder;
    void* decoration = new PlayerDecoration(name, archiveName, animArchiveName, info, model, jointName, isUseShadow, isHide);
    controlJoint = new PlayerHandControlJoint(model, controlJointName, controlIndex);
    ctrlHolder = new PlayerDecorationCtrlHolder(2);
    PlayerHandVisAnimCtrl* visAnimCtrl = new PlayerHandVisAnimCtrl((PlayerDecoration*)decoration, visAnimName, controlJoint, frameOffset);
    (ctrlHolder)->append(visAnimCtrl);
    PlayerDecorationMclAnimCtrl* mclAnimCtrl = new PlayerDecorationMclAnimCtrl((PlayerDecoration*)decoration, (PlayerModel*)model);
    (ctrlHolder)->append(mclAnimCtrl);
    ((PlayerDecoration*)decoration)->initJointController(ctrlHolder);
    return (PlayerDecoration*)decoration;
}

void PlayerModel::appendSubActor(al::LiveActor* subActor)
{
    mSubActors[mSubActorNum] = subActor;
    mSubActorNum++;
}

void PlayerDecoration::setLightTransByModel(PlayerModel* model)
{
    mActorLightCtrl->mTransPtr = model->mActorLightCtrl->mTransPtr;
}

PlayerDecoration* rp::createPlayerTail(const char* name, const char* archiveName, const char* animArchiveName, const al::ActorInitInfo& info, al::LiveActor* model, const char* jointName, bool isUseShadow, bool* isHide, const char* waitActionName)
{
    PlayerDecorationCtrlHolder* ctrlHolder;
    void* decoration = new PlayerDecoration(name, archiveName, animArchiveName, info, model, jointName, isUseShadow, isHide);
    ctrlHolder = new PlayerDecorationCtrlHolder(2);
    PlayerTailSklAnimCtrl* sklAnimCtrl = new PlayerTailSklAnimCtrl((PlayerDecoration*)decoration, (PlayerModel*)model, waitActionName);
    (ctrlHolder)->append(sklAnimCtrl);
    PlayerDecorationMclAnimCtrl* mclAnimCtrl = new PlayerDecorationMclAnimCtrl((PlayerDecoration*)decoration, (PlayerModel*)model);
    (ctrlHolder)->append(mclAnimCtrl);
    ((PlayerDecoration*)decoration)->initJointController(ctrlHolder);
    return (PlayerDecoration*)decoration;
}

PlayerModel* rp::appendPlayerHands(PlayerModel* model, const al::ActorInitInfo& info, PlayerArchiveNames* archiveNames, bool* isHideShadow)
{
    al::hideMaterialMesh(model, "MarioHand");
    model->appendSubActor(rp::createPlayerHand("\215\266\216\350" /* 左手 */, archiveNames->mHandL, NULL, info, 0.0f, model, "HandL", false, isHideShadow, archiveNames->mHandLControlName, "PartsControl", 0x4C));
    model->appendSubActor(rp::createPlayerHand("\211\105\216\350" /* 右手 */, archiveNames->mHandR, NULL, info, -58.0f, model, "HandR", false, isHideShadow, archiveNames->mHandRControlName, "PartsControl", 0x52));
    return model;
}
