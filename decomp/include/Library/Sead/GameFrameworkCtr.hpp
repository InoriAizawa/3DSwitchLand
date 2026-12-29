#pragma once

#include "Library/Sead/FrameBufferCtr.hpp"
#include "Library/Sead/FrameworkBase.hpp"
#include "Library/Sead/GameFrameworkCtrCreateArg.hpp"
#include "Library/Sead/MethodType.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

struct S_001CF1B0_0;
struct S_001E956C;
struct S_001E956C_;
struct S_0021E964_0;
struct S_0021E964_10;
struct S_0021E964_14;
struct S_0021E964_40;
struct S_0021E964_44;
struct S_0021E964_44_0;
struct S_0021EA04_20;
struct S_0021EA04_20_0;
struct S_0021EA04_24;
struct S_0021EBD4__60;
struct S_0021EBD4__60_1C;
struct S_0021EBD4__60_1C_8;
struct S_0021EBD4__60_1C_8_1C;
struct S_0021EBD4__60_1C_8_20;
struct S_00221AD4_0;
struct S_00221ADC;
struct S_00221ADC_14;
struct S_002228D4;
struct S_002228D4_18;
struct S_00295F7C;
namespace nn { namespace gxlow { class FrameBufferInfoSet; } }
namespace sead { class CreateSystemTaskArg; }
namespace sead { class GameFrameworkCtrStereo; }
namespace sead { class GraphicsCtr; }
namespace sead { class MethodTreeMgr; }
namespace sead { class TaskBase; }
namespace sead { class TaskClassID; }
namespace sead { class TaskCreateContextMgr; }

// 0x8 bytes, as far as is known
class sead::CreateSystemTaskArg
{
public:
    s32 unk0; // 0
    u8 unk4[0x4];
};

// 0x18 bytes, as far as is known
struct S_001CF1B0_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_00221AD4_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_001E956C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E956C_
{
    s32 unk0; // 0
};

// 0x48 bytes, as far as is known
struct S_00221ADC
{
    u8 unk0[0x14];
    S_00221ADC_14* unk14; // 14
    u8 unk18[0x14];
    s32* unk2C; // 2C
    u8 unk30[0xc];
    s32 unk3C; // 3C
    u8 unk40[0x4];
    s32 unk44; // 44
};

// 0x48 bytes, as far as is known
struct S_002228D4
{
    u8 unk0[0x14];
    S_002228D4_18* unk14; // 14
    S_002228D4_18* unk18; // 18
    u8 unk1C[0x10];
    s32* unk2C; // 2C
    u8 unk30[0x14];
    s32 unk44; // 44
};

// 0x10 bytes, as far as is known
struct S_0021E964_44_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x3c bytes, as far as is known
struct S_0021EBD4__60_1C_8
{
    u8 unk0[0x10];
    sead::ListNode unk10; // 10
    u8 unk18[0x4];
    S_0021EBD4__60_1C_8_1C* unk1C; // 1C
    S_0021EBD4__60_1C_8_20* unk20; // 20
    u8 unk24[0x14];
    u8 unk38; // 38
    u8 unk39[0x3];
};

