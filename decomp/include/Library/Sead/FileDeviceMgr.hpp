#pragma once

#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0010488C_18;
struct S_00104A24_;
struct S_00104A24_14;
struct S_00104A24_18;
struct S_00104A24__0;
namespace sead { class FileDevice; }
namespace sead { class FileDeviceMgr; }
namespace sead { class FileHandle; }
namespace sead { class FileLoadArg; }

// 0x28 bytes, as far as is known
class sead::FileDeviceMgr
{
public:
    static sead::FileDeviceMgr* createInstance(sead::Heap* heap); // 0010338C
    void mount(sead::FileDevice* device, const sead::SafeString& driveName); // 00104A24
    sead::FileDevice* tryOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag, s32 divSize); // 002DBE88
    sead::FileDevice* findDeviceFromPath(const sead::SafeString& path, sead::BufferedSafeString* pathNoDrive); // 00223544
    u8* tryLoad(sead::FileLoadArg* arg); // 002DBDA0
    sead::FileDevice* findDevice(const sead::SafeString& driveName); // 002DBC84
    void unmount(sead::FileDevice* device); // 00223E9C

    s32 unk0; // 0
    u8 unk4[0xc];
    sead::ListImpl mDevices; // 10
    sead::FileDevice* mDefaultDevice; // 1C
    sead::FileDevice* mMainDevice; // 20
    sead::IDisposer* unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_00104A24_18
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0010488C_18
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_00104A24__0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x2c bytes, as far as is known
struct S_00104A24_
{
    S_00104A24__0* unk0; // 0
    u8 unk4[0xc];
    sead::ListNode unk10; // 10
    u8 unk18[0x8];
    sead::SafeString unk20; // 20
    s32 unk28; // 28
};

// 0xc bytes, as far as is known
struct S_00104A24_14
{
    u8 unk0[0x4];
    S_00104A24_14* unk4; // 4
    S_00104A24_* unk8; // 8
};

namespace sead { namespace GlobalRandom { sead::Random* createInstance(sead::Heap* heap); } } // 001049C0
