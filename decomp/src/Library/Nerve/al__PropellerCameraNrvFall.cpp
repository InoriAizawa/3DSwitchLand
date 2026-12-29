#include "Library/Nerve/al__PropellerCameraNrvFall.hpp"

#include "Library/Camera/PropellerCamera.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::PropellerCameraNrvFall::execute(al::NerveKeeper* a1)
{
    sead::Vector3f pos;
    sead::Vector3f at;
    al::PropellerCamera* host = (al::PropellerCamera*)a1->mHost;
    sead::LookAtCamera* camera = host->mLookAtCamera;
    f32 posX = camera->mPos.x;
    f32 posY = camera->mPos.y;
    pos.z = camera->mPos.z;
    pos.x = posX;
    pos.y = posY;
    sead::LookAtCamera* camera2 = host->mLookAtCamera;
    f32 atX = camera2->mAt.x;
    f32 atY = camera2->mAt.y;
    at.z = camera2->mAt.z;
    at.x = atX;
    at.y = atY;
    host->calcLookAt(&pos, &at, 80.0f);
    sead::LookAtCamera* camera3 = host->mLookAtCamera;
    camera3->mPos = pos;
    sead::LookAtCamera* camera4 = host->mLookAtCamera;
    camera4->mAt = at;
}
