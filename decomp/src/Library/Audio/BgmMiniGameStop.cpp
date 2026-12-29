#include "Library/Audio/BgmMiniGameStop.hpp"

#include "Boss/Bunbun.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/SeVolumeDirector.hpp"
#include "Types.hpp"

void al::stopMiniGameBgm(s32 fadeFrames)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->stopMiniGameLine(fadeFrames);
}

bool Bunbun::isUseMiniGameBgm()
{
    return mBgmType == 2 ? 1 : 0;
}

const char* SeVolumeModifierHolder::changePreset(s32 index, const char* presetName, s32 frameNum)
{
    return mModifiers.unsafeAt(index)->changePreset(presetName, frameNum);
}
