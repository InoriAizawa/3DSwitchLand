#pragma once

#include "Library/Memory/MemorySystemAllocFailedDelegate.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Application;
class ApplicationDisposer;
class PrintfState;
struct S_001008C0;
struct S_00100AA4_0;
struct S_001019B8_20;
struct S_001019B8_20_0;
struct S_00101B24;
struct S_00101B64__0;
namespace al { class GfxMemoryMgr; }
namespace al { class GfxVramPosition; }
namespace al { class MemorySystem; }
namespace nn { class Handle; }
namespace nn { namespace os { class Thread; } }
namespace nn { namespace srv { class NotificationHandler; } }
namespace sead { class AllocFailedCallbackArg; }
namespace sead { class Arena; }
namespace sead { class Color4f; }
namespace sead { class FrameworkInitializeArg; }
namespace sead { class GameFrameworkCtrStereo; }
namespace sead { class HeapArray; }
namespace sead { class PrimitiveRenderer; }
namespace sead { class TaskBase; }
namespace sead { class TaskClassID; }
namespace sead { class TaskConstructArg; }
namespace sead { class TaskMgr; }

// 0x18 bytes, as far as is known
struct S_00100AA4_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x8 bytes, as far as is known
class sead::FrameworkInitializeArg
{
public:
    FrameworkInitializeArg(); // 00101A08

    u32 mHeapSize; // 0
    sead::Arena* mArena; // 4
};

// 0x4 bytes, as far as is known
struct S_001008C0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00101B24
{
    s32 unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_00101B64__0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x24 bytes, as far as is known
struct S_001019B8_20_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x18 bytes, as far as is known
class sead::HeapArray
{
public:
    sead::Heap* mHeaps[4]; // 0
    bool mIsAdjusted[4]; // 10
    s32 mPrimaryHeapIndex; // 14
};

// Which task to make: a number, a function that makes it or a name, as mType says.
// 0x8 bytes, as far as is known
class sead::TaskClassID
{
public:
    sead::TaskBase* create(const sead::TaskConstructArg& arg); // 0036DDB4

    u8 mType; // 0
    u8 unk1[0x3];
    void* mFactory; // 4
};

// 0x4 bytes, as far as is known
struct S_001019B8_20
{
    S_001019B8_20_0* unk0; // 0
};

// 0x40 bytes, as far as is known
class al::MemorySystem
{
public:
    MemorySystem(sead::Heap* rootHeap); // 00101C8C
    void createSequenceHeap(); // 001C0E70
    void freeAllSequenceHeap(); // 001C0EC4
    void createSceneResourceHeap(const char* stageName); // 0024F33C
    void freePlayerHeap(); // 0024F28C
    void freeSceneHeap(bool isFreeSceneResource); // 001C0E20
    void freeCourseSelectHeap(); // 0024F208
    bool createSceneHeap(const char* stageName); // 001C0DA0
    void createCourseSelectHeap(); // 001C0ED4
    void savePlayerVramPosition(); // 0024F1D4
    void onAllocFailed(sead::AllocFailedCallbackArg* arg); // 002F0B98

