#include "Library/Sound/SeHoldByName.hpp"

#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nw/Layout.hpp"
#include "Library/Rail/RailKeeperInitCamera.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/MapSoundCode.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeList.hpp"
#include "Library/Sound/SoundName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

al::Se* al::holdSeByName(al::IUseAudioKeeper* user, const sead::SafeString& name, s32 step)
{
    return user->getAudioKeeper()->holdSeByName(name, NULL, step);
}

al::Se* al::AudioKeeper::holdSeByName(const sead::SafeString& name, const char* emitterName, s32 holdFrames)
{
    s32 soundId;
    s32 firstSoundId = al::getSoundId(name);
    soundId = firstSoundId;
    al::SoundProperty* soundProperty = mActionHolder->tryFindSeProperty(firstSoundId);
    al::MapSoundCode* mapSoundCode = mMapSoundCode;
    if (mapSoundCode && mapSoundCode->tryConvertSeId(&soundId)) soundProperty = mActionHolder->tryFindSeProperty(soundId);
    al::Se* se = mSeList->tryFindPlayingSe(soundId);
    if (!se) return startSeCore(soundId, soundProperty, holdFrames, emitterName, 0);
    se->mHoldFrames = holdFrames;
    return se;
}

void al::showLayout(al::LayoutActor* layout)
{
    nw::lyt::Layout* nwLayout = al::getLayout(layout);
    al::showPaneRecursive(nwLayout->mRootPane);
}
