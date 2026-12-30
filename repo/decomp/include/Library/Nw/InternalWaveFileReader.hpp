#pragma once


namespace nw { namespace snd { namespace internal { class WaveFileInfo; } } }
namespace nw { namespace snd { namespace internal { class WaveFileReader; } } }
namespace nw { namespace snd { namespace internal { class WaveInfo; } } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// 0x8 bytes, as far as is known
class nw::snd::internal::WaveFileReader
{
public:
    WaveFileReader(nw::ut::BinaryFileHeader* waveFile); // 002BFE98
    bool readWaveInfo(nw::snd::internal::WaveInfo* outInfo); // 0033EAA8

    nw::snd::internal::WaveFileInfo* mInfo; // 0
    void* mData; // 4
};
