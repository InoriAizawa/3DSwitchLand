#include "Library/Sound/SoundListenerPoserCameraOffset.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sound/SoundListenerPoser.hpp"
#include "Library/Sound/SoundListenerPoserCamera.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::SoundListenerPoserCameraOffset::calcPose(sead::Matrix34f* matrix, sead::Vector3f* center, al::SoundListenerTarget* target)
{
    sead::Vector3f centerPos;
    sead::Vector3f sideDir;
    sead::Vector3f upDir;
    sead::Vector3f backDir;
    sead::Vector3f sideUpPos;
    sead::Vector3f sumSideUp;
    sead::Matrix34f* viewMtx = target->getCameraViewMtx();
    f32 sideY = viewMtx->m[0][1];
    f32 sideZ = viewMtx->m[0][2];
    sideDir.x = viewMtx->m[0][0];
    sideDir.y = sideY;
    sideDir.z = sideZ;
    f32 upY = viewMtx->m[1][1];
    f32 upZ = viewMtx->m[1][2];
    upDir.x = viewMtx->m[1][0];
    upDir.y = upY;
    upDir.z = upZ;
    f32 backY = viewMtx->m[2][1];
    f32 backZ = viewMtx->m[2][2];
    backDir.x = viewMtx->m[2][0];
    backDir.y = backY;
    backDir.z = backZ;
    sead::Vector3f* cameraPos = &target->getCameraPos();
    f32 distanceSide = sideDir.x * cameraPos->x + sideDir.y * cameraPos->y + sideDir.z * cameraPos->z + mOffset.x;
    sead::Vector3f* cameraPos2_ = &target->getCameraPos();
    f32 distanceUp = upDir.x * cameraPos2_->x + upDir.y * cameraPos2_->y + upDir.z * cameraPos2_->z + mOffset.y;
    sead::Vector3f* cameraPos3_ = &target->getCameraPos();
    f32 distanceBack = backDir.x * cameraPos3_->x + backDir.y * cameraPos3_->y + backDir.z * cameraPos3_->z + mOffset.z;
    sideDir.setMul(sideDir, distanceSide);
    upDir.setMul(upDir, distanceUp);
    backDir.setMul(backDir, distanceBack);
    sumSideUp.setAdd(sideDir, upDir);
    sideUpPos = sumSideUp;
    centerPos.setAdd(sideUpPos, backDir);
    *center = centerPos;
    copyMatrix(matrix, viewMtx);
    matrix->m[0][3] = -distanceSide;
    matrix->m[1][3] = -distanceUp;
    matrix->m[2][3] = -distanceBack;
}

al::SoundListenerPoserCameraOffset::SoundListenerPoserCameraOffset(const sead::SafeString& name, const sead::Vector3f& offset)
    : al::SoundListenerPoser(name)
{
    mOffset = offset;
}
