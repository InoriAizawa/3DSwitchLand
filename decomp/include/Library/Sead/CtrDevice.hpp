#pragma once

#include "Library/Nn/GyroscopeLowStatus.hpp"
#include "Library/Nn/GyroscopeStatus.hpp"
#include "Library/Sead/CtrController.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_001F491C;
struct S_001F4ACC;
struct S_00297690_;
struct S_00297690__;
struct S_00297690___;
struct S_00297828_;
struct S_00297828__;
struct S_00297828___;
struct S_002979B0_;
struct S_002979B0__;
struct S_002979B0___;
struct S_00297B40_;
struct S_00297B40__;
struct S_00297B40___;
namespace nn { namespace hid { class Accelerometer; } }
namespace nn { namespace hid { class AccelerometerLifoRing; } }
namespace nn { namespace hid { class AccelerometerReader; } }
namespace nn { namespace hid { class AccelerometerStatus; } }
namespace nn { namespace hid { class GyroscopeLowCalibrateParam; } }
namespace nn { namespace hid { class GyroscopeLowLifoRing; } }
namespace nn { namespace hid { class GyroscopeReader; } }
namespace nn { namespace hid { class HidDevices; } }
namespace nn { namespace hid { class Pad; } }
namespace nn { namespace hid { class PadLifoRing; } }
namespace nn { namespace hid { class PadStatus; } }
namespace nn { namespace hid { class TouchPanel; } }
namespace nn { namespace hid { class TouchPanelLifoRing; } }
namespace nn { namespace hid { class TouchPanelReader; } }
namespace nn { namespace hid { class TouchPanelStatus; } }
namespace sead { class ControllerMgr; }
namespace sead { class CtrDevice; }

// 0x8 bytes, as far as is known
struct S_00297828_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
class nn::hid::TouchPanelReader
{
public:
    bool ReadLatest(nn::hid::TouchPanelStatus* status); // 001F47AC

    nn::hid::TouchPanel* mTouchPanel; // 0
    s32 mIndex; // 4
    s32 mTick[2]; // 8
};

// 0x8 bytes, as far as is known
struct S_00297B40_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001F4ACC
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00297690_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00297690__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00297690___
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00297828__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00297828___
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002979B0_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002979B0___
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_002979B0__
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00297B40__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00297B40___
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
class nn::hid::TouchPanelStatus
{
public:
    u16 mX; // 0
    u16 mY; // 2
    u8 mIsTouched; // 4
    u8 unk5[0x3];
};

// 0x60 bytes, as far as is known
class nn::hid::TouchPanelLifoRing
{
public:
    void ReadData(nn::hid::TouchPanelStatus* statuses, s32 bufferNum, s32* readNum, s32* tick, s32* index); // 00297828

    s32 mTickLow; // 0
    s32 mTickHigh; // 4
    s32 mPreviousTickLow; // 8
    s32 mPreviousTickHigh; // C
    s32 mIndex; // 10
    u8 unk14[0xc];
    nn::hid::TouchPanelStatus mStatuses[8]; // 20
};

// 512 is one g.
// 0x6 bytes, as far as is known
class nn::hid::AccelerometerStatus
{
public:
    s16 mX; // 0
    s16 mY; // 2
    s16 mZ; // 4
};

// 0x50 bytes, as far as is known
class nn::hid::AccelerometerLifoRing
{
public:
    void ReadData(nn::hid::AccelerometerStatus* statuses, s32 bufferNum, s32* readNum, s32* tick, s32* index); // 00297B40

    s32 mTickLow; // 0
    s32 mTickHigh; // 4
    s32 mPreviousTickLow; // 8
    s32 mPreviousTickHigh; // C
    s32 mIndex; // 10
    u8 unk14[0xc];
    nn::hid::AccelerometerStatus mStatuses[8]; // 20
};

// The buttons: held, just pressed and just let go, as bits, and the Circle Pad.
// 0x10 bytes, as far as is known
class nn::hid::PadStatus
{
public:
    u32 mHold; // 0
    u32 mTrigger; // 4
    u32 mRelease; // 8
    s16 mStickX; // C
    s16 mStickY; // E
};

// In the shared memory of the system's hid module, which writes the newest status over the oldest. The ticks are those of the last two rounds' starts.
// 0xa8 bytes, as far as is known
class nn::hid::PadLifoRing
{
public:
    void ReadData(nn::hid::PadStatus* statuses, s32 bufferNum, s32* readNum, s32* tick, s32* index); // 00297690

