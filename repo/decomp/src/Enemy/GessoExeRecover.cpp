#include "Enemy/Gesso.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/GessoNrvChase.hpp"
#include "Library/Nerve/GessoNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void Gesso::exeRecover()
{
    sead::Vector3f homeDir;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f homeVelocity;
    sead::Vector3f vector3;
    sead::Vector3f upOffset;
    sead::Vector3f floorPos;
    sead::Vector3f arrowStart;
    sead::Vector3f floorArrow;
    sead::Vector3f down;
    sead::Vector3f gravityUp;
    sead::Vector3f upVelocity;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 z;
    sead::Vector3f* gravity;
    f32 x54;
    f32 x55;
    f32 homeX;
    f32 homeY;
    f32 homeZ;
    f32 y4;
    f32 z3;
    if (al::isFirstStep(this) && !al::isSklAnimPlaying(this, "Recover", 0)) al::tryStartAction(this, "Recover");
    updateVelocity();
    f32 x17 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    floorPos.z = sead::Vector3f::zero.z;
    floorPos.x = x17;
    floorPos.y = y;
    f32 x18 = -mUp.x;
    f32 x19 = -mUp.y;
    down.z = -mUp.z;
    down.x = x18;
    down.y = x19;
    vector3.setMul(down, 110.0f);
    f32 y2 = vector3.y;
    z = vector3.z;
    floorArrow.x = vector3.x;
    floorArrow.y = y2;
    floorArrow.z = z;
    sead::Vector3f* trans = &al::getTrans(this);
    vector4.setMul(mUp, 100.0f);
    upOffset = vector4;
    vector5.setSub(*trans, upOffset);
    f32 y3 = vector5.y;
    f32 z2 = vector5.z;
    arrowStart.x = vector5.x;
    arrowStart.y = y3;
    arrowStart.z = z2;
    s32 isFloor = al::getFirstPolyOnArrow(&floorPos, NULL, arrowStart, floorArrow, NULL, NULL);
    s32 step = al::getNerveStep(this);
    s32 v11 = (s32)((join(0, step) + (s64)(s32)(s32)0x92492493 * step) >> 32);
    s32 v12 = (v11 >> 3) - (v11 >> 0x1F);
    if (step + (v12 - (v12 << 3) << 1) != 8) {
        sead::Vector3f* vector3f2 = &al::getTrans(this);
        if (vector3f2->y - floorPos.y >= 105.0f) goto LAC;
    }
    al::calcUpDirByQuat(&mUp, al::getQuat(this));
    y4 = mInitTrans.y;
    z3 = mInitTrans.z;
    homeDir.x = mInitTrans.x;
    homeDir.y = y4;
    homeDir.z = z3;
    homeDir.setSub(homeDir, al::getTrans(this));
    gravity = &al::getGravity(this);
    x54 = -gravity->y;
    x55 = -gravity->z;
    gravityUp.x = -gravity->x;
    gravityUp.y = x54;
    gravityUp.z = x55;
    al::verticalizeVec(&homeDir, gravityUp, homeDir);
    homeX = homeDir.x;
    homeY = homeDir.y;
    homeZ = homeDir.z;
    if (!al::normalizeOrZero(&homeDir)) {
        if (isFloor == 0 && !al::isOnGround(this, 0)) {
            sead::Vector3f* vector3f4 = &al::getTrans(this);
            if (!(vector3f4->y < mInitTrans.y + -100.0f)) goto LAC;
        }
        vector2.setMul(mUp, 10.0f);
        upVelocity = vector2;
        al::addVelocity(this, upVelocity);
        if (__builtin_sqrtf(homeX * homeX + homeY * homeY + homeZ * homeZ) > 5.0f) {
            vector.setMul(homeDir, 5.0f);
            homeVelocity = vector;
            al::addVelocity(this, homeVelocity);
        }
    }
LAC:;
    sead::Vector3f* vector3f5 = &al::getTrans(this);
    f32 heightDistance = vector3f5->y - (mInitTrans.y + -100.0f);
    if (!(heightDistance > 0.0f)) heightDistance = -heightDistance;
    if (heightDistance >= 200.0f) {
        if (al::isGreaterStep(this, 0x1E) && isPlayerInAttackRange()) {
            al::validateClipping(this);
            al::setNerve(this, &sGessoNrvChase);
        }
    } else {
        al::validateClipping(this);
        al::setNerve(this, &sGessoNrvWait);
    }
}
