#include "Enemy/Gesso.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/GessoNrvChase.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void Gesso::exeWait()
{
    sead::Vector3f upVelocity;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f upOffset;
    sead::Vector3f floorPos;
    sead::Vector3f arrowStart;
    sead::Vector3f floorArrow;
    sead::Vector3f down;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (al::isFirstStep(this) && !al::isSklAnimPlaying(this, "Wait", 0)) al::tryStartAction(this, "Wait");
    floorPos = *&sead::Vector3f::zero;
    f32 x13 = -mUp.z;
    f32 x14 = -mUp.y;
    down.x = -mUp.x;
    down.y = x14;
    down.z = x13;
    vector2.setMul(down, 110.0f);
    floorArrow = vector2;
    sead::Vector3f* trans = &al::getTrans(this);
    vector3.setMul(mUp, 100.0f);
    upOffset = vector3;
    vector4.setSub(*trans, upOffset);
    arrowStart = vector4;
    s32 isFloor = al::getFirstPolyOnArrow(&floorPos, NULL, arrowStart, floorArrow, NULL, NULL);
    s32 step = al::getNerveStep(this);
    s32 v9 = (s32)((join(0, step) + (s64)(s32)(s32)0x8D3DCB09 * step) >> 32);
    if (((v9 >> 4) - (v9 >> 0x1F)) * (-0x1D) + step != 0) {
        sead::Vector3f* vector3f2 = &al::getTrans(this);
        if (vector3f2->y - floorPos.y >= 105.0f) goto L72;
    }
    al::calcUpDirByQuat(&mUp, al::getQuat(this));
    if (isFloor == 0 && !al::isOnGround(this, 0)) {
        sead::Vector3f* vector3f3 = &al::getTrans(this);
        if (!(vector3f3->y < mInitTrans.y + -10.0f)) goto L72;
    }
    vector.setMul(mUp, 30.0f);
    upVelocity = vector;
    al::addVelocity(this, upVelocity);
L72:;
    updateVelocity();
    if (al::isGreaterStep(this, 0x1E) && isPlayerInAttackRange()) al::setNerve(this, &sGessoNrvChase);
}
