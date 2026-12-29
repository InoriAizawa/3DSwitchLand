#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerBindEndParam.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/TreeAPlayerBinder.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

void TreeAPlayerBinder::endBindByJump(PlayerBindEndParam* param, bool isBack)
{
    sead::Vector3f backDir3;
    sead::Vector3f backDir2;
    sead::Vector3f frontOffset;
    sead::Vector3f jumpVelocity;
    sead::Vector3f newTrans;
    sead::Vector3f backDir;
    f32 dirZ;
    f32 dirX;
    f32 dirY;
    PlayerBindPuppet* puppet = mPuppet;
    if (!isBack) {
        sead::Vector3f* vector3f = &rp::getPuppetFront(puppet);
        dirZ = vector3f->z;
        dirX = vector3f->x;
        dirY = vector3f->y;
    } else {
        sead::Vector3f* vector3f2 = &rp::getPuppetFront(puppet);
        dirX = -vector3f2->x;
        dirY = -vector3f2->y;
        dirZ = -vector3f2->z;
    }
    jumpVelocity.x = dirX;
    jumpVelocity.z = dirZ;
    jumpVelocity.y = dirY + 3.0f;
    al::normalize(&jumpVelocity);
    jumpVelocity.setMul(jumpVelocity, 45.0f);
    rp::setPuppetVelocity(mPuppet, jumpVelocity);
    if (isBack) {
        sead::Vector3f* puppetFront = &rp::getPuppetFront(mPuppet);
        f32 x27 = -puppetFront->y;
        f32 x28 = -puppetFront->z;
        backDir.x = -puppetFront->x;
        backDir.y = x27;
        backDir.z = x28;
        rp::setPuppetFront(mPuppet, backDir);
    }
    sead::Vector3f* puppetTrans = &rp::getPuppetTrans(mPuppet);
    backDir2.setMul(rp::getPuppetFront(mPuppet), 0.0f);
    frontOffset = backDir2;
    backDir3.setAdd(*puppetTrans, frontOffset);
    newTrans = backDir3;
    rp::setPuppetTrans(mPuppet, newTrans);
    rp::endPuppetAndNull(&mPuppet, param);
}
