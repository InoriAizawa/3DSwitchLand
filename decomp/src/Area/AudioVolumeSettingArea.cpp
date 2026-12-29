#include "Area/AudioVolumeSettingArea.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Types.hpp"

extern s32 data_003F1D44[];

void AudioVolumeSettingArea::init(const al::ByamlIter& placementInfo)
{
    s32 presetIndex;
    al::AreaObj::init(placementInfo);
    presetIndex = -1;
    al::tryGetArg0(&presetIndex, placementInfo);
    mPresetName = (const char*)data_003F1D44[presetIndex];
    al::tryGetArg1(&mStartFrames, placementInfo);
    al::tryGetArg2(&mEndFrames, placementInfo);
}

AudioVolumeSettingArea::AudioVolumeSettingArea(const char* name)
    : al::AreaObj(name)
{
    mPresetName = NULL;
    mStartFrames = 0;
    mEndFrames = 0;
    al::createSceneObj(cSceneObjId_AudioVolumeSettingAreaHolder);
}
