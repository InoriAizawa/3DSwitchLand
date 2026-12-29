#pragma once

#include "Raw.hpp"
#include "Types.hpp"

class HeadphoneFilter;
struct S_0016E1AC;
struct S_001D2388_18;
struct S_001D2388_20;
struct S_001D2410;
struct S_001D2410_;
struct S_00260350_;
struct S_00260350_1C;
struct S_00260350__0;
struct S_002603E8;
struct S_00260440;
struct S_00260440_0;
namespace al { class BgmLinePlayer; }
namespace al { class Se; }
namespace al { class SoundActionInfo; }
namespace al { class SoundListenerList; }
namespace nn { class Handle; }
namespace nn { namespace os { class SharedMemoryBlock; } }
namespace sead { class AudioPlayer; }

// 0xc bytes, as far as is known
struct S_00260440_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001D2410
{
    al::Se* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D2410_
{
    al::Se* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D2388_20
{
    S_0016E1AC* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D2388_18
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00260350_1C
{
    al::SoundActionInfo* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00260350_
{
    S_00260350__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00260350__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_002603E8
{
    s32 unk0; // 0
};

// Changes the sound of most players' groups while headphones are plugged in.
// 0x10 bytes, as far as is known
class HeadphoneFilter
{
public:
    HeadphoneFilter(); // 001784B8
    void init(sead::AudioPlayer* player); // 00178370
    void update(); // 0017848C
    void apply(bool isHeadphone); // 00178238

    sead::AudioPlayer* mAudioPlayer; // 0
    bool mIsHeadphone; // 4
    u8 unk5[0x3];
    bool* mIsFiltered; // 8
    s32 mPlayerNum; // C
};

// 0xc bytes, as far as is known
struct S_00260440
{
    S_00260440_0* unk0; // 0
    u8 unk4[0x4];
    al::BgmLinePlayer* unk8; // 8
};

namespace nn { namespace svc { s32 CloseHandle(nn::Handle a1); } } // 0010C56C
namespace al { s32 compareSoundPriority(S_001D2410* a, S_001D2410* b); } // 001D2410
namespace al { al::SoundListenerList* createSoundListeners(); } // 001E3FCC
namespace nn { namespace mic { s32 ResetBuffer(); } } // 001F57BC
namespace nn { namespace mic { s32 ipcUnmapSharedMemory(); } } // 001F5B30
namespace nn { namespace mic { s32 ipcIsSampling(bool* isSampling); } } // 001F5B60
namespace nn { namespace mic { s32 SetAmp(bool isOn); } } // 001F5BA0
namespace nn { namespace mic { s32 ipcSetPower(bool isOn); } } // 001F5BA4
s32 func_001F5BE0(); // 001F5BE0
namespace nn { namespace mic { s32 ipcStopSampling(); } } // 001F5BE4
namespace nn { namespace mic { s32 SetAmpGain(u8 gain); } } // 001F5D34
namespace nn { namespace mic { s32 Finalize(); } } // 001F5DB4
void stopBgm(s32 fadeFrames); // 00260424

extern u8 data_003A2A94[];
extern s32 sMicSession;
extern nn::os::SharedMemoryBlock sMicSharedMemory;