// 0x4 bytes, as far as is known
struct S_00295F7C
{
    nn::gxlow::FrameBufferInfoSet* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_0021E964_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0021EA04_20
{
    S_0021EA04_20_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_0021EA04_20_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x64 bytes, as far as is known
struct S_0021EA04_24
{
    u8 unk0[0x28];
    const char* unk28; // 28
    u8 unk2C[0x34];
    u8 unk60; // 60
    u8 unk61[0x3];
};

// 0x18 bytes, as far as is known
class sead::TaskCreateContextMgr
{
public:
    sead::ListImpl mContextList; // 0
    void* mFreeContexts; // C
    void* mContexts; // 10
    s32 mMaxContextNum; // 14
};

// 0xc bytes, as far as is known
struct S_0021E964_40
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x14 bytes, as far as is known
struct S_00221ADC_14
{
    u8 unk0[0x10];
    S_002228D4* unk10; // 10
};

// 0x14 bytes, as far as is known
struct S_002228D4_18
{
    u8 unk0[0x10];
    S_002228D4* unk10; // 10
};

// 0x14 bytes, as far as is known
struct S_0021E964_14
{
    u8 unk0[0x10];
    sead::TaskBase* unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_0021E964_44
{
    S_0021E964_44_0* unk0; // 0
};

// 0x3c bytes, as far as is known
struct S_0021EBD4__60
{
    u8 unk0[0x10];
    sead::ListNode unk10; // 10
    u8 unk18[0x4];
    S_0021EBD4__60_1C* unk1C; // 1C
    u8 unk20[0x18];
    u8 unk38; // 38
    u8 unk39[0x3];
};

// 0xc bytes, as far as is known
struct S_0021EBD4__60_1C
{
    u8 unk0[0x4];
    S_0021EBD4__60_1C* unk4; // 4
    S_0021EBD4__60_1C_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0021EBD4__60_1C_8_20
{
    s32* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0021EBD4__60_1C_8_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x1c bytes, as far as is known
class nn::gxlow::FrameBufferInfoSet
{
public:
    u8 mActiveSet; // 0
    u8 unk1[0x1b];
};

// 0x14 bytes, as far as is known
struct S_0021E964_10
{
    u8 unk0[0x10];
    sead::TaskBase* unk10; // 10
};

// Runs the game's frames: calculates, draws both screens (the upper one for each eye) and swaps at the V-blank.
// 0x118 bytes
class sead::GameFrameworkCtrStereo : public sead::Framework
{
public:
    GameFrameworkCtrStereo(const sead::GameFrameworkCtrCreateArg& createArg); // 00102764
    virtual void createSystemTasks(sead::TaskBase* rootTask, sead::CreateSystemTaskArg* arg); // 001CEFB4 v10
    virtual sead::FrameBufferCtr* getMethodFrameBuffer(MethodType methodType); // 00332D74 v14
    virtual void initRun_(sead::Heap* heap); // 001CF2C4 v20
    virtual void runImpl_(); // 001CF2FC v24
    virtual sead::MethodTreeMgr* createMethodTreeMgr_(sead::Heap* heap); // 001CF18C v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual void createControllerMgr(sead::TaskBase* rootTask); // 001CF0AC v30
    virtual void vf34(); // 001CEFAC v34
    virtual void vf38(); // 001CF0A8 v38
    virtual void vf3C(); // 001CEFB0 v3C
    virtual void vf40(); // 001CF188 v40
    virtual s32 vf44() { return 0; } // never called: not in the game, v44
    virtual s32 vf48() { return 0; } // never called: not in the game, v48
    virtual s32 vf4C() { return 0; } // never called: not in the game, v4C
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    virtual void waitStartDisplayLoop_(); // 001CF1FC v54
    virtual void mainLoop_(); // 001CF328 v58
    virtual void procFrame_(); // 001CEB10 v5C
    virtual void procDraw_(); // 001CF3F0 v60
    virtual void procCalc_(); // 001CF350 v64
    virtual void transferUpperLeft_(); // 001CEDD8 v68
    virtual void transferUpperRight_(); // 001CEE10 v6C
    virtual s32 vf70() { return 0; } // never called: not in the game, v70
    virtual void transferLower_(); // 001CECE4 v74
    virtual void waitForCommandList_(); // 001CED1C v78
    virtual void waitVSyncAndSwapBuffers_(); // 001CEE48 v7C
    virtual void clearFrameBuffer_(MethodType methodType); // 001CF05C v80
    virtual s32 vf84() { return 0; } // never called: not in the game, v84
    virtual s32 vf88() { return 0; } // never called: not in the game, v88
    virtual void onCommandListDone_(); // 001CF184 v8C
    void runWithRootTask(sead::Heap* heap, const sead::TaskClassID& rootTaskClass); // 00100AA4
    void initializeGraphicsSystem(sead::Heap* heap, const sead::Vector2f& upperSize, const sead::Vector2f& lowerSize); // 00102270
    void clearMethodFrameBufferDepth(MethodType methodType); // 001CF1B0

    u32 mLowerDisplayBufferAddresses[3]; // 28
    u8 mDisplayState; // 34
    u8 unk35[0x3];
    s32 unk38; // 38
    sead::GameFrameworkCtrCreateArg mCreateArg; // 3C
    s32 mLastVSyncCount; // 8C
    nn::gr::RenderBuffer mRenderBuffer; // 90
    sead::FrameBufferCtr* mUpperFrameBuffer; // D8
    sead::FrameBufferCtr* mLowerFrameBuffer; // DC
    s32 mDisplayBufferIndex; // E0
    s32 mCommandLists[2]; // E4
    s32 mUpperLeftDisplayBuffers[3]; // EC
    s32 mUpperRightDisplayBuffers[3]; // F8
    s32 mLowerDisplayBuffers[3]; // 104
    s32 mCommandListIndex; // 110
    s32 mStartupFrameCount; // 114
};

namespace al { void flushCommandListPatches(); } // 001E8A78
namespace al { void setCommandRequestSize(s32 requestIndex, s32 size); } // 001E8C90
namespace al { void getCommandRequest(u32* address, u32* size, s32 requestIndex); } // 001E956C
namespace nngx { void splitDrawCmdlistIfUsed(); } // 0024A194
namespace sead { void sleepThread(s64 ticks); } // 0024A668
void nngxSwapBuffers(s32 display); // 0024A6F4
s32 nngxCheckVSync(s32 display); // 0024A894
namespace nn { namespace gr { void transferRenderBuffer(s32 displayBuffer, const nn::gr::RenderBuffer& renderBuffer, s32 x, s32 y, s32 antialias, bool isFlipped); } } // 0024A910
namespace al { void applyCommandListPatches(s32 commandList); } // 0024AA4C
namespace nn { namespace gxlow { namespace CTR { void setFrameBufferInfo(s32 display, s32 activeIndex, u32 leftAddress, u32 rightAddress, u32 stride, u32 format, u32 select); } } } // 00295F7C
void flushDataCache(void* address, s32 size); // 00296040
void nngxStartLcdDisplay(); // 00296074
void nngxAddB2LTransferCommand(u32 srcAddress, s32 srcWidth, s32 srcHeight, s32 srcFormat, u32 dstAddress, s32 dstWidth, s32 dstHeight, s32 dstFormat, s32 antialias, bool isFlipped, s32 blockSize); // 00390C30
namespace nn { namespace gxlow { void setFrameBufferInfo(s32 display, s32 activeIndex, u32 leftAddress, u32 rightAddress, u32 stride, u32 format, u32 select); } } // 0039102C

extern u8 data_003D9888[];
extern sead::GameFrameworkCtrStereo* sGameFramework;
extern bool sIsGxlowInitialized;
extern sead::GraphicsCtr* sGraphics;
extern s32 sTickFrequencyLow;
extern s32 sTickFrequencyHigh;
extern s32 sRootHeapNum;
extern s32 sDisplayHeights[2];
extern s32 sDisplayMode;
