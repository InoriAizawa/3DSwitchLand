#pragma once

#include "Library/Nn/EncodedTag.hpp"
#include "Library/Nn/IfdInfo.hpp"
#include "Library/Nn/JpegMpType.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Library/Nn/JpegSampling.hpp"
#include "Library/Nn/SndVoiceImpl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include <stdarg.h>

class CLocale;
class PrintfState;
struct S_00293550;
struct S_00293614;
struct S_002937E0;
struct S_002939F8;
struct S_00293B48;
struct S_00293CF4;
struct S_00293E70;
struct S_0029406C;
struct S_0029421C;
struct S_0029441C;
struct S_0029460C;
struct S_00294844;
struct S_00294954;
struct S_00294AC8;
struct S_00294C0C;
struct S_00294DC0;
struct S_00294F30;
struct S_002950F0;
struct S_002952A4;
struct S_00295500_A78;
namespace nn { namespace jpeg { class EncodeParam; } }
namespace nn { namespace jpeg { class ExifJpegEncoder; } }
namespace nn { namespace srv { class NotificationHandler; } }

// 0x10 bytes, as far as is known
class nn::srv::NotificationHandler
{
public:
    nn::srv::NotificationHandler* unk0; // 0
    nn::srv::NotificationHandlerLink mLink; // 4
    u32 mNotificationId; // C
};

// 0x4 bytes, as far as is known
struct S_00293550
{
    s32 unk0; // 0
};

// 0x50 bytes, as far as is known
struct S_00293614
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
    u8 unk3C[0x11];
    u8 unk4D; // 4D
    u8 unk4E[0x2];
};

// 0x50 bytes, as far as is known
struct S_002937E0
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
    u8 unk3C[0x11];
    u8 unk4D; // 4D
    u8 unk4E[0x2];
};

// 0x3c bytes, as far as is known
struct S_002939F8
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
};

// 0x3c bytes, as far as is known
struct S_00293B48
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
};

// 0x3c bytes, as far as is known
struct S_00293CF4
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
};

// 0x3c bytes, as far as is known
struct S_00293E70
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
};

// 0x50 bytes, as far as is known
struct S_0029406C
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
    u8 unk3C[0x11];
    u8 unk4D; // 4D
    u8 unk4E[0x2];
};

// 0x50 bytes, as far as is known
struct S_0029421C
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
    u8 unk3C[0x11];
    u8 unk4D; // 4D
    u8 unk4E[0x2];
};

// 0x50 bytes, as far as is known
struct S_0029441C
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
    u8 unk3C[0x11];
    u8 unk4D; // 4D
    u8 unk4E[0x2];
};

// 0x50 bytes, as far as is known
struct S_0029460C
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
    u8 unk3C[0x11];
    u8 unk4D; // 4D
    u8 unk4E[0x2];
};

// 0x3c bytes, as far as is known
struct S_00294844
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
};

// 0x3c bytes, as far as is known
struct S_00294954
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
};

// 0x3c bytes, as far as is known
struct S_00294AC8
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
};

// 0x3c bytes, as far as is known
struct S_00294C0C
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
};

// 0x50 bytes, as far as is known
struct S_00294DC0
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
    u8 unk3C[0x11];
    u8 unk4D; // 4D
    u8 unk4E[0x2];
};

// 0x50 bytes, as far as is known
struct S_00294F30
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
    u8 unk3C[0x11];
    u8 unk4D; // 4D
    u8 unk4E[0x2];
};

// 0x50 bytes, as far as is known
struct S_002950F0
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
    u8 unk3C[0x11];
    u8 unk4D; // 4D
    u8 unk4E[0x2];
};

// 0x50 bytes, as far as is known
struct S_002952A4
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x1c];
    s32 unk38; // 38
    u8 unk3C[0x11];
    u8 unk4D; // 4D
    u8 unk4E[0x2];
};

// 0x4 bytes, as far as is known
struct S_00295500_A78
{
    u8 unk0[0x4];
};

