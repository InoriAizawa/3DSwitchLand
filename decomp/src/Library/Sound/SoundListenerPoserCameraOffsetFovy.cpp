#include "Library/Sound/SoundListenerPoserCameraOffsetFovy.hpp"

#include "Library/Sound/SoundListenerPoserCamera.hpp"
#include "Library/Sound/SoundListenerPoserCameraOffset.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::SoundListenerPoserCameraOffsetFovy::calcPose(sead::Matrix34f* matrix, sead::Vector3f* center, al::SoundListenerTarget* target)
{
    f32 fovy = target->getCameraFovyDegree();
    if (fovy < 3.0f) {
        fovy = 3.0f;
    } else if (fovy > 45.0f) {
        fovy = 45.0f;
    }
    mOffset.z = (fovy - 45.0f) * -0.023809524f * -2300.0f;
    al::SoundListenerPoserCameraOffset::calcPose(matrix, center, target);
}

al::SoundListenerPoserCameraOffsetFovy::SoundListenerPoserCameraOffsetFovy(const sead::SafeString& name)
    : al::SoundListenerPoserCameraOffset(name, (sead::Vector3f){0.0f, 0.0f, 0.0f})
{
}
