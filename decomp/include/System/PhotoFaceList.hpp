#pragma once

#include "Raw.hpp"
#include "Types.hpp"

class PhotoAllocator;
class PhotoArchiveInternal;
class PhotoFace;
class PhotoFaceList;
class PhotoInfo;
class PhotoMakerNote;
struct S_00301C88;
struct S_00301EE4;
struct S_00301EE4_;

// A face that the camera found in a photo.
// 0x12 bytes, as far as is known
class PhotoFace
{
public:
    bool isValid(); // 00374A7C
    void clear(); // 00302838

    u16 unk0; // 0
    u16 mLeft; // 2
    u16 mTop; // 4
    u16 mRight; // 6
    u16 mBottom; // 8
    u8 unkA[0x8];
};

// The block the console's camera puts into its photos, with up to four faces.
// 0x50 bytes, as far as is known
class PhotoFaceList
{
public:
    PhotoFace* getFace(s32 index); // 002FC4B4

    u16 mVersion; // 0
    u8 unk2[0x6];
    PhotoFace mFaces[4]; // 8
};

// 0x4 bytes, as far as is known
struct S_00301C88
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00301EE4
{
    s8 unk0; // 0
    s8 unk1; // 1
    s8 unk2; // 2
    s8 unk3; // 3
    s8 unk4; // 4
    s8 unk5; // 5
    s8 unk6; // 6
    s8 unk7; // 7
};

// 0x4 bytes, as far as is known
struct S_00301EE4_
{
    s32 unk0; // 0
};

namespace rp { void finalizePhotoLibrary(); } // 002FC4C4
namespace rp { void clearPhotoAllocators(); } // 002FE290
namespace rp { bool parsePhotoFileNumber(const char* name, s32* outNumber); } // 00301C88
namespace rp { bool parsePhotoDirectoryNumber(const char* name, s32* outNumber); } // 00301EE4
s32 func_00373CC0(PhotoMakerNote* a0); // 00373CC0
namespace rp { bool isValidPhotoExtension(const char* extension); } // 00374AC0
s32 func_00374B44(PhotoInfo* a0); // 00374B44

extern bool sIsPhotoLibraryInitialized;
extern PhotoAllocator* sPhotoDatabaseAllocator;
extern PhotoAllocator* sPhotoArchiveSdmcAllocator;
extern PhotoArchiveInternal* sPhotoArchiveInternal;
extern PhotoAllocator* sPhotoArchiveInternalAllocator;
extern PhotoAllocator* sPhotoArchiveTwlAllocator;
