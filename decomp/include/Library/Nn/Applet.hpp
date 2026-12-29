#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

struct S_00104194;
namespace al { class CommandListSection; }
namespace sead { class TaskHeapPolicy; }

// 0x4 bytes, as far as is known
struct S_00104194
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
class sead::TaskHeapPolicy
{
public:
    TaskHeapPolicy(); // 0010480C

    sead::Heap* mParent; // 0
    u32 mSize; // 4
    u32 mAdjustMargin; // 8
    bool mIsAdjusted; // C
    bool mIsBackward; // D
    bool mIsNotCreated; // E
    u8 unkF[0x1];
};

// A stretch of the bound command list: where it starts and how much was written since.
// 0x1c bytes, as far as is known
class al::CommandListSection
{
public:
    CommandListSection(); // 00103E6C
    void begin(s32 commandList); // 001E5A20
    void end(); // 00248CE4

    s32 mCommandList; // 0
    s32 mBufferStart; // 4
    s32 mBufferSize; // 8
    s32 mRequestStart; // C
    s32 mRequestNum; // 10
    s32 mBufferTop; // 14
    u8 unk18[0x4];
};

namespace nn { namespace fs { s32 Initialize(); } } // 00103E8C
namespace nn { namespace fs { s32 getRomRequiredMemorySize(s32 maxFile, s32 maxDirectory, bool usesCache); } } // 00103F14
namespace nn { namespace fs { s32 mountRom(s32 maxFile, s32 maxDirectory, void* buffer, u32 bufferSize, bool usesCache); } } // 001040D4
void abortWith(s32 code); // 00104154
namespace nn { namespace ndm { s32 overrideDefaultDaemons(u32 daemonMask); } } // 00104158
namespace nn { namespace srv { s32 receiveNotification(u32* notificationId); } } // 00104194
void constructWord(s32* word); // 001041D4
namespace nn { namespace applet { s32 getTransitionState(); } } // 001041E0
namespace nn { namespace applet { void setTransitionState(s32 state); } } // 001041F0
namespace nn { namespace applet { s32 handleMessage(); } } // 00104200
namespace nn { namespace applet { void setOrderedToClose(); } } // 001045F8
namespace nn { namespace applet { void setInactive(); } } // 0010460C
namespace nn { namespace applet { void notifyToWait(); } } // 00104620
namespace nn { namespace applet { void lockTransition(s32 transition, bool isExclusive); } } // 00104670
namespace nn { namespace applet { s32 restoreVramSystemArea(); } } // 001046A4
namespace nn { namespace applet { void setMessageCallback(void* callback, void* arg); } } // 001046C8
namespace nn { namespace applet { void cancelLibraryAppletImpl(); } } // 001046DC
namespace nn { namespace applet { s32 ipcSleepSystem(u32 timeLow, u32 timeHigh); } } // 001046EC
namespace nn { namespace applet { s32 ipcCloseApplication(void* parameter, u32 parameterSize, s32 handle); } } // 00104724
namespace nn { namespace applet { s32 ipcInquireNotification(s32 appletId, u8* notification); } } // 00104774
namespace nn { namespace applet { s32 ipcPrepareToCloseApplication(bool cancelsPreload); } } // 001047BC
namespace nn { namespace applet { void setActive(); } } // 001047F8

extern bool sIsCancelForApplicationEnd;
extern s32 data_003EF010;
