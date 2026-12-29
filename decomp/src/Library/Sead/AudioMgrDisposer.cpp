#include "Library/Sead/AudioMgrDisposer.hpp"

#include "Library/Sead/AudioMgr.hpp"
#include "Library/Sead/TickTime.hpp"
#include "Raw.hpp"
#include "Types.hpp"

sead::AudioMgrDisposer::~AudioMgrDisposer()
{
    if (this == sAudioMgrDisposer) {
        sAudioMgrDisposer = NULL;
        sead::AudioMgr* audioMgr = sAudioMgrInstance;
        vcall<void>(audioMgr, 0x0);
        sAudioMgrInstance = NULL;
    }
}
