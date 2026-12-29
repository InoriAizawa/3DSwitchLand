#include "Player/PlayerActionConditionWallSlide.hpp"

#include "Layout/PaneMovementSound.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerArrowChecker.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerGroundFollower.hpp"
#include "Player/PlayerGroundHeightChecker.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerWallTouchInfo.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003B15E8[];

bool rp::checkPlayerWallInDir(PlayerProperty* property, PlayerArrowChecker* arrowChecker, const sead::Vector3f& dir)
{
    sead::Vector3f wallCheckVec;
    sead::Vector3f checkVec;
    s32 dirFilter[1];
    PlayerConst* playerConst = rp::getPlayerConst();
    wallCheckVec.setMul(dir, playerConst->getWallCheckLength());
    checkVec = wallCheckVec;
    field<s32>(dirFilter, 0x0) = (s32)data_003B15E8;
    return rp::checkPlayerWallWholeBody(property, arrowChecker, checkVec, (PlayerWallDirFilter*)dirFilter);
}

bool PlayerActionConditionWallSlide::isMet()
{
    s32 b58[17];
    bool isWall;
    s32 y;
    PlayerProperty* property = mProperty;
    if (!(property->mUpVec.x * property->mVelocity.x + property->mUpVec.y * property->mVelocity.y + property->mUpVec.z * property->mVelocity.z > 0.0f)) {
        IUsePlayerFrontWall* frontWall = mFrontWall;
        isWall = frontWall->isExistFrontWall();
        if (!isWall) return isWall;
        IUsePlayerFrontWall* frontWall2 = mFrontWall;
        sead::Vector3f* frontWallNormal = &frontWall2->getFrontWallNormal();
        s32 x5 = bits(frontWallNormal->x);
        y = bits(frontWallNormal->y);
        field<s32>(b58, 0x20) = bits(frontWallNormal->z);
        field<s32>(b58, 0x18) = x5;
        field<s32>(b58, 0x1C) = y;
        al::verticalizeVec((sead::Vector3f*)((s32)b58 + 0x18), mProperty->mUpVec, *(sead::Vector3f*)((s32)b58 + 0x18));
        if (!al::normalizeOrZero((sead::Vector3f*)((s32)b58 + 0x18))) {
            f32 x14 = -field<f32>(b58, 0x1C);
            f32 x15 = -field<f32>(b58, 0x20);
            field<f32>(b58, 0x34) = -field<f32>(b58, 0x18);
            field<f32>(b58, 0x38) = x14;
            field<f32>(b58, 0x3C) = x15;
            isWall = rp::checkPlayerWallInDir(mProperty, mArrowChecker, *(sead::Vector3f*)((s32)b58 + 0x34));
            if (!isWall) return isWall;
            PlayerWallTouchInfo* wallTouchInfo = mWallTouchInfo;
            if (wallTouchInfo->isTouched()) {
                PlayerWallTouchInfo* wallTouchInfo2 = mWallTouchInfo;
                PlayerProperty* property2 = mProperty;
                ((sead::Vector3f*)((s32)b58 + 0x28))->setSub(property2->mPosition, wallTouchInfo2->getFirstPosition());
                copy<3>(b58, (void*)((s32)b58 + 0x28));
                al::verticalizeVec((sead::Vector3f*)((s32)b58 + 0xC), mProperty->mOppositeGravity, *(sead::Vector3f*)b58);
                f32 x32 = field<f32>(b58, 0xC);
                f32 x33 = field<f32>(b58, 0x10);
                f32 x34 = field<f32>(b58, 0x14);
                f32 distanceRate = (1000.0f - __builtin_sqrtf(x32 * x32 + x33 * x33 + x34 * x34)) * 0.002f;
                if (distanceRate < -1.0f) {
                    distanceRate = -1.0f;
                } else if (distanceRate > 1.0f) {
                    distanceRate = 1.0f;
                }
                IUsePlayerFrontWall* frontWall3 = mFrontWall;
                sead::Vector3f* vector3f = &frontWall3->getFrontWallNormal();
                PlayerWallTouchInfo* wallTouchInfo3 = mWallTouchInfo;
                sead::Vector3f* wallNormal = &wallTouchInfo3->getWallNormal();
                sead::Vector3f* vector3f2 = &mProperty->mOppositeGravity;
                f32 heightDiff = vector3f2->x * field<f32>(b58, 0x0) + vector3f2->y * field<f32>(b58, 0x4) + vector3f2->z * field<f32>(b58, 0x8);
                if (vector3f->x * wallNormal->x + vector3f->y * wallNormal->y + vector3f->z * wallNormal->z <= 0.8660254f) {
                    if (heightDiff > distanceRate * 1500.0f) goto LA4;
                } else if (heightDiff > (distanceRate - 1.0f) * 1500.0f * 0.5f) {
                    goto LA4;
                }
            }
            PlayerGroundHeightChecker* groundHeightChecker = mGroundHeightChecker;
            if (groundHeightChecker->isExistGround()) {
                PlayerConst* playerConst = rp::getPlayerConst();
                PlayerGroundHeightChecker* groundHeightChecker2 = mGroundHeightChecker;
                f32 x41 = groundHeightChecker2->getHeight();
                if (playerConst->getWallSlideGroundHeightMin() > x41) goto LA4;
            }
            return true;
        }
    }
LA4:;
    isWall = false;
    return isWall;
}

PlayerActionConditionWallSlide::PlayerActionConditionWallSlide(IUsePlayerFrontWall* frontWall, PlayerProperty* property, PlayerArrowChecker* arrowChecker, PlayerWallTouchInfo* wallTouchInfo, PlayerGroundHeightChecker* groundHeightChecker)
{
    mFrontWall = frontWall;
    mProperty = property;
    mArrowChecker = arrowChecker;
    mWallTouchInfo = wallTouchInfo;
    mGroundHeightChecker = groundHeightChecker;
}
