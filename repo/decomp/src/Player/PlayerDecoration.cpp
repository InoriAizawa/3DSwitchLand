#include "Player/PlayerDecorationParts.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerDecoration.hpp"
#include "Player/PlayerDecorationCtrlHolder.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PlayerDecoration::control()
{
    sead::Matrix34f offsetMtx2;
    sead::Matrix34f offsetMtx;
    if (!mParentModel->mFlags.mIsHideModel) {
        bool* isHide = mIsHide;
        if (!isHide || !*isHide) {
            if (!mFlags.mIsHideModel) goto L1A;
            al::showModel(this);
            goto L1A;
        }
    }
    if (!mFlags.mIsHideModel) al::hideModel(this);
L1A:;
    sead::Vector3f* offset = mOffset;
    if (!offset || (offset->x == 0.0f && offset->y == 0.0f && offset->z == 0.0f)) {
        al::updatePoseMtx(this, mJointMtx);
    } else {
        makeIdentity(&offsetMtx);
        sead::Matrix34f* jointMtx = mJointMtx;
        sead::Vector3f* offset2 = mOffset;
        offsetMtx2.m[0][0] = jointMtx->m[0][0];
        offsetMtx2.m[0][1] = jointMtx->m[0][1];
        offsetMtx2.m[0][2] = jointMtx->m[0][2];
        offsetMtx2.m[0][3] = jointMtx->m[0][1] * offset2->y + jointMtx->m[0][2] * offset2->z + (jointMtx->m[0][3] + jointMtx->m[0][0] * offset2->x);
        offsetMtx2.m[1][0] = jointMtx->m[1][0];
        offsetMtx2.m[1][1] = jointMtx->m[1][1];
        offsetMtx2.m[1][2] = jointMtx->m[1][2];
        offsetMtx2.m[1][3] = jointMtx->m[1][1] * offset2->y + jointMtx->m[1][2] * offset2->z + (jointMtx->m[1][3] + jointMtx->m[1][0] * offset2->x);
        offsetMtx2.m[2][0] = jointMtx->m[2][0];
        offsetMtx2.m[2][1] = jointMtx->m[2][1];
        offsetMtx2.m[2][2] = jointMtx->m[2][2];
        offsetMtx2.m[2][3] = jointMtx->m[2][1] * offset2->y + jointMtx->m[2][2] * offset2->z + (jointMtx->m[2][3] + jointMtx->m[2][0] * offset2->x);
        al::updatePoseMtx(this, &offsetMtx2);
    }
    PlayerDecorationCtrlHolder* jointController = mJointController;
    if (!jointController) return;
    jointController->update();
}

void PlayerDecoration::movement()
{
    if (!mIsUpdateMovement) {
        control();
        return;
    }
    al::LiveActor::movement();
}

void PlayerDecoration::initJointController(PlayerDecorationCtrlHolder* jointController)
{
    mJointController = jointController;
    jointController->init();
}

PlayerDecoration::PlayerDecoration(const char* name, const char* archiveName, const char* animArchiveName, const al::ActorInitInfo& info, al::LiveActor* parentModel, const char* jointName, bool isUseShadow, bool* isHide)
    : al::LiveActor(name)
{
    mJointMtx = NULL;
    mIsUpdateMovement = true;
    mJointController = NULL;
    mOffset = NULL;
    mParentModel = parentModel;
    mIsHide = isHide;
    sead::Vector3f* rotate = &al::getRotate(parentModel);
    al::initActorPoseTRSV(this, al::getTrans(mParentModel), *rotate);
    al::initActorModel(this, info, archiveName, 1, animArchiveName);
    al::initActorPlayerLight(this);
    if (isUseShadow) al::initActorShadow(this, info, "InitShadow");
    initExecutor(info);
    al::invalidateClipping(this);
    al::LiveActor::makeActorDead();
    mJointMtx = al::getJointMtxPtr(mParentModel, jointName);
}

void PlayerDecoration::initExecutor(const al::ActorInitInfo& info)
{
    al::registerExecutorActor(this, info.mExecuteDirector, "\203\166\203\214\203\103\203\204\201\133\221\225\217\374" /* プレイヤー装飾 */, "\203\166\203\214\203\103\203\204\201\133\221\225\217\374" /* プレイヤー装飾 */);
}

void PlayerDecoration::makeActorAppeared()
{
    control();
    al::LiveActor::makeActorAppeared();
}
