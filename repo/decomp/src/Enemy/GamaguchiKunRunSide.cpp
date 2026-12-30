#include "Enemy/GamaguchiKun.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Movement/WalkAndTurnToDirection.hpp"
#include "Library/Nerve/GamaguchiKunNrvRun.hpp"
#include "Library/Nerve/GamaguchiKunNrvRunSide.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Util/IsFallNextMove.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Types.hpp"

// Runs along a wall that is in the way before it goes on straight ahead.
void GamaguchiKun::exeRunSide()
{
    s32 b40[11];
    f32 gravityAccel;
    if (al::isFirstStep(this)) {
        if (!al::isEqualString(al::getPlayingSklAnimName(this, 0), "Run")) al::tryStartAction(this, "Run");
        sead::Vector3f* front = &al::getFront(this);
        sead::Vector3f* vector3f2 = &al::getGravity(this);
        f32 x21 = -vector3f2->y;
        f32 x22 = -vector3f2->z;
        field<f32>(b40, 0x0) = -vector3f2->x;
        field<f32>(b40, 0x4) = x21;
        field<f32>(b40, 0x8) = x22;
        al::makeQuatUpFront((sead::Quatf*)((s32)b40 + 0x18), *(sead::Vector3f*)b40, *front);
        al::calcSideDirByQuat((sead::Vector3f*)((s32)b40 + 0xC), *(sead::Quatf*)((s32)b40 + 0x18));
        f32 x31 = -field<f32>(b40, 0xC);
        f32 x32 = -field<f32>(b40, 0x10);
        mRunSideDir.z = -field<f32>(b40, 0x14);
        mRunSideDir.x = x31;
        mRunSideDir.y = x32;
    }
    al::isOnGround(this, 0);
    if (al::isOnGround(this, 0)) {
        gravityAccel = 0.5f;
    } else {
        gravityAccel = 6.0f;
    }
    al::walkAndTurnToDirection(this, al::getFrontPtr(this), mRunSideDir, true, 1.0f, gravityAccel, 0.87f, 5.0f);
    if (al::isFallNextMove(this, 120.0f, 150.0f, 200.0f)) {
        al::setNerve(this, &sGamaguchiKunNrvRunSide);
        return;
    }
    if (!al::isGreaterStep(this, 0x1E)) return;
    al::setNerve(this, &sGamaguchiKunNrvRun);
}
