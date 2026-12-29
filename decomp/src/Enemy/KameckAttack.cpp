#include "Enemy/KameckAttack.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Enemy/Kameck.hpp"
#include "Enemy/MagicBall.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KameckNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerVelocityGet.hpp"
#include "Types.hpp"

void Kameck::exeAttack()
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f wandDir;
    sead::Vector3f targetDir;
    sead::Vector3f vector;
    sead::Vector3f shootDir;
    sead::Vector3f ballPos;
    if (al::isFirstStep(this)) al::tryStartAction(this, "Attack");
    if (al::isLessEqualStep(this, 0)) rp::turnToTargetDegree(this, rp::getPlayerPos(), 10.0f);
    if (al::isStep(this, 0)) {
        sead::Vector3f* vector3f = &rp::getPlayerPos();
        mAttackTarget.x = vector3f->x;
        mAttackTarget.y = vector3f->y;
        mAttackTarget.z = vector3f->z;
    }
    if (al::isStep(this, 7)) {
        s32 magicBallNum = mMagicBalls.mPtrNum;
        if (magicBallNum > 0) {
            if (magicBallNum != 0) {
            }
            if (mMagicBalls.mPtrNum != 0) {
                MagicBall* magicBall = *mMagicBalls.ptrs();
                if (magicBall) {
                    sead::Matrix34f* matrix34f = al::getJointMtxPtr(this, "Wand");
                    wandDir.x = matrix34f->m[0][0];
                    wandDir.y = matrix34f->m[1][0];
                    wandDir.z = matrix34f->m[2][0];
                    transformVector(&ballPos, matrix34f, &sKameckMagicBallOffset);
                    vector.setMul(*rp::getPlayerVelocity(), 0.0f);
                    vector3 = vector;
                    vector4.setAdd(mAttackTarget, vector3);
                    vector2 = vector4;
                    vector5.setAdd(vector2, sKameckTargetOffset);
                    targetDir = vector5;
                    targetDir.setSub(targetDir, ballPos);
                    if (!al::normalizeOrZero(&targetDir)) {
                        al::rotateVecToVec(&shootDir, &wandDir, &targetDir, 30.0f);
                    } else {
                        shootDir = wandDir;
                    }
                    magicBall->shoot(ballPos, shootDir);
                }
            }
        }
    }
    if (!al::isActionEnd(this)) return;
    al::setNerve(this, &sKameckNrvWait);
}
