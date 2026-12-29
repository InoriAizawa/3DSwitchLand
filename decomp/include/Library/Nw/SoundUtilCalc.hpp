#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundArchivePlayer; } }
namespace nw { namespace snd { namespace internal { class PlayerHeapDataManager; } } }

namespace nw { namespace snd { namespace internal { namespace Util { s32 calcLowPassFreq(f32 scale); } } } } // 002C16E0
namespace nw { namespace snd { namespace internal { namespace Util { void* getWaveFileOfPlayerHeap(u32 waveArchiveId, s32 waveIndex, nw::snd::SoundArchive* archive, nw::snd::internal::PlayerHeapDataManager* playerHeapDataManager); } } } } // 002C1778
namespace nw { namespace snd { namespace internal { namespace Util { void* getWaveFile(u32 waveArchiveId, s32 waveIndex, nw::snd::SoundArchive* archive, nw::snd::SoundArchivePlayer* player); } } } } // 002C17F8
namespace nw { namespace snd { namespace internal { namespace Util { f32 calcPitchRatio(s32 pitch); } } } } // 002C1878
namespace nw { namespace snd { namespace internal { namespace Util { f32 calcVolumeRatio(f32 decibels); } } } } // 002C19BC
