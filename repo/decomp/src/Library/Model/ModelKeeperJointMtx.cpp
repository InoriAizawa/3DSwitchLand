#include "Library/Model/ModelKeeperJointMtx.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Model/JointWorldMtx.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Sound/AudioSystemUtil.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundSystem.hpp"
#include "Types.hpp"

sead::Matrix34f* al::ModelKeeper::getJointMtxPtr(const char* jointName)
{
    s32 jointIndex = findJointIndex(jointName);
    al::ModelCtr* modelCtr = mModelCtr;
    if (jointIndex >= 0) return al::getJointWorldMtxPtr(modelCtr->mGfxModel, jointIndex);
    return modelCtr->getBaseMtxPtr();
}

al::SeadAudioPlayer* al::getSeadAudioPlayer()
{
    SoundSystem* soundSystem = al::getAudioSystem();
    return soundSystem->mAudioPlayer;
}
