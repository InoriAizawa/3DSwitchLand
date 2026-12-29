#pragma once

#include "Raw.hpp"
#include "System/PhotoError.hpp"
#include "Types.hpp"

class PhotoArchiveSdmc;
class PhotoInfo;
class PhotoWriteParam;
struct S_00302084;
struct S_00302084_;
struct S_00302224;

// 0x10 bytes, as far as is known
struct S_00302084
{
    u16 unk0; // 0
    u16 unk2; // 2
    u16 unk4; // 4
    u16 unk6; // 6
    u16 unk8; // 8
    u16 unkA; // A
    u16 unkC; // C
    u16 unkE; // E
};

// 0x4 bytes, as far as is known
struct S_00302084_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00302224
{
    s32 unk0; // 0
};

namespace rp { bool parsePhotoDirectoryNumber(const char16* name, s32* outNumber); } // 00302084
namespace rp { bool parseDecimal(s32* outNumber, const char16* string, s32 length); } // 00302224
namespace rp { PhotoError writePhoto(s32 archiveType, PhotoInfo* photoInfo, void* data, u32 dataSize, void* jpegData, u32 jpegSize); } // 00302290
namespace rp { void destroyPhotoKeyList(); } // 00302320
namespace rp { s32 savePhotoMpo(PhotoWriteParam* param); } // 003023D4

extern PhotoArchiveSdmc* sPhotoArchiveSdmc;
