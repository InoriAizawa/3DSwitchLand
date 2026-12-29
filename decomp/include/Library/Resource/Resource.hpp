#pragma once

#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001054BC;
struct S_00105698;
struct S_00105A30;
struct S_00105A30_;
struct S_00105A30__;
struct S_00105A30___;
namespace al { class ByamlIter; }
namespace al { class Resource; }
namespace nn { namespace fnd { class UnitHeap; } }
namespace nn { namespace fs { class RomFsArchive; } }
namespace nw { namespace gfx { class ResGraphicsFile; } }
namespace sead { class ArchiveFileDevice; }
namespace sead { class NarcArchiveRes; }

// 0x4 bytes, as far as is known
struct S_001054BC
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00105A30_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00105A30
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00105A30__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00105A30___
{
    s32 unk0; // 0
};

// 0xa4 bytes, as far as is known
class al::Resource
{
public:
    Resource(const sead::SafeString& path); // 00105420
    void setGraphicsInfo(const al::ByamlIter& iter); // 001053F8
    u8* getByml(const sead::SafeString& name); // 00290638
    void* getFile(const sead::SafeString& path); // 0027AD20
    u32 getFileSize(const sead::SafeString& path); // 0024C458
    s32 getEntryNum(const sead::SafeString& path); // 002512E8
    void getEntryName(sead::BufferedSafeString* out, const sead::SafeString& path, s32 index); // 002511FC
    bool isExistFile(const sead::SafeString& path); // 002690E4
    void* getPa(const sead::SafeString& name); // 003373A4
    void* getKcl(const sead::SafeString& name); // 003373FC

    sead::NarcArchiveRes* mArchive; // 0
    sead::ArchiveFileDevice* mDevice; // 4
    sead::FixedSafeString<128> mPath; // 8
    sead::Heap* mHeap; // 94
    nw::gfx::ResGraphicsFile* mGraphicsFile; // 98
    al::ByamlIter* mGraphicsInfoIter; // 9C
    u32 mMemoryArea; // A0
};

// 0x18 bytes, as far as is known
struct S_00105698
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2; // 2
    u8 unk3; // 3
    u8 unk4; // 4
    u8 unk5; // 5
    u8 unk6; // 6
    u8 unk7; // 7
    u8 unk8; // 8
    u8 unk9; // 9
    u8 unkA; // A
    u8 unkB; // B
    u8 unkC; // C
    u8 unkD; // D
    u8 unkE; // E
    u8 unkF; // F
    u8 unk10; // 10
    u8 unk11; // 11
    u8 unk12; // 12
    u8 unk13; // 13
    u8 unk14; // 14
    u8 unk15; // 15
    u16 unk16; // 16
};

namespace nn { namespace fs { void setSession(s32 session); } } // 00105494
namespace nn { namespace fs { s32 openRomArchive(nn::fs::RomFsArchive** outArchive, s32 maxFile, s32 maxDirectory, void* buffer, u32 bufferSize, bool usesCache); } } // 001054BC
namespace nn { namespace fs { void setFileServer(s32* session); } } // 00105670
void constructFlag14(u8* object); // 00105680
void constructWord70(s32* object); // 0010568C
void constructNothing(); // 00105698
namespace nn { namespace cfg { s32 ipcGetConfigInfoBlk2(void* data, u32 size, u32 blockId); } } // 0010569C
namespace nn { namespace dsp { void wakeUpIfPending(); } } // 001056E8
namespace nn { namespace srv { s32 ipcGetServiceHandle(s32* service, const char* name, s32 nameLength, u32 flags); } } // 00105798
namespace nn { namespace gxlow { s32 acquireRight(); } } // 001057F4
namespace nn { namespace gxlow { s32 restoreVramSystemArea(); } } // 00105830
namespace nn { namespace applet { bool isShutdownNotified(); } } // 00105858
namespace nn { namespace applet { void clearShutdownNotified(); } } // 00105868
namespace nn { namespace applet { bool isPowerButtonNotified(); } } // 0010587C
namespace nn { namespace applet { void handleSleepAccepted(); } } // 0010588C
namespace nn { namespace applet { void clearPowerButtonNotified(); } } // 00105980
namespace nn { namespace applet { void clearSleepNotificationState(); } } // 00105994
namespace nn { namespace applet { void clearHomeButtonState(); } } // 001059A8
namespace nn { namespace applet { s32 ipcNotifyToWait(s32 appletId); } } // 001059BC
namespace nn { namespace applet { s32 ipcCancelLibraryApplet(bool isApplicationEnd); } } // 001059F4
namespace nn { namespace applet { s32 glanceParameter(s32* senderId, s32* command, void* parameter, u32 parameterSize, u32* readSize, s32* handle); } } // 00105A30
namespace nn { namespace cam { void setApplicationActive(bool isActive); } } // 00105AF8

extern bool sIsLatencyEmulationEnabled;
extern s32 sFsSession;
extern u8 sHomeButtonState;
extern u8 sSleepNotificationState;
extern bool sIsPowerButtonNotified;
extern bool sIsShutdownNotified;
extern void* sSleepAcceptedCallback;
extern void* sSleepAcceptedCallbackArg;
extern bool sIsCameraInitialized;
extern u8 sSuspendedCameras;
extern bool sIsDspWakeUpPending;
extern s32 sFileServer;
extern nn::fnd::UnitHeap sServerFileHeap;
