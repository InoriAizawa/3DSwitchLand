#include "Library/Sound/SoundListenerPoserCamera.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sound/SoundListenerPoser.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

void al::SoundListenerPoserCamera::calcPose(sead::Matrix34f* matrix, sead::Vector3f* center, al::SoundListenerTarget* target)
{
    copyMatrix(matrix, target->getCameraViewMtx());
    sead::Vector3f* cameraPos = &target->getCameraPos();
    center->x = cameraPos->x;
    center->y = cameraPos->y;
    center->z = cameraPos->z;
}

al::SoundListenerPoserCamera::SoundListenerPoserCamera(const sead::SafeString& name)
    : al::SoundListenerPoser(name)
{

}
