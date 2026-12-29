#pragma once

#include "Library/Nn/CecMessageIdClear.hpp"
#include "Library/Nn/FrameBufferFormat.hpp"
#include "Library/Nn/RomFsArchive.hpp"
#include "Types.hpp"

class ErrEulaParam;
struct S_00232AE0;
struct S_00232AE0_;
struct S_00232B98;
struct S_00233330;
struct S_00233330_;
struct S_00233330__;
namespace nn { namespace applet { class CaptureBufferInfo; } }
namespace nn { namespace applet { class DisplayCaptureInfo; } }

// 0x4 bytes, as far as is known
struct S_00232AE0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00232AE0_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00232B98
{
    s32 unk0; // 0
};

// What both screens show. A format of -1 stands for a screen that shows nothing.
// 0x20 bytes, as far as is known
class nn::applet::DisplayCaptureInfo
{
public:
    s32 mUpperLeftAddress; // 0
    s32 mUpperRightAddress; // 4
    FrameBufferFormat mUpperFormat; // 8
    s32 mUpperStride; // C
    s32 mLowerLeftAddress; // 10
    s32 mLowerRightAddress; // 14
    FrameBufferFormat mLowerFormat; // 18
    s32 mLowerStride; // 1C
};

// 0x4 bytes, as far as is known
struct S_00233330
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00233330_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00233330__
{
    s32 unk0; // 0
};

// What the system's error and agreement screen is started with, and its answer.
// 0xf80 bytes, as far as is known
class ErrEulaParam
{
public:
    s32 mErrorType; // 0
    s32 mErrorCode; // 4
    u16 mUpperScreenFlag; // 8
    u16 mLanguage; // A
    nn::fs::RomFsArchive unkC; // C
    u8 unk124[0xdc0];
    bool mIsHomeButton; // EE4
    bool mIsSoftwareReset; // EE5
    bool mIsAppJump; // EE6
    u8 unkEE7[0x89];
    s32 mReturnCode; // F70
    u16 mEulaVersion; // F74
    ErrEulaReserved mReserved; // F76
};

// Where the pictures of both screens lie in the memory that is shared with the other applet.
// 0x20 bytes, as far as is known
class nn::applet::CaptureBufferInfo
{
public:
    void calculateOffsets(); // 00232C98

    s32 mSize; // 0
    bool mIs3D; // 4
    u8 unk5[0x3];
    s32 mUpperLeftOffset; // 8
    s32 mUpperRightOffset; // C
    FrameBufferFormat mUpperFormat; // 10
    s32 mLowerLeftOffset; // 14
    s32 mLowerRightOffset; // 18
    FrameBufferFormat mLowerFormat; // 1C
};

namespace nn { namespace applet { void waitForPreloadedLibraryApplet(s32 appletId); } } // 002324F4
namespace nn { namespace applet { s32 preloadLibraryApplet(s32 appletId); } } // 002325A8
namespace nn { namespace applet { s32 startLibraryApplet(s32 appletId, void* param, s32 paramSize, s32 handle); } } // 00232628
namespace nn { namespace applet { s32 prepareToStartLibraryApplet(s32 appletId); } } // 00232728
namespace nn { namespace applet { void copyScreens(s32 buffer, nn::applet::DisplayCaptureInfo* capture, nn::applet::CaptureBufferInfo* info); } } // 002327B8
namespace nn { namespace applet { void copyScreen(s32 buffer, nn::applet::DisplayCaptureInfo* capture, s32 screen, bool isRightEye); } } // 0023284C
namespace nn { namespace applet { bool isSleepEnabled(); } } // 002329F4
namespace nn { namespace applet { s32 sendScreensToSystemApplet(s32 appletId); } } // 00232A04
namespace nn { namespace gxlow { s32 saveVramSystemArea(); } } // 00232AB8
namespace nn { namespace applet { s32 ipcGetAppletManInfo(s32 position, u8* activePosition, s32* requestedId, s32* homeMenuId, s32* activeId); } } // 00232AE0
namespace nn { namespace applet { s32 sendCaptureBufferInfo(nn::applet::CaptureBufferInfo* info, s32 size); } } // 00232B54
namespace nn { namespace applet { s32 waitForResponse(s32 senderId, s32* handle); } } // 00232B98
namespace nn { namespace applet { bool waitForRegistration(s32 appletId, s32 unused, s32 timeoutLow, s32 timeoutHigh); } } // 00232DD0
namespace nn { namespace applet { void getDisplayCaptureInfo(nn::applet::DisplayCaptureInfo* info); } } // 00232F14
namespace nn { namespace applet { s32 startSystemApplet(s32 appletId, void* parameter, s32 parameterSize, s32 handle); } } // 00232F78
namespace nn { namespace applet { s32 prepareToStartSystemApplet(s32 appletId); } } // 002330E4
namespace nn { namespace applet { s32 jumpToHomeMenu(void* parameter, s32 parameterSize, s32 handle); } } // 00233188
namespace nn { namespace applet { void prepareToJumpToHomeMenu(); } } // 00233310
namespace nn { namespace applet { void getAppletManInfo(s32 position, u8* activePosition, s32* requestedId, s32* homeMenuId, s32* activeId); } } // 00233330

extern bool sIsAppletActive;
extern bool sIsDspSleepingForApplet;
extern u8 sTransitionState;
extern bool sIsVramSystemAreaSaved;
extern s32 sPreloadedLibraryAppletId;
extern s32 sLibraryAppletId;
extern void* sLibraryAppletParameter;
extern s32 sLibraryAppletParameterSize;
extern s32* sLibraryAppletHandle;
extern s32 sSystemAppletId;
extern void* sSystemAppletParameter;
extern s32 sSystemAppletParameterSize;
extern s32* sSystemAppletHandle;
extern s32 sAppletAttributes;
extern s32 sInfiniteTimeoutLow;
extern s32 sInfiniteTimeoutHigh;
extern bool sIsSleepEnabled;
extern void* sReceiveCallback;
extern void* sReceiveCallbackArg;
extern nn::applet::CaptureBufferInfo sCaptureBufferInfo;
