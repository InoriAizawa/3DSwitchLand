#pragma once

#include "Library/Message/MessageTagReplacer.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0028F230;
struct S_0028F9D4;
struct S_002905E8;
struct S_00290858;
struct S_00290858_4;
struct S_00290B10_9C;
struct S_00290EA8;
struct S_00290EA8_0;
struct S_00290EF8;
struct S_00290FA8;
struct S_00291014;
struct S_00291074;
struct S_002910F0;
struct S_002911E0;
struct S_002911E0_0;
namespace al { class ByamlHeader; }
namespace al { class ResourceCategory; }
namespace al { class ResourceCategoryIter; }
namespace al { class ResourceSystem; }

// 0x4 bytes, as far as is known
struct S_0028F230
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_002905E8
{
    al::ByamlHeader* unk0; // 0
    s32 unk4; // 4
};

// 0x80 bytes, as far as is known
struct S_00290858_4
{
    u8 unk0; // 0
    u8 unk1[0x7e];
    u8 unk7F; // 7F
};

// 0xa4 bytes, as far as is known
struct S_00290858
{
    s32 unk0; // 0
    S_00290858_4* unk4; // 4
    s32 unk8; // 8
    S_00290858_4 unkC; // C
    sead::Heap* unk8C; // 8C
    s32 unk90; // 90
    s32 unk94; // 94
    s32 unk98; // 98
    s32 unk9C; // 9C
    s32 unkA0; // A0
};

// 0x4 bytes, as far as is known
struct S_00290B10_9C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_00290EA8
{
    S_00290EA8_0* unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_00290EA8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00290EF8
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00290FA8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00291014
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00291074
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002910F0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x70 bytes, as far as is known
struct S_002911E0_0
{
    u8 unk0[0x6c];
    s32 unk6C; // 6C
};

// 0x4 bytes, as far as is known
struct S_002911E0
{
    S_002911E0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0028F9D4
{
    s32 unk0; // 0
};

// The archives of one category, by name, and the heap they lie in.
// 0xa4 bytes, as far as is known
class al::ResourceCategory
{
public:
    sead::FixedSafeString<128> mName; // 0
    sead::Heap* mHeap; // 8C
    sead::StrTreeMap unk90; // 90
};

void nngxGetDisplaybufferParameteri(s32 name, s32* value); // 0028F230
void nngxDisplaybufferStorage(s32 format, s32 width, s32 height, s32 area); // 0028F288
void nngxBindDisplaybuffer(s32 buffer); // 0028F370
void nngxActiveDisplay(s32 display); // 0028F478
void nngxGenDisplaybuffers(s32 num, s32* buffers); // 0028F4A8
void nngxCmdlistStorage(s32 bufferSize, s32 requestNum); // 0028F610
void nngxBindCmdlist(s32 list); // 0028F6E8
void nngxGenCmdlists(s32 num, s32* lists); // 0028F85C
s32 nngxInitialize(void* allocator, void* deallocator); // 0028F9D4
namespace al { bool isExistArchive(const sead::SafeString& path); } // 002907D8
namespace al { void addResourceCategory(const sead::SafeString& name, s32 num, sead::Heap* heap); } // 0029082C
namespace al { void makeLocalizedArchivePath(sead::BufferedSafeString* out, const sead::SafeString& archiveName); } // 00290EA8
namespace al { void findResourceCategory(al::ResourceCategoryIter* out, al::ResourceSystem* system, const sead::SafeString& name); } // 0029111C
namespace al { void createHeap(sead::Heap** out, u32 size, const char* name, sead::Heap* parent, bool isLockEnabled, s32 direction); } // 002911E0

extern void* sNngxAllocator;
extern s32 sNextCommandListId;
extern s32 sDisplayWidths[2];
