#include "Boss/KoopaMovePointSearch.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/KoopaDoorLastNrvEnd.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/KoopaDoorLast.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void KoopaDoorLast::exeEnter()
{
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f newTrans;
    sead::Vector3f targetDir;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f targetTrans;
    sead::Vector3f front;
    sead::Vector3f toTarget;
    sead::Vector3f doorFront;
    sead::Vector3f vector;
    sead::Vector3f* vector3f = &rp::getPuppetFront(mPuppet);
    f32 x5 = vector3f->x;
    f32 y = vector3f->y;
    front.z = vector3f->z;
    front.x = x5;
    front.y = y;
    al::calcFrontDir(&doorFront, this);
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    vector.setMul(doorFront, 2000.0f);
    vector2 = vector;
    vector3.setSub(*vector3f2, vector2);
    targetTrans = vector3;
    vector5.setSub(targetTrans, rp::getPuppetTrans(mPuppet));
    toTarget = vector5;
    al::normalize(&targetDir, toTarget);
    al::turnVecToVecCos(&front, front, targetDir, sead::Vector3f::ey, 0.13962634f, 0.02f);
    rp::setPuppetFront(mPuppet, front);
    sead::Vector3f* vector3f3 = &rp::getPuppetTrans(mPuppet);
    vector6.setMul(front, 14.5f);
    vector4 = vector6;
    vector7.setAdd(*vector3f3, vector4);
    newTrans = vector7;
    rp::setPuppetTrans(mPuppet, newTrans);
    if (al::isGreaterEqualStep(this, 0x1E)) al::setNerve(this, &sKoopaDoorLastNrvEnd);
}
