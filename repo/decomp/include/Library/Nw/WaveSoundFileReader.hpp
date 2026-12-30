#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class WaveSoundFileReader; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundNoteInfo; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundParam; } } }

// Reads a file of wave sounds (CWSD).
// 0x8 bytes, as far as is known
class nw::snd::internal::WaveSoundFileReader
{
public:
    WaveSoundFileReader(void* waveSoundFile); // 0022A14C
    bool readNoteInfo(nw::snd::internal::WaveSoundNoteInfo* outInfo, s32 index, s32 noteIndex); // 0022A090
    bool readWaveSoundParam(nw::snd::internal::WaveSoundParam* outParam, s32 index); // 0033FB94

    void* mFile; // 0
    void* mInfoBlockBody; // 4
};
