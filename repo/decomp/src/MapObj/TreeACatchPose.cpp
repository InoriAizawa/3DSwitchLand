#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "MapObj/TreeA.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Types.hpp"

void TreeA::calcCatchPose(const sead::Vector3f& trans, f32* height, f32* degree)
{
    sead::Vector3f cross;
    sead::Vector3f front;
    sead::Vector3f horizontalDir;
    sead::Vector3f up;
    sead::Vector3f toTrans;
    sead::Vector3f difference;
    up = sead::Vector3f::ey;
    al::calcUpDirByQuat(&up, this);
    difference.setSub(trans, al::getTrans(this));
    f32 x9 = difference.x;
    f32 y = difference.y;
    f32 z = difference.z;
    toTrans.x = x9;
    toTrans.y = y;
    toTrans.z = z;
    *height = up.x * x9 + up.y * y + up.z * z;
    al::verticalizeVec(&horizontalDir, up, toTrans);
    if (al::normalizeOrZero(&horizontalDir)) {
        *degree = 0.0f;
    } else {
        front = sead::Vector3f::ez;
        al::calcFrontDirByQuat(&front, this);
        f32 cosine = front.x * horizontalDir.x + front.y * horizontalDir.y + front.z * horizontalDir.z;
        crossProduct(&cross, &front, &horizontalDir);
        f32 z2 = cross.z;
        f32 x27 = cross.x;
        f32 y2 = cross.y;
        f32 angle = atan2F(__builtin_sqrtf(x27 * x27 + y2 * y2 + z2 * z2), cosine) * 57.295776f;
        *degree = angle;
        if (up.y * horizontalDir.x < 0.0f) *degree = 360.0f - angle;
    }
}