    sead::Heap* mStationedHeap; // 0
    sead::Heap* mStationed2ndHeap; // 4
    sead::Heap* mSequenceHeap; // 8
    sead::Heap* mSceneResourceHeap; // C
    sead::Heap* mSceneHeap; // 10
    sead::Heap* mPlayerHeap; // 14
    sead::Heap* mCourseSelectResourceHeap; // 18
    sead::Heap* mCourseSelectHeap; // 1C
    u8 unk20[0x4];
    al::GfxMemoryMgr* mGfxMemoryMgr; // 24
    u8 unk28[0x4];
    al::GfxVramPosition* mPlayerVramPosition; // 2C
    al::MemorySystemAllocFailedDelegate mAllocFailedDelegate; // 30
};

// 0xc bytes, as far as is known
class sead::TaskConstructArg
{
public:
    sead::HeapArray* mHeapArray; // 0
    sead::TaskMgr* mTaskMgr; // 4
    void* mParameter; // 8
};

void start(); // 00100000
void clearBss(); // 00100024
s32 _printf_percent(PrintfState* state, s32 conversion, void** args); // 00100048
s32 _printf_percent_rest(PrintfState* state, s32 conversion, void** args); // 00100078
s32 _printf_s(PrintfState* state, s32 conversion, void** args); // 001000E8
s32 _printf_percent_end(); // 00100100
void nnMain(); // 00100108
void nninitCallStaticInitializers(); // 0010015C
s32 nninitLocale(); // 00100190
void nninitSetup(); // 001001DC
namespace nn { namespace applet { s32 initialize(s32 attributes); } } // 001001FC
Application* createInstance(sead::Heap* a1); // 0010025C
void initializeFramework(); // 00100714
namespace nn { namespace fs { void ForceDisableLatencyEmulation(); } } // 0010073C
namespace nn { namespace os { u32 getAppMemorySize(); } } // 00100750
namespace nn { namespace os { u32 getUsingMemorySize(); } } // 00100760
void nninitStartUp(); // 001007B4
namespace nn { namespace os { s32 setDeviceMemorySize(u32 size); } } // 001007D4
void func_001008B0(s32 a0); // 001008B0
namespace nn { namespace svc { s32 GetResourceLimit(nn::Handle* out, nn::Handle process); } } // 001008C0
namespace sead { void initializeGameFrameworkCtr(const sead::FrameworkInitializeArg& arg); } // 001008D8
namespace al { sead::GameFrameworkCtrStereo* createGameFramework(s32 vsyncInterval); } // 00100B00
namespace al { void initializeLanguage(); } // 00100C7C
namespace al { void setRegionByName(const char* name); } // 0010117C
namespace nn { namespace os { void initializeAddressArbiter(); } } // 0010123C
void nninitSetupServices(); // 00101278
namespace nn { namespace os { void initializeSharedMemoryAddressSpace(); } } // 001012A0
namespace nn { namespace os { void initializeMemoryBlockAddressSpace(); } } // 001012B4
namespace nn { namespace cfg { void initialize(); } } // 001012C8
void nninitSetupDaemons(); // 00101398
namespace nn { namespace ndm { void setupDaemonsDefault(); } } // 0010139C
namespace nn { namespace ndm { s32 suspendScheduler(bool isInBackground); } } // 00101414
namespace nn { namespace srv { s32 startNotificationThread(); } } // 00101454
namespace nn { namespace applet { void setAwakeCallback(void* callback, void* arg); } } // 0010151C
namespace nn { namespace applet { void setSleepQueryCallback(void* callback, void* arg); } } // 00101530
namespace nn { namespace applet { void setSleepCanceledCallback(void* callback, void* arg); } } // 00101544
namespace nn { namespace applet { s32 initializeApplet(s32 appletId, s32 attributes, s32 threadPriority); } } // 00101558
namespace nn { namespace applet { void enable(bool isSleepEnabled); } } // 00101800
void onAwake(); // 001018AC
s32 onSleepQuery(); // 001018D8
void onSleepCanceled(); // 00101904
void initializeCrc16Table(); // 00101A18
void initializeCrc32Table(); // 00101A84
sead::TaskBase* createRootTask(const sead::TaskConstructArg& arg); // 00101AEC
namespace nn { namespace svc { s32 CreateAddressArbiter(nn::Handle* out); } } // 00101B24
namespace al { u8* loadFile(const sead::SafeString& path, s32 alignment); } // 00101B3C

extern u8 data_003E23A4;
extern u32 sDeviceMemoryAddress;
extern Application* sApplication;
extern ApplicationDisposer* sApplicationDisposer;
extern s32 sFileLoaderThreadPriority;
extern s32 sSaveDataThreadPriority;
extern u8 sLanguage;
extern bool sIsAppletInitialized;
extern bool sHasGraphicsRight;
extern bool sIsPowerButtonPressed;
extern bool sIsAptThreadExiting;
extern nn::os::Thread sAptNotificationThread;
extern void* sSleepQueryCallback;
extern void* sSleepCanceledCallback;
extern void* sAwakeCallback;
extern void* sSleepQueryCallbackArg;
extern void* sSleepCanceledCallbackArg;
extern void* sAwakeCallbackArg;
extern bool sIsCfgInitialized;
extern s32 sCfgInitializeCount;
extern s32 sNdmSession;
extern s32 sSrvNotificationSemaphore;
extern nn::os::Thread sSrvNotificationThread;
extern bool sIsCrc32TableInitialized;
extern sead::PrimitiveRenderer* sPrimitiveRenderer;
extern sead::IDisposer* sPrimitiveRendererDisposer;
extern sead::Heap** sRootHeaps;
extern nn::srv::NotificationHandler sTerminateHandler;
extern u32 sCrc32Table[256];
extern sead::Color4f sColorBlack;
extern sead::Color4f cDefaultClearColor;
