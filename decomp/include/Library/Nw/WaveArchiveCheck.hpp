#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { namespace internal { class SoundArchiveLoader; } } }
namespace nw { namespace ut { class BinaryFileHeader; } }

namespace nw { namespace snd { namespace internal { bool isBankWaveArchiveLoaded(nw::ut::BinaryFileHeader* bankFile, nw::snd::SoundArchive* archive, nw::snd::internal::SoundArchiveLoader* loader); } } } // 002C1AD0
namespace nw { namespace snd { namespace internal { bool isWaveSoundWaveArchiveLoaded(nw::ut::BinaryFileHeader* waveSoundFile, s32 index, nw::snd::SoundArchive* archive, nw::snd::internal::SoundArchiveLoader* loader); } } } // 002C1BB4
