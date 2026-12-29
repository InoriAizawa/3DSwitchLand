#pragma once

#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Nw/DriverCommand/DriverCommandId.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class DriverCommand; } } }
namespace nw { namespace snd { namespace internal { class Task; } } }
namespace nw { namespace snd { namespace internal { class TaskManager; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class BasicSoundPlayer; } } } }

// Tasks in three lists by priority, which a thread of their own works through.
// 0xec bytes, as far as is known
class nw::snd::internal::TaskManager
{
public:
    ~TaskManager(); // 002BEC4C
    void initialize(); // 0010A230
    void finalize(); // 0022A744
    static nw::snd::internal::TaskManager* getInstance(); // 0022B480
    void cancelWait(); // 003925D0
    nw::snd::internal::Task* getNextTask(s32 priority, bool isRemoved); // 0022A760
    void waitForTask(); // 002BEBB8
    void executeTasks(); // 002BEA54
    void cancelTask(u32 id); // 002BEB20
    void appendTask(nw::snd::internal::Task* task, s32 priority); // 0022A60C
    void cancelTask(nw::snd::internal::Task* task); // 002BE944
    bool tryRemoveTask(nw::snd::internal::Task* task); // 002BE968

    nw::ut::internal::LinkListImpl mLists[3]; // 0
    nw::snd::internal::Task* mCurrentTask; // 24
    bool mIsWaitCanceled; // 28
    u8 unk29[0x3];
    nn::os::CriticalSection mLock; // 2C
    nn::os::BlockingQueue mQueue; // 38
    s32 mQueueBuffer[32]; // 6C
};

// 0x1d0 bytes, as far as is known
class nw::snd::internal::DriverCommand
{
public:
    nw::snd::internal::DriverCommand* mNext; // 0
    DriverCommandId mId; // 4
    u8 unk5[0x3];
    u32 mTag; // 8
    u32 mMemoryNextIndex; // C
    nw::snd::internal::driver::BasicSoundPlayer* mPlayer; // 10
    s32 mArgs[111]; // 14
};

namespace nw { namespace snd { namespace internal { void processDriverCommands(nw::snd::internal::DriverCommand* command); } } } // 002BECC0
