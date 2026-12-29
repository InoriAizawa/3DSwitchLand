#include "Player/IUsePlayerGroundParts.hpp"

#include "Enemy/BombHei.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionMsgSender.hpp"
#include "Player/PlayerCollisionPartsMsgSender.hpp"
#include "Player/PlayerGroundFollower.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

bool PlayerCollisionMsgSender::sendToBackWall(u32 msg)
{
    PlayerCollisionHit playerCollisionHit;
    PlayerCollision* collision = mCollision;
    al::CollisionParts* collisionParts = (al::CollisionParts*)collision->isTouchBackWall();
    if (collisionParts) {
        playerCollisionHit.mNormal.x = 0.0f;
        playerCollisionHit.mNormal.y = 0.0f;
        playerCollisionHit.mNormal.z = 0.0f;
        playerCollisionHit.mFloorCode = 0;
        playerCollisionHit.mWallCode = 0;
        playerCollisionHit.mSoundCode = 0;
        playerCollisionHit.mCollisionParts = NULL;
        PlayerCollision* collision2 = mCollision;
        collision2->getBackWallHit(&playerCollisionHit);
        collisionParts = playerCollisionHit.mCollisionParts;
        if (collisionParts) {
            PlayerCollisionPartsMsgSender* partsMsgSender = mPartsMsgSender;
            collisionParts = (al::CollisionParts*)partsMsgSender->send(playerCollisionHit.mCollisionParts, msg);
        }
    }
    return (s32)collisionParts;
}

bool PlayerCollisionMsgSender::sendToLeftWall(u32 msg)
{
    PlayerCollisionHit playerCollisionHit;
    PlayerCollision* collision = mCollision;
    al::CollisionParts* collisionParts = (al::CollisionParts*)collision->isTouchLeftWall();
    if (collisionParts) {
        playerCollisionHit.mNormal.x = 0.0f;
        playerCollisionHit.mNormal.y = 0.0f;
        playerCollisionHit.mNormal.z = 0.0f;
        playerCollisionHit.mFloorCode = 0;
        playerCollisionHit.mWallCode = 0;
        playerCollisionHit.mSoundCode = 0;
        playerCollisionHit.mCollisionParts = NULL;
        PlayerCollision* collision2 = mCollision;
        collision2->getLeftWallHit(&playerCollisionHit);
        collisionParts = playerCollisionHit.mCollisionParts;
        if (collisionParts) {
            PlayerCollisionPartsMsgSender* partsMsgSender = mPartsMsgSender;
            collisionParts = (al::CollisionParts*)partsMsgSender->send(playerCollisionHit.mCollisionParts, msg);
        }
    }
    return (s32)collisionParts;
}

bool PlayerCollisionMsgSender::sendToRightWall(u32 msg)
{
    PlayerCollisionHit playerCollisionHit;
    PlayerCollision* collision = mCollision;
    al::CollisionParts* collisionParts = (al::CollisionParts*)collision->isTouchRightWall();
    if (collisionParts) {
        playerCollisionHit.mNormal.x = 0.0f;
        playerCollisionHit.mNormal.y = 0.0f;
        playerCollisionHit.mNormal.z = 0.0f;
        playerCollisionHit.mFloorCode = 0;
        playerCollisionHit.mWallCode = 0;
        playerCollisionHit.mSoundCode = 0;
        playerCollisionHit.mCollisionParts = NULL;
        PlayerCollision* collision2 = mCollision;
        collision2->getRightWallHit(&playerCollisionHit);
        collisionParts = playerCollisionHit.mCollisionParts;
        if (collisionParts) {
            PlayerCollisionPartsMsgSender* partsMsgSender = mPartsMsgSender;
            collisionParts = (al::CollisionParts*)partsMsgSender->send(playerCollisionHit.mCollisionParts, msg);
        }
    }
    return (s32)collisionParts;
}