    s32 mTickLow; // 0
    s32 mTickHigh; // 4
    s32 mPreviousTickLow; // 8
    s32 mPreviousTickHigh; // C
    s32 mIndex; // 10
    u8 unk14[0x14];
    nn::hid::PadStatus mStatuses[8]; // 28
};

// 0xe0 bytes, as far as is known
class nn::hid::GyroscopeLowLifoRing
{
public:
    void ReadData(nn::hid::GyroscopeLowStatus* statuses, s32 bufferNum, s32* readNum, s32* tick, s32* index); // 002979B0

    s32 mTickLow; // 0
    s32 mTickHigh; // 4
    s32 mPreviousTickLow; // 8
    s32 mPreviousTickHigh; // C
    s32 mIndex; // 10
    u8 unk14[0xc];
    nn::hid::GyroscopeLowStatus mStatuses[32]; // 20
};

// 0x4 bytes, as far as is known
struct S_001F491C
{
    f32 unk0; // 0
};

// The console's own buttons, touch screen and accelerometer, read once a frame. The gyroscope could be read, too, but nothing makes its reader.
// 0x1630 bytes
class sead::CtrDevice : public sead::ControlDevice
{
public:
    SEAD_RTTI_OVERRIDE(sead::CtrDevice, sead::ControlDevice);
    CtrDevice(sead::ControllerMgr* mgr); // 002DA604
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void calc(); // 002DA4FC v0C

    sead::ControllerMgr* mMgr; // 10
    u8 mPadReaderBuffer[56]; // 14
    u8 mTouchPanelReaderBuffer[16]; // 4C
    u8 mAccelerometerReaderBuffer[88]; // 5C
    u8 mGyroscopeReaderBuffer[5376]; // B4
    nn::hid::PadReader* mPadReader; // 15B4
    nn::hid::PadStatus mPadStatus; // 15B8
    nn::hid::TouchPanelReader* mTouchPanelReader; // 15C8
    nn::hid::TouchPanelStatus mTouchPanelStatus; // 15CC
    nn::hid::AccelerometerReader* mAccelerometerReader; // 15D4
    nn::hid::AccelerometerStatus mAccelerometerStatus; // 15D8
    u8 unk15DE[0x2];
    sead::Vector3f mAcceleration; // 15E0
    nn::hid::GyroscopeReader* mGyroscopeReader; // 15EC
    nn::hid::GyroscopeStatus mGyroscopeStatus; // 15F0
    u32 mReadFlags; // 162C
};

// 0x8 bytes, as far as is known
class nn::hid::Pad
{
public:
    s32 mEvent; // 0
    nn::hid::PadLifoRing* mRing; // 4
};

// 0x8 bytes, as far as is known
class nn::hid::TouchPanel
{
public:
    s32 mEvent; // 0
    nn::hid::TouchPanelLifoRing* mRing; // 4
};

// 0x8 bytes, as far as is known
class nn::hid::Accelerometer
{
public:
    s32 mEvent; // 0
    nn::hid::AccelerometerLifoRing* mRing; // 4
};

namespace nn { namespace hid { nn::hid::TouchPanel* GetTouchPanel(); } } // 001F3AE8
namespace nn { namespace hid { nn::hid::Pad* GetPad(); } } // 001F5118
namespace nn { namespace hid { namespace Ipc { s32 EnableAccelerometer(); } } } // 001F5200
namespace nn { namespace hid { namespace Ipc { s32 GetGyroscopeLowCalibrateParam(nn::hid::GyroscopeLowCalibrateParam* param); } } } // 001F5260
namespace nn { namespace hid { namespace Ipc { s32 GetGyroscopeLowRawToDpsCoefficient(f32* coefficient); } } } // 001F52A8
namespace nn { namespace hid { s32 filterAccelerometerAxis(s32 value, s32 previous, s32 play, s32 sensitivity); } } // 0023B67C
namespace nn { namespace math { void VEC3Transform(sead::Vector3f* out, sead::Matrix34f* mtx, sead::Vector3f* vec); } } // 0023B6C4
namespace nn { namespace hid { s32 ClampStickCross(s16* outX, s16* outY, s32 x, s32 y, s32 min, s32 max); } } // 00297238
namespace nn { namespace hid { s32 ClampStickCircle(s16* outX, s16* outY, s32 x, s32 y, s32 min, s32 max); } } // 0029733C
namespace nn { namespace hid { void ClampStickMinimum(s16* outX, s16* outY, s32 x, s32 y, s32 min, s32 max); } } // 0029741C
namespace nn { namespace hid { void replaceSelectWithStart(nn::hid::PadStatus* status); } } // 002975C0

extern nn::hid::HidDevices sHidDevices;
