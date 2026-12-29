#pragma once

#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include <stdarg.h>

class PrintfState;
struct S_00289C3C_0;
struct S_00289C3C_0_0;
struct S_00289C98_20;
struct S_00289C98__;
struct S_00289C98__20;
struct S_00289C98__20_0;
struct S_00289E90;
struct S_00289E90_0;
struct S_00289EA0;
struct S_00289EA0_10;
struct S_00289F60;
struct S_0028A3D4_0;
struct S_0028A498_0;
struct S_0028A6AC;
struct S_0028A6AC_;
namespace al { class ArchiveEntry; }
namespace al { class ArchiveEntryList; }
namespace al { class FileLoadEntry; }
namespace al { class FileLoaderThread; }
namespace nn { namespace gr { class FrameBufferAccess; } }
namespace nn { namespace gr { class RenderState; } }
namespace nn { namespace os { class CriticalSection; } }
namespace sead { class DelegateThread; }
namespace sead { class FileDevice; }
namespace sead { class Thread; }

// 0x4 bytes, as far as is known
class al::FileLoaderThread
{
public:
    FileLoaderThread(s32 priority); // 001039E8
    void request(al::FileLoadEntry* entry); // 00289C3C
    void threadFunc(sead::Thread* thread, al::FileLoadEntry* entry); // 001CEB00

    sead::DelegateThread* mThread; // 0
};

// 0x10 bytes, as far as is known
struct S_00289C3C_0_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_00289C98_20
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_00289C98__
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_00289C98__20_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00289E90
{
    S_00289E90_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_00289EA0
{
    u8 unk0[0x10];
    S_00289EA0_10* unk10; // 10
};

// 0x40 bytes, as far as is known
struct S_0028A3D4_0
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
};

// Which of the color and depth buffers the state reads and writes.
// 0x4 bytes, as far as is known
class nn::gr::FrameBufferAccess
{
public:
    u32* makeCommand(u32* command, bool addsFlush); // 0028A498

    nn::gr::RenderState* mRenderState; // 0
};

// 0x56 bytes, as far as is known
struct S_0028A498_0
{
    u8 unk0; // 0
    u8 unk1[0xf];
    u8 unk10; // 10
    u8 unk11[0x7];
    u8 unk18; // 18
    u8 unk19[0x1f];
    u8 unk38; // 38
    u8 unk39; // 39
    u8 unk3A[0x16];
    u8 unk50; // 50
    u8 unk51[0x3];
    u8 unk54; // 54
    u8 unk55; // 55
};

// 0x4 bytes, as far as is known
struct S_0028A6AC
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0028A6AC_
{
    s32 unk0; // 0
};

// The archives that were requested in advance.
// 0xc bytes, as far as is known
class al::ArchiveEntryList
{
public:
    ArchiveEntryList(); // 00103908
    void clear(); // 001C4EA0
    al::ArchiveEntry* find(const sead::SafeString& path); // 00289E14
    al::ArchiveEntry* add(const sead::SafeString& path, sead::Heap* heap, sead::FileDevice* device); // 00289C50

    s32 mMaxEntryNum; // 0
    al::ArchiveEntry* mEntries; // 4
    s32 mEntryNum; // 8
};

// 0x4 bytes, as far as is known
struct S_00289C3C_0
{
    S_00289C3C_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00289C98__20
{
    S_00289C98__20_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00289E90_0
{
    u8 unk0; // 0
    u8 unk1[0x3];
};

// 0x4 bytes, as far as is known
struct S_00289EA0_10
{
    u8 unk0; // 0
    u8 unk1[0x3];
};

// 0x34 bytes, as far as is known
struct S_00289F60
{
    u8 unk0[0x30];
    s32 unk30; // 30
};

namespace nngx { void setClientVertexSource(s32 index); } // 00289B90
namespace nngx { u32 getPhysicalAddress(u32 address); } // 00289C14
void putCharToBuffer(s32 character, const char**output); // 00289E90
s32 readFormatLetter(PrintfState* state); // 00289EA0
s32 _printf_char_common(const char* format, void* output, va_list args, void* putLetter); // 00289EB4
namespace nngx { void initializeVertexSources(s32* dirtyFlags); } // 00289F54
namespace nngx { void updateVertexSources(); } // 00289F60
namespace nngx { void writeDataToRegister(s32 address, u32 num, void* data); } // 0028A144
namespace nngx { void fillRegisters(s32 address, u32 num, u32 value); } // 0028A2FC
namespace sead { sead::Heap* findContainHeap(sead::Heap* heap, void* address); } // 0028A3D4
namespace nn { namespace fnd { bool isValidDate(s32* year, s32* month, s32* day); } } // 0028A6AC
namespace nn { namespace gxlow { void enableInterrupts(); } } // 0028A7AC
namespace nn { namespace gxlow { s32 unlock(); } } // 0028A7B0
namespace nn { namespace gxlow { void disableInterrupts(); } } // 0028A80C
namespace nn { namespace gxlow { void lock(); } } // 0028A810
namespace nn { namespace dsp { s32 ipcUnloadComponent(s32* session); } } // 0028A8D4

extern nn::os::CriticalSection sGxlowLock;
extern s32 sGxlowLockCount;
