#include "Boss/BunbunStateKouraAttackMsg.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunStateKouraAttack.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool BunbunStateKouraAttack::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f tailVelocity;
    sead::Vector3f vector2;
    sead::Vector3f trampleVelocity;
    sead::Vector3f vector;
    bool isAccepted;
    if (al::isMsgPlayerTrample(msg) && mTrampleInterval == 0) {
        sead::Vector3f* velocity = al::getVelocityPtr(mBunbun);
        velocity->setMul(*velocity, 0.9f);
        sead::Vector3f* velocityUp = al::getVelocityPtr(mBunbun);
        vector.setMul(sead::Vector3f::ey, 40.0f);
        trampleVelocity = vector;
        velocityUp->setAdd(*velocityUp, trampleVelocity);
        mTrampleInterval = 0xA;
    } else if (!rp::isMsgTrample7Or10(msg)) {
        if (al::isMsgPlayerTailAttack(msg) && mTailAttackInterval == 0) {
            sead::Vector3f* velocity2 = al::getVelocityPtr(mBunbun);
            velocity2->setMul(*velocity2, 0.9f);
            sead::Vector3f* velocityUp2 = al::getVelocityPtr(mBunbun);
            vector2.setMul(sead::Vector3f::ey, 40.0f);
            tailVelocity = vector2;
            velocityUp2->setAdd(*velocityUp2, tailVelocity);
            mTailAttackInterval = 8;
            al::startHitReaction(mBunbun, "\203\122\203\105\203\211\216\236\202\314\223\245\202\335\226\263\214\370" /* コウラ時の踏み無効 */, other, self);
        } else {
            if (!al::isMsgPlayerFireBallAttack(msg)) {
                isAccepted = al::isMsgPlayerBoomerangReflect(msg);
                if (!isAccepted) return isAccepted;
            }
            rp::startHitReactionAttackerByMsg(msg, self, other);
        }
        return true;
    }
    al::startHitReaction(mBunbun, "\203\122\203\105\203\211\216\236\202\314\223\245\202\335\226\263\214\370" /* コウラ時の踏み無効 */, other, self);
    isAccepted = true;
    return isAccepted;
}
