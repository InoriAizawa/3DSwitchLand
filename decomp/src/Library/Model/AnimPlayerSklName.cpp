#include "Library/Model/AnimPlayerSklName.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/Area/SwitchOnAreaGroupUpdate.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Nw/ResAnimPtr.hpp"
#include "Library/Nw/TransformAnimEvaluator.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Raw.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

const char* al::AnimPlayerSkl::getPlayingAnimName(s32 index)
{
    nw::gfx::TransformAnimEvaluator* animObj = getAnimObj(index);
    nw::anim::ResAnim* resAnim = animObj->mResAnim;
    s32 nameOffset = field<s32>(resAnim, 0x8);
    return nameOffset != 0 ? (const char*)((u8*)resAnim + nameOffset + 0x8) : NULL;
}

al::Se* al::holdSeByNameWithPitchAndVolume(al::IUseAudioKeeper* user, const sead::SafeString& name, f32 pitch, f32 volume)
{
    al::Se* se = user->getAudioKeeper()->holdSeByName(name, NULL, 2);
    al::setSeVolume((al::SoundVolumeControl*)se, volume);
    al::setSePitch(se, pitch);
    return se;
}

f32 al::normalize(f32 value, f32 min, f32 max)
{
    f32 range = max - min;
    if (!(max - min > 0.0f)) range = -range;
    if (range < 0.001f) return value < min ? 0.0f : 1.0f;
    if (value < min) {
        value = min;
    } else if (value > max) {
        value = max;
    }
    return (value - min) / (max - min);
}

bool al::isInitializedMiiSystem()
{
    return alProjectInterface::getSystemKit()->isInitializedMiiSystem();
}
