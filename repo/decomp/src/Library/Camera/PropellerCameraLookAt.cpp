#include "Library/Camera/PropellerCameraLookAt.hpp"

#include "Layout/MessageWindowStart.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Area/AreaShapeTypes.hpp"
#include "Library/Camera/PropellerCamera.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementStringArg.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Stage/CourseType.hpp"
#include "System/GetPlayerActor.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool al::checkAreaObjArrowCollision(sead::Vector3f* outHitPos, al::AreaObj* areaObj, const sead::Vector3f& start, const sead::Vector3f& end)
{
    al::AreaShape* areaShape = areaObj->mAreaShape;
    return areaShape->checkArrowCollision(outHitPos, start, end);
}

bool al::tryGetStringArg(const char**out, const al::ByamlIter& iter, const char* key)
{
    const char* value;
    value = &sEmptyArg[0];
    bool isFound = ((al::ByamlIter&)iter).tryGetStringByKey(&value, key);
    if (isFound) {
        if (!al::isEqualString(&sHyphenArg[0], value)) {
            *out = value;
            isFound = true;
        } else {
            isFound = false;
        }
    }
    return isFound;
}

bool CourseId::isKoopaFortress()
{
    s32 isFortress;
    if (getCourseType() == cCourseType_KoopaFortress) {
        isFortress = 1;
    } else {
        isFortress = 0;
    }
    return isFortress;
}

bool CourseId::isKoopaCastle()
{
    CourseType courseType = getCourseType();
    if (courseType != cCourseType_KoopaCastle) courseType = cCourseType_Normal;
    return courseType;
}

bool rp::isPlayerWearPropeller()
{
    s32 b8;
    al::LiveActor* playerActor = getPlayerActor();
    s32 v = field<s32>(field<s32>(playerActor, 0x74), 0xAC);
    b8 = 0;
    return vcall<bool>(v, 0x0, (s32)&b8);
}

void al::PropellerCamera::calcLookAt(sead::Vector3f* pos, sead::Vector3f* at, f32 angleV)
{
    s32 vectors[17];
    ((sead::Vector3f*)((s32)vectors + 0x2C))->setSub(*pos, *at);
    copy<3>((void*)((s32)vectors + 0x14), (void*)((s32)vectors + 0x2C));
    copy<3>((void*)((s32)vectors + 32), (void*)&sead::Vector3f::ez);
    al::normalizeOrFront((sead::Vector3f*)((s32)vectors + 32), *(sead::Vector3f*)((s32)vectors + 0x14));
    copy<3>(vectors, (void*)&sead::Vector3f::ez);
    al::verticalizeVec((sead::Vector3f*)vectors, sead::Vector3f::ey, *(sead::Vector3f*)((s32)vectors + 0x14));
    f32 dot = field<f32>(vectors, 0x14) * field<f32>(vectors, 0x0) + field<f32>(vectors, 0x18) * field<f32>(vectors, 0x4) + field<f32>(vectors, 0x1C) * field<f32>(vectors, 0x8);
    crossProduct((sead::Vector3f*)((s32)vectors + 0x2C), (sead::Vector3f*)((s32)vectors + 0x14), (sead::Vector3f*)vectors);
    f32 crossX = field<f32>(vectors, 0x2C);
    f32 crossY = field<f32>(vectors, 0x30);
    f32 crossZ = field<f32>(vectors, 0x34);
    f32 restAngle = angleV - atan2F(__builtin_sqrtf(crossX * crossX + crossY * crossY + crossZ * crossZ), dot) * 57.295776f;
    if (restAngle < 0.0f) {
        restAngle = 0.0f;
    } else if (restAngle > angleV) {
        restAngle = angleV;
    }
    al::rotateVecToVec((sead::Vector3f*)((s32)vectors + 32), (sead::Vector3f*)((s32)vectors + 32), &sead::Vector3f::ey, restAngle);
    ((sead::Vector3f*)((s32)vectors + 0x2C))->setMul(*(sead::Vector3f*)((s32)vectors + 32), 750.0f);
    copy<3>((void*)((s32)vectors + 0x38), (void*)((s32)vectors + 0x2C));
    ((sead::Vector3f*)((s32)vectors + 0x2C))->setAdd(*(sead::Vector3f*)((s32)vectors + 0x38), *at);
    copy<3>(pos, (void*)((s32)vectors + 0x2C));
}

bool al::normalizeOrFront(sead::Vector3f* outVec, const sead::Vector3f& vec)
{
    outVec->x = vec.x;
    outVec->y = vec.y;
    outVec->z = vec.z;
    bool isZero = al::normalizeOrZero(outVec);
    if (isZero) {
        *outVec = *&sead::Vector3f::ez;
        isZero = true;
    }
    return isZero;
}

void al::tryGetChildTrans(sead::Vector3f* trans, const al::ActorInitInfo& info, s32 index)
{
    s32 iters[5];
    new (iters) al::ByamlIter();
    new ((void*)((s32)iters + 8)) al::ByamlIter();
    if (info.mPlacementInfo->tryGetIterByKey((al::ByamlIter*)((s32)iters + 8), "GenerateChildren")) ((al::ByamlIter*)((s32)iters + 8))->tryGetIterByIndex((al::ByamlIter*)iters, index);
    if (((al::ByamlIter*)iters)->isValid() && ((al::ByamlIter*)iters)->tryGetFloatByKey((f32*)((s32)iters + 8), "pos_x") && ((al::ByamlIter*)iters)->tryGetFloatByKey((f32*)((s32)iters + 0xC), "pos_y") && ((al::ByamlIter*)iters)->tryGetFloatByKey((f32*)((s32)iters + 16), "pos_z")) {
        trans->x = field<f32>(iters, 0x8);
        trans->y = field<f32>(iters, 0xC);
        trans->z = field<f32>(iters, 0x10);
    }
}

bool al::turnQuatFrontToDir(sead::Quatf* outQuat, const sead::Quatf& quat, const sead::Vector3f& dir, f32 maxRadian)
{
    sead::Vector3f front;
    al::rotateVecByQuat(&front, quat, sead::Vector3f::ez);
    return al::turnQuatVecToVec(outQuat, quat, front, dir, maxRadian);
}
