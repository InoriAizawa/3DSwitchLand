#pragma once

#include "Library/Crt/Printf.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Types.hpp"

namespace nn { namespace applet { class DisplayCaptureInfo; } }
namespace nn { namespace gxlow { class InterruptReceiver; } }

// Waits on a thread of its own for the graphics chip's interrupts and calls their handlers.
// 0x78 bytes, as far as is known
class nn::gxlow::InterruptReceiver
{
public:
    ~InterruptReceiver(); // 002960A0
    void waitInterrupt(); // 00109880
    static nn::gxlow::InterruptReceiver* getInstance(); // 00289458
    void run(); // 0010AB3C

    nn::os::CriticalSection mLock; // 0
    u8 unkC[0x4];
    void* mHandlers[7]; // 10
    s32 mEvent; // 2C
    s32 mQueueEvent; // 30
    s32 mQueueAddress; // 34
    nn::os::SharedMemoryBlock mSharedMemory; // 38
    u8 unk54[0x4];
    nn::gxlow::CommandQueue mCommandQueue; // 58
    s32 mFrameBufferInfos[2]; // 5C
    u8 unk64[0x4];
    nn::os::LightEvent mInterruptEvent; // 68
    nn::os::Thread mThread; // 6C
    u8 mThreadIndex; // 74
    bool mIsFirstInitialization; // 75
    u8 mWaitState; // 76
    bool mIsEnding; // 77
};

namespace nn { namespace gxlow { void getDisplayCaptureInfo(nn::applet::DisplayCaptureInfo* info); } } // 0029611C
namespace nn { namespace gxlow { s32 ipcFlushDataCache(s32* session, s32 process, void* address, s32 size); } } // 00296190
namespace nn { namespace gxlow { s32 ipcSaveVramSystemArea(s32* session); } } // 002961C8
namespace nn { namespace gxlow { s32 ipcSetLcdForceBlack(s32* session, bool isForceBlack); } } // 002961F0
