#pragma once

#include "Types.hpp"

enum SoundStartResult : u8
{
    cSoundStartResult_Success = 0,
    cSoundStartResult_LowPriority = 1,
    cSoundStartResult_InvalidSoundId = 3,
    cSoundStartResult_NoSequenceData = 5,
    cSoundStartResult_NoBankData = 6,
    cSoundStartResult_NoWaveSoundData = 7,
    cSoundStartResult_NoWaveArchiveData = 8,
    cSoundStartResult_CannotLoadData = 9,
    cSoundStartResult_NotAvailable = 11,
    cSoundStartResult_NotEnoughInstance = 13,
    cSoundStartResult_InvalidActorPlayer = 14,
    cSoundStartResult_LabelNotFound = 15,
    cSoundStartResult_ActorNotReady = 16,
    cSoundStartResult_Unknown = 255,
};