// Writes a picture with its Exif data and, in an MPO file, the MPF data. It lies in the work buffer that the caller gives, with the index entries and image IDs behind it. mDsiSignature is the place in the output where the signature of a DSi picture belongs.
// 0xbd4 bytes, as far as is known
class nn::jpeg::ExifJpegEncoder : public nn::jpeg::JpegEncoder
{
public:
    bool encodeMpoPicture(void* output, u32 outputSize, void* picture, u32 width, u32 height, u32 quality, JpegSampling sampling, JpegPixelFormat format, bool hasThumbnail, nn::jpeg::EncodeParam* param); // 001FC4B0
    s32 encodePicture(void* output, u32 outputSize, void* picture, u32 width, u32 height, u32 quality, JpegSampling sampling, JpegPixelFormat format, bool hasThumbnail, nn::jpeg::EncodeParam* param); // 001FC5CC
    bool writeExif(); // 001FE368
    bool writeMpf(nn::jpeg::EncodeParam* param); // 001FED60
    void setExifTags(nn::jpeg::EncodeParam* param, bool hasThumbnail); // 001FF41C
    bool finishMpoPicture(s32 index); // 001FF76C
    s32 calcExifSize(); // 001FFC7C
    void clearExifTags(); // 00239444
    void clearMpIndexTags(); // 002954A8
    void clearMpAttributeTags(); // 00295500

    bool mIsMpo; // 69C
    bool mHasThumbnail; // 69D
    bool mIsExifLittleEndian; // 69E
    bool mIsMpfLittleEndian; // 69F
    s32 mThumbnailPosition; // 6A0
    s32 mExifIfdOffset; // 6A4
    s32 mInteroperabilityIfdOffset; // 6A8
    s32 mGpsIfdOffset; // 6AC
    s32 mExifWidth; // 6B0
    s32 mExifHeight; // 6B4
    s32 mThumbnailOffset; // 6B8
    s32 mThumbnailSize; // 6BC
    u8* mDsiSignature; // 6C0
    nn::jpeg::IfdInfo mExifIfds[6]; // 6C4
    nn::jpeg::EncodedTag mExifTags[69]; // 724
    u8* mMpEntries; // A60
    const char* mImageUids; // A64
    s32 mMaxPictureNum; // A68
    JpegMpType mMpType; // A6C
    JpegMpType mFirstMpType; // A70
    u32 mPictureNum; // A74
    u32 mWrittenPictureNum; // A78
    u8* mMpIndexSegment; // A7C
    s32 mMpIndexSize; // A80
    u8 unkA84[0x4];
    u16 mDependentImage1; // A88
    u16 mDependentImage2; // A8A
    bool mIsDependentParent; // A8C
    bool mIsDependentChild; // A8D
    bool mIsRepresentative; // A8E
    bool mHasRepresentative; // A8F
    bool mHasImageUids; // A90
    bool mHasTotalFrameNum; // A91
    bool mIsBaselinePrimary; // A92
    bool mHasLargeThumbnailSize; // A93
    s32 mNumberOfImages; // A94
    s32 mTotalFrameNum; // A98
    s32 mIndividualImageNum; // A9C
    s32 mBaseViewpointNum; // AA0
    nn::jpeg::IfdInfo mMpIndexIfds[2]; // AA4
    nn::jpeg::IfdInfo mMpAttributeIfd; // AC4
    nn::jpeg::EncodedTag mMpfTags[20]; // AD4
    u8* mPictureStart; // BC4
    s32 mExifEnd; // BC8
    u8* mImageStart; // BCC
    s32 mImageSize; // BD0
};

void* allocFromHeap(u32 size, sead::Heap* heap, s32 alignment); // 002933C8
namespace nn { namespace srv { s32 registerNotificationHandler(nn::srv::NotificationHandler* handler, u32 notificationId); } } // 00293410
void nninitSystem(); // 00293474
namespace nn { namespace os { void initialize(); } } // 00293478
CLocale* __rt_locale(); // 00293490
s32 _printf_longlong_dec(PrintfState* state, s32 conversion, va_list args); // 0029349C
s32 _printf_int_dec(PrintfState* state, s32 conversion, void* args); // 00293550
s32 _printf_fp(PrintfState* state, s32 conversion, void* args); // 00293604
void func_00293608(); // 00293608
namespace nn { namespace svc { s32 ExitProcess(); } } // 0029360C

extern nn::srv::NotificationHandlerLink* sSrvNotificationHandlers;
