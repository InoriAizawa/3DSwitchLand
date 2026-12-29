#include "Library/LiveActor/ActorOnGroundStep.hpp"
#include "Library/LiveActor/ActorStateParabolicMove.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/ParabolicPath.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__ActorStateParabolicMoveNrvMove.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::ActorStateParabolicMove::ActorStateParabolicMove(al::LiveActor* actor, bool isUseVelocity)
{
    mActor = actor;
    void* path = operator new(0x30);
    if (path) new (path) al::ParabolicPath();
    mPath = (al::ParabolicPath*)path;
    f32 x7 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mMoveTime = 0;
    unk14.x = x7;
    unk14.y = y;
    unk14.z = z;
    mIsUseVelocity = isUseVelocity;
    initNerve(&sActorStateParabolicMoveNrvMove, 0);
}
