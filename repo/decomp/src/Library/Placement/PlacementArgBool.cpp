#include "Library/Placement/PlacementArgBool.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool al::tryGetArg1(bool* arg, const al::ActorInitInfo& info)
{
    return al::tryGetArgBool(arg, *info.mPlacementInfo, "Arg1");
}

al::Se* al::startSeByNameWithVolume(al::IUseAudioKeeper* user, const sead::SafeString& soundName, f32 volume)
{
    al::Se* se = user->getAudioKeeper()->startSeByName(soundName, 0);
    al::setSeVolume((al::SoundVolumeControl*)se, volume);
    return se;
}
