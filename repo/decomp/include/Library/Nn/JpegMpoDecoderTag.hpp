#pragma once

#include "Library/Nn/DecodeParam.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Types.hpp"

namespace nn { namespace jpeg { class JpegDecoder; } }
namespace nn { namespace jpeg { class JpegMpoDecoder; } }
namespace nn { namespace jpeg { class MpIndex; } }
namespace nn { namespace jpeg { class MpfSegmentPlace; } }

// What the program uses to decode JPEG and MPO pictures.
// 0x10 bytes, as far as is known
class nn::jpeg::JpegMpoDecoder
{
public:
    bool initialize(void* workBuffer, u32 size); // 001FBC30
    s32 startJpegDecoder(void* output, u32 outputSize, void* data, u32 dataSize, s32 maxWidth, s32 maxHeight, JpegPixelFormat format, bool isThumbnail); // 001FBC8C
    static s32 getWorkBufferSize(); // 001FBD40
    s32 startJpegDecoderShrink(void* output, u32 outputSize, void* data, u32 dataSize, s32 maxWidth, s32 maxHeight, JpegPixelFormat format, bool isThumbnail, s32 shrinkShift); // 001FBD4C
    bool readHeader(void* data, u32 dataSize, bool isThumbnail); // 0021DF20
    s32 getWidth(); // 0021DEF4
    s32 getHeight(); // 0021DEC0
    bool findMpfSegment(nn::jpeg::MpfSegmentPlace* place, void* data, u32 dataSize); // 00218BA4
    bool readMpIndex(nn::jpeg::MpIndex* mpIndex, void* data, u32 dataSize); // 00218DA4
    void* getUserData(s32 index); // 00212160
    u32 getUserDataSize(s32 index); // 003386B4
    s32 getDateTime(const char* dateTime, s32 a2, s32 a3); // 00338688

    nn::jpeg::JpegDecoder* mDecoder; // 0
    bool mIsInitialized; // 4
    u8 unk5[0x3];
    nn::jpeg::DecodeParam mParam; // 8
};
