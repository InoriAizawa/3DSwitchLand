#include "Library/Sound/BgmTrackCtrlMute.hpp"

#include "Library/Audio/BgmPlayParamList.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFGSVTypes.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nw/StreamSound.hpp"
#include "Library/Nw/StreamSoundHandle.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::BgmTrackCtrl::setTrackMute(s32 trackIndex, bool isMute, s32 fadeFrames)
{
    s32 handle[1];
    field<s32>(handle, 0x0) = fadeFrames;
    new (handle) nw::snd::StreamSoundHandle(mSoundHandle);
    nw::snd::internal::StreamSound* streamSound = (nw::snd::internal::StreamSound*)field<s32>(handle, 0x0);
    if (streamSound) streamSound->setTrackVolume(lsl(1, trackIndex), fadeFrames, isMute ? 0.0f : 1.0f);
    ((nw::snd::StreamSoundHandle*)handle)->detachSound();
}

al::LiveActor* al::initActorPoseTFGSV(al::LiveActor* actor)
{
    al::ActorPoseKeeperTFGSV* poseKeeper = new al::ActorPoseKeeperTFGSV();
    actor->initPoseKeeper((al::ActorPoseKeeperBase*)poseKeeper);
    return actor;
}
