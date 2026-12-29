#include "Library/Nerve/al__PropellerCameraNrvEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/GhostPlayerFrame2.hpp"
#include "Enemy/GhostPlayerRecorder.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/PropellerCamera.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveJumpRate.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__PropellerCameraNrvStandBy.hpp"
#include "Library/Nerve/al__PropellerCameraNrvWait.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "System/GetPlayerActor.hpp"
#include "Types.hpp"

void GhostPlayerRecorder::record()
{
    s32 writeIndex = mWriteIndex;
    GhostPlayerFrame* frame = &mFrames[writeIndex];
    al::LiveActor* playerActor = getPlayerActor();
    sead::Vector3f* playerTrans = &al::getTrans(playerActor);
    frame->mTrans.x = playerTrans->x;
    frame->mTrans.y = playerTrans->y;
    frame->mTrans.z = playerTrans->z;
    sead::Vector3f* playerRotate = &al::getRotate(playerActor);
    frame->mRotate.x = playerRotate->x;
    frame->mRotate.y = playerRotate->y;
    frame->mRotate.z = playerRotate->z;
    frame->mAnimFrame = al::getActionFrame(playerActor);
    frame->mActionName = al::getPlayingActionName(playerActor);
    s32 v5 = field<s32>(playerActor, 0xA4);
    frame->mIsHidden = vcall<s32>(v5, 0xC);
    if (rp::isPlayerInvincible()) frame->mIsHidden = false;
    if (mIsStopRecord == 0) {
        bool isFirstLap = mIsFirstLap;
        if (isFirstLap && mWriteIndex == 1) {
            GhostPlayerFrame* frames = mFrames;
            if (frames->mTrans.x == field<f32>(frames, 0x24) && frames->mTrans.y == field<f32>(frames, 0x28) && frames->mTrans.z == field<f32>(frames, 0x2C)) return;
        }
        if (!frame->mIsHidden && mIsLastHidden && (!isFirstLap || (u32)mWriteIndex >= 3)) {
            s32 writeIndex2 = mWriteIndex;
            GhostPlayerFrame* frames2 = mFrames;
            s32 i = 2;
            s32 checkIndex = writeIndex2 - 1;
            for (;;) {
                checkIndex--;
                if (checkIndex < 0) checkIndex += mFrameNum;
                if (!frames2[checkIndex].mIsHidden) break;
                i--;
                if (i <= 0) goto L6C;
            }
            s32 j = 3;
            do {
                writeIndex2--;
                if (writeIndex2 < 0) writeIndex2 += mFrameNum;
                GhostPlayerFrame* ghostPlayerFrame2 = &mFrames[writeIndex2];
                if (!ghostPlayerFrame2->mIsHidden) break;
                j--;
                ghostPlayerFrame2->mIsHidden = false;
            } while (j > 0);
        }
    L6C:;
        mIsLastHidden = frame->mIsHidden;
        s32 nextIndex = mWriteIndex + 1;
        s32 v10 = mFrameNum;
        mWriteIndex = nextIndex;
        if ((u32)nextIndex >= (u32)v10) {
            mIsFirstLap = false;
            mWriteIndex = 0;
        }
        s32 v11 = unk14;
        if (v11 > 0) unk14 = v11 - 1;
    }
}

void al::PropellerCameraNrvEnd::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    al::PropellerCamera* host = (al::PropellerCamera*)a1->mHost;
    sead::LookAtCamera* lookAtCamera = host->mLookAtCamera;
    f32 x = lookAtCamera->mPos.x;
    f32 y = lookAtCamera->mPos.y;
    vector3.z = lookAtCamera->mPos.z;
    vector3.x = x;
    vector3.y = y;
    sead::LookAtCamera* lookAtCamera2 = host->mLookAtCamera;
    f32 x2 = lookAtCamera2->mAt.x;
    f32 y2 = lookAtCamera2->mAt.y;
    vector2.z = lookAtCamera2->mAt.z;
    vector2.x = x2;
    vector2.y = y2;
    f32 x6 = al::calcNerveJumpRate((al::IUseNerve*)host, 0x1E);
    sead::LookAtCamera* lookAtCamera3 = host->mLookAtCamera;
    f32 x7 = 1.0f - x6;
    vector.setMul(host->mStartLookAtCamera->mPos, x7);
    vector5 = vector;
    vector7.setMul(vector3, x6);
    vector6 = vector7;
    vector11.setAdd(vector5, vector6);
    lookAtCamera3->mPos = vector11;
    sead::LookAtCamera* lookAtCamera4 = host->mLookAtCamera;
    vector12.setMul(host->mStartLookAtCamera->mAt, x7);
    vector9 = vector12;
    vector4.setMul(vector2, x6);
    vector10 = vector4;
    vector8.setAdd(vector9, vector10);
    lookAtCamera4->mAt = vector8;
    if (al::isStep((al::IUseNerve*)host, 0x1E)) {
        if (!rp::isPlayerWearPropeller()) {
            al::setNerve((al::LiveActor*)host, &sPropellerCameraNrvWait);
            return;
        }
        al::setNerve((al::LiveActor*)host, &sPropellerCameraNrvStandBy);
    }
}
