#include "Enemy/BombHeiTailGeneratorGenerate.hpp"

#include "Enemy/BombHeiTail.hpp"
#include "Enemy/BombHeiTailGenerator.hpp"
#include "Enemy/BombHeiTailTargetQueue.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Ceil.hpp"
#include "Library/Nerve/BombHeiTailGeneratorNrvGenerate.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"
#include "Types.hpp"

void BombHeiTailGenerator::exeGenerate()
{
    sead::Vector3f vector3;
    sead::Vector3f toTarget;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f* target;
    if (al::isFirstStep(this)) {
        al::LiveActor* bomb = mBombs->getDeadActor();
        if (bomb) {
            al::setTrans(bomb, al::getTrans(this));
            al::faceToDirection(bomb, al::getFront(this));
            sead::Vector3f* trans = &al::getTrans(this);
            vector.setMul(al::getGravity(this), 200.0f);
            vector2 = vector;
            vector3.setAdd(*trans, vector2);
            f32 targetX = vector3.x;
            f32 targetY = vector3.y;
            f32 targetZ = vector3.z;
            BombHeiTailTargetQueue* targets = mTargets;
            if (targets) {
                s32 count = targets->mCount;
                if (count > 0) {
                    s32 targetIndex = mTargetIndex;
                    if ((u32)count <= (u32)targetIndex) {
                        target = NULL;
                    } else {
                        s32 capacity = targets->mCapacity;
                        sead::Vector3f* buffer = targets->mBuffer;
                        s32 ringIndex = targetIndex + targets->mFirst;
                        if (capacity <= ringIndex) ringIndex -= capacity;
                        target = &buffer[ringIndex];
                    }
                    targetX = target->x;
                    targetY = target->y;
                    targetZ = target->z;
                    mTargetIndex = (mTargetIndex + 1) % mTargets->mCount;
                }
            }
            toTarget.x = targetX;
            toTarget.y = targetY;
            toTarget.z = targetZ;
            toTarget.setSub(toTarget, al::getTrans(this));
            f32 x29 = toTarget.x;
            f32 y2 = toTarget.y;
            f32 z2 = toTarget.z;
            f32 flyFrame = ceilF(__builtin_sqrtf(x29 * x29 + y2 * y2 + z2 * z2) / mLaunchSpeed);
            f32 x33 = (f32)mBombLifeTime;
            field<s32>(bomb, 0x70) = bits(mLaunchSpeed);
            field<s32>(bomb, 0x68) = toInt(x33 + flyFrame);
            ((BombHeiTail*)bomb)->launch(targetX, targetY, targetZ);
        }
    }
    if (!al::isGreaterEqualStep(this, mInterval)) return;
    al::setNerve(this, &sBombHeiTailGeneratorNrvGenerate);
}
