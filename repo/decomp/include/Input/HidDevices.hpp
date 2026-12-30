#pragma once

#include "Library/Nn/GxLowCommand.hpp"
#include "Types.hpp"

struct S_001F3890_34;
struct S_001F479C;
struct S_001F5124;
struct S_001F5124_;
struct S_001F5124__;
struct S_001F5124___;
struct S_001F5124____;
struct S_001F5124_____;
namespace nn { namespace hid { class AccelerometerLifoRing; } }
namespace nn { namespace hid { class GyroscopeLowLifoRing; } }
namespace nn { namespace hid { class HidDevices; } }
namespace nn { namespace hid { class PadLifoRing; } }
namespace nn { namespace hid { class TouchPanelLifoRing; } }

// 0x4 bytes, as far as is known
struct S_001F5124
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001F5124_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001F5124__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001F5124___
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001F5124____
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001F5124_____
{
    s32 unk0; // 0
};

// 0x238 bytes, as far as is known
struct S_001F3890_34
{
    u8 unk0[0x238];
};

// 0x48 bytes, as far as is known
class nn::hid::HidDevices
{
public:
    ~HidDevices(); // 001F3A24
    s32 Initialize(const char* portName); // 001F3890

    s32 mPadEvent0; // 0
    nn::hid::PadLifoRing* mPad; // 4
    s32 mPadEvent1; // 8
    nn::hid::TouchPanelLifoRing* mTouchPanel; // C
    s32 mAccelerometerEvent; // 10
    nn::hid::AccelerometerLifoRing* mAccelerometer; // 14
    u8 unk18[0x4];
    s32 mGyroscopeEvent; // 1C
    nn::hid::GyroscopeLowLifoRing* mGyroscope; // 20
    s32 mDebugPadEvent; // 24
    void* mDebugPad; // 28
    nn::os::SharedMemoryBlock mSharedMemory; // 2C
};

// 0x3c bytes, as far as is known
struct S_001F479C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
};

namespace nn { namespace hid { void Initialize(); } } // 001F3AC4
namespace nn { namespace hid { s32 GetGyroscope(); } } // 001F3ADC
namespace nn { namespace hid { s32 GetAccelerometer(); } } // 001F47A0
namespace nn { namespace hid { namespace Ipc { s32 GetIPCHandles(s32* sharedMemory, s32* padEvent0, s32* padEvent1, s32* accelerometerEvent, s32* gyroscopeEvent, s32* debugPadEvent); } } } // 001F5124
namespace nn { namespace hid { namespace Ipc { s32 EnableGyroscopeLow(); } } } // 001F51A0
namespace nn { namespace hid { namespace Ipc { s32 DisableGyroscopeLow(); } } } // 001F51D0
namespace nn { namespace hid { namespace Ipc { s32 DisableAccelerometer(); } } } // 001F5230

extern s32 sGyroscopeReadyTickLow;
extern s32 sGyroscopeReadyTickHigh;
extern s32 sHidSession;
extern s32 data_00424FE0;
