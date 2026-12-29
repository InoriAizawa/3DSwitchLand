#include "Library/Math/TurnQuatDirectionH.hpp"

#include "Layout/MessageWindowStart.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Collision/SphereMoveCheck.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/RumbleCalculator.hpp"
#include "Library/Model/AnimEnd.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Math/Vector.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Types.hpp"

bool al::turnQuatToDirectionH(sead::Quatf* quat, const sead::Vector3f& dir, f32 degree)
{
    sead::Vector3f front;
    sead::Vector3f dirH;
    sead::Vector3f sideOffset2;
    sead::Vector3f up;
    sead::Vector3f sideOffset;
    sead::Vector3f side;
    s32 isEnd;
    f32 y = dir.y;
    f32 z = dir.z;
    dirH.x = dir.x;
    dirH.y = y;
    dirH.z = z;
    dirH.y = 0.0f;
    if (al::normalizeOrZero(&dirH)) {
        isEnd = 1;
    } else {
        al::rotateVecByQuat(&front, *quat, sead::Vector3f::ez);
        if (!(front.x * dirH.x + front.y * dirH.y + front.z * dirH.z >= 0.0f) && al::isParallelDirection(front, dirH, 0.01f)) {
            al::rotateVecByQuat(&side, *quat, sead::Vector3f::ex);
            sideOffset.setMul(side, 0.01f);
            sideOffset2 = sideOffset;
            dirH.setAdd(dirH, sideOffset2);
        }
        bool isReached = al::turnQuatVecToVec(quat, *quat, front, dirH, degree * 0.017453292f);
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        al::turnQuatUpToDir(quat, *quat, up, 0.2f);
        isEnd = isReached;
    }
    return isEnd;
}

s32 al::getSaveDataLastResult()
{
    return alProjectInterface::getSystemKit()->mSaveDataDirector->getLastResult();
}

s32 al::SaveDataDirector::getLastResult()
{
    if (!mIsInvalid) return mResult;
    return al::getInvalidResult();
}

bool al::tryGetScale(sead::Vector3f* scale, const al::ByamlIter& iter)
{
    f32 readScale[4];
    bool isRead = ((al::ByamlIter&)iter).isValid();
    if (isRead) {
        isRead = ((al::ByamlIter&)iter).tryGetFloatByKey((f32*)readScale, "scale_x");
        if (isRead) {
            isRead = ((al::ByamlIter&)iter).tryGetFloatByKey(&readScale[1], "scale_y");
            if (isRead) {
                isRead = ((al::ByamlIter&)iter).tryGetFloatByKey(&readScale[2], "scale_z");
                if (isRead) {
                    scale->x = readScale[0];
                    scale->y = readScale[1];
                    scale->z = readScale[2];
                    isRead = true;
                }
            }
        }
    }
    return isRead;
}