bool PlayerCollisionMsgSender::sendToGroundParts(u32 msg)
{
    s32 ptrNum2;
    IUsePlayerGroundParts* touchedParts = mTouchedParts;
    sead::PtrArrayImpl* groundParts = touchedParts->getGroundParts();
    s32 ptrNum = groundParts->mPtrNum;
    s32 v = ptrNum;
    if (v != 0) {
        s32 v2 = 0;
        s32 v3 = v2;
        if (v > 0) {
            do {
                PlayerCollisionPartsMsgSender* partsMsgSender = mPartsMsgSender;
                bool v4 = partsMsgSender->send((u32)groundParts->mPtrNum > (u32)v3 ? (al::CollisionParts*)groundParts->mPtrs[v3] : NULL, msg);
                ptrNum2 = groundParts->mPtrNum;
                v2 = (v4 | v2) != 0 ? 1 : 0;
                v3++;
            } while (ptrNum2 > v3);
        }
        ptrNum = v2;
    }
    return ptrNum;
}

bool PlayerCollisionMsgSender::sendToFrontWallParts(u32 msg)
{
    s32 ptrNum2;
    IUsePlayerGroundParts* touchedParts = mTouchedParts;
    sead::PtrArrayImpl* frontWallParts = touchedParts->getFrontWallParts();
    s32 ptrNum = frontWallParts->mPtrNum;
    s32 v = ptrNum;
    if (v != 0) {
        s32 v2 = 0;
        s32 v3 = v2;
        if (v > 0) {
            do {
                PlayerCollisionPartsMsgSender* partsMsgSender = mPartsMsgSender;
                bool v4 = partsMsgSender->send((u32)frontWallParts->mPtrNum > (u32)v3 ? (al::CollisionParts*)frontWallParts->mPtrs[v3] : NULL, msg);
                ptrNum2 = frontWallParts->mPtrNum;
                v2 = (v4 | v2) != 0 ? 1 : 0;
                v3++;
            } while (ptrNum2 > v3);
        }
        ptrNum = v2;
    }
    return ptrNum;
}

bool PlayerCollisionMsgSender::sendToCeilingParts(u32 msg)
{
    s32 ptrNum2;
    IUsePlayerGroundParts* touchedParts = mTouchedParts;
    sead::PtrArrayImpl* ceilingParts = touchedParts->getCeilingParts();
    s32 ptrNum = ceilingParts->mPtrNum;
    s32 v = ptrNum;
    if (v != 0) {
        s32 v2 = 0;
        s32 v3 = v2;
        if (v > 0) {
            do {
                PlayerCollisionPartsMsgSender* partsMsgSender = mPartsMsgSender;
                bool v4 = partsMsgSender->send((u32)ceilingParts->mPtrNum > (u32)v3 ? (al::CollisionParts*)ceilingParts->mPtrs[v3] : NULL, msg);
                ptrNum2 = ceilingParts->mPtrNum;
                v2 = (v4 | v2) != 0 ? 1 : 0;
                v3++;
            } while (ptrNum2 > v3);
        }
        ptrNum = v2;
    }
    return ptrNum;
}

bool PlayerCollisionMsgSender::sendToWallParts(u32 msg)
{
    s32 ptrNum2;
    IUsePlayerGroundParts* touchedParts = mTouchedParts;
    sead::PtrArrayImpl* wallParts = touchedParts->getWallParts();
    s32 ptrNum = wallParts->mPtrNum;
    s32 v = ptrNum;
    if (v != 0) {
        s32 v2 = 0;
        s32 v3 = v2;
        if (v > 0) {
            do {
                PlayerCollisionPartsMsgSender* partsMsgSender = mPartsMsgSender;
                bool v4 = partsMsgSender->send((u32)wallParts->mPtrNum > (u32)v3 ? (al::CollisionParts*)wallParts->mPtrs[v3] : NULL, msg);
                ptrNum2 = wallParts->mPtrNum;
                v2 = (v4 | v2) != 0 ? 1 : 0;
                v3++;
            } while (ptrNum2 > v3);
        }
        ptrNum = v2;
    }
    return ptrNum;
}

PlayerCollisionMsgSender::PlayerCollisionMsgSender(PlayerCollision* collision, IUsePlayerGroundParts* touchedParts, PlayerCollisionPartsMsgSender* partsMsgSender)
{
    mCollision = collision;
    mTouchedParts = touchedParts;
    mPartsMsgSender = partsMsgSender;
}
