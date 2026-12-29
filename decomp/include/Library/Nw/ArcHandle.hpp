#pragma once

#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/TextureLoader.hpp"
#include "Library/Nw/TextureMapperSetup.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_0022CDA4_0;
struct S_0022CDA4_0_4;
struct S_0022CDA4__4;
struct S_002B5C4C__4;
struct S_002B671C_0;
struct S_002B71B8;
namespace nw { namespace lyt { class ArcDir; } }
namespace nw { namespace lyt { class ArcDirEntry; } }
namespace nw { namespace lyt { class ArcEntry; } }
namespace nw { namespace lyt { class ArcFileInfo; } }
namespace nw { namespace lyt { class ArcHandle; } }
namespace nw { namespace lyt { class TextureLink; } }
namespace nw { namespace ut { namespace internal { class LinkListImpl; } } }

// 0x4 bytes, as far as is known
struct S_0022CDA4__4
{
    u8 unk0[0x4];
};

// An archive in memory; an entry is a file or a folder, which lists its files behind it.
// 0x1c bytes, as far as is known
class nw::lyt::ArcHandle
{
public:
    u8* mArchive; // 0
    nw::lyt::ArcEntry* mEntries; // 4
    u8* mFileData; // 8
    s32 mEntryNum; // C
    const char16* mNames; // 10
    u8 unk14[0x4];
    s32 mCurrentDir; // 18
};

// 0x18 bytes, as far as is known
struct S_002B671C_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x10 bytes, as far as is known
class nw::lyt::ArcDirEntry
{
public:
    nw::lyt::ArcHandle* mHandle; // 0
    s32 mEntryIndex; // 4
    bool mIsDir; // 8
    u8 unk9[0x3];
    const char16* mName; // C
};

// 0x4 bytes, as far as is known
struct S_002B71B8
{
    s32 unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_0022CDA4_0
{
    u8 unk0[0x4];
    S_0022CDA4_0_4* unk4; // 4
    u8 unk8[0x8];
    s32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_0022CDA4_0_4
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

// For a folder, mOffset is its parent and mSize the entry behind its last one.
// 0xc bytes, as far as is known
class nw::lyt::ArcEntry
{
public:
    u32 mTypeAndName; // 0
    s32 mOffset; // 4
    s32 mSize; // 8
};

// 0x8c bytes, as far as is known
struct S_002B5C4C__4
{
    S_002B5C4C__4* unk0; // 0
    u8 unk4[0x84];
    nw::gfx::TextureMapperSetupTable unk88; // 88
};

// 0xc bytes, as far as is known
class nw::lyt::ArcFileInfo
{
public:
    nw::lyt::ArcHandle* mHandle; // 0
    s32 mOffset; // 4
    s32 mSize; // 8
};

// 0x10 bytes, as far as is known
class nw::lyt::ArcDir
{
public:
    nw::lyt::ArcHandle* mHandle; // 0
    s32 mEntryIndex; // 4
    s32 mPosition; // 8
    s32 mEndIndex; // C
};

// 0x9c bytes, as far as is known
class nw::lyt::TextureLink
{
public:
    nw::ut::internal::LinkListNode mNode; // 0
    char mName[128]; // 8
    nw::lyt::TextureInfo mTexture; // 88
};

namespace nw { namespace lyt { s32 compareNoCase(const char16* a, const char16* b); } } // 0010C84C
namespace nw { namespace lyt { bool ArcReadDir(nw::lyt::ArcDir* dir, nw::lyt::ArcDirEntry* entry); } } // 0022CDA4
namespace nw { namespace lyt { bool ArcChangeDir(nw::lyt::ArcHandle* handle, const char16* path); } } // 0022CE48
namespace nw { namespace lyt { s32 ArcConvertPathToEntryNum(nw::lyt::ArcHandle* handle, const char16* path); } } // 0022DBA8
s32 towlower(s32 letter); // 002884D8
namespace nw { namespace lyt { bool ArcOpenDir(nw::lyt::ArcHandle* handle, const char16* path, nw::lyt::ArcDir* dir); } } // 002B4EB8
namespace nw { namespace lyt { bool ArcFastOpen(nw::lyt::ArcHandle* handle, s32 entryIndex, nw::lyt::ArcFileInfo* file); } } // 002B4F10
namespace nw { namespace lyt { nw::lyt::TextureLink* registerTexture(nw::ut::internal::LinkListImpl* list, const char* name, nw::lyt::TextureInfo* texture); } } // 002B5C4C
namespace nw { namespace lyt { void findTexture(nw::lyt::TextureInfo* texture, nw::ut::internal::LinkListImpl* list, const char* name); } } // 002B5D0C
namespace nw { namespace lyt { void* ArcGetStartAddrInMem(nw::lyt::ArcFileInfo* file); } } // 002B6878
namespace nw { namespace lyt { void* getResourceSub(nw::lyt::ArcHandle* handle, const char16* rootDir, u32 type, const char16* name, u32* size); } } // 002B71B8
namespace nw { namespace lyt { s32 findNameResource(nw::lyt::ArcHandle* handle, const char16* name); } } // 002B739C
