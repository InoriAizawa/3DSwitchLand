#pragma once

#include "Library/Nn/JpegEncoderMcu.hpp"
#include "Library/Nn/JpegError.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Types.hpp"

namespace nn { namespace jpeg { class DecodeParam; } }
namespace nn { namespace jpeg { class JpegDecoder; } }
namespace nn { namespace jpeg { class TagData; } }

// Reads a baseline JPEG picture and its Exif and MPF data. It lies in the work buffer that the caller gives. There is a function for every pixel format and sampling that writes the decoded blocks to the output: a plain one, one that stops at the picture's edge (Clipped) and one that leaves out pixels to make the picture smaller (Shrunk). mMpInfo holds an MpIndex or an MpAttributes.
// 0x2370 bytes, as far as is known
class nn::jpeg::JpegDecoder
{
public:
    void writeYuyvMcu444(s32 x, s32 y); // 00233FA4
    void writeYuyvMcu422(s32 x, s32 y); // 00234000
    void writeYuyvMcu440(s32 x, s32 y); // 00234070
    void writeYuyvMcu420(s32 x, s32 y); // 002340E4
    void writeRgb565Mcu444(s32 x, s32 y); // 0023416C
    void writeRgb565Mcu422(s32 x, s32 y); // 0023424C
    void writeRgb565Mcu440(s32 x, s32 y); // 00234324
    void writeRgb565Mcu420(s32 x, s32 y); // 002343F8
    void writeRgb565BlockMcu444(s32 x, s32 y); // 0023450C
    void writeRgb565BlockMcu422(s32 x, s32 y); // 00234604
    void writeRgb565BlockMcu440(s32 x, s32 y); // 00234718
    void writeRgb565BlockMcu420(s32 x, s32 y); // 0023481C
    void writeRgb888Mcu444(s32 x, s32 y); // 0023495C
    void writeRgb888Mcu422(s32 x, s32 y); // 00234A38
    void writeRgb888Mcu440(s32 x, s32 y); // 00234B08
    void writeRgb888Mcu420(s32 x, s32 y); // 00234BE0
    void writeBgr888BlockMcu444(s32 x, s32 y); // 00234CF0
    void writeBgr888BlockMcu422(s32 x, s32 y); // 00234DE4
    void writeBgr888BlockMcu440(s32 x, s32 y); // 00234F34
    void writeBgr888BlockMcu420(s32 x, s32 y); // 0023503C
    void writeRgba8888Mcu444(s32 x, s32 y); // 00235198
    void writeRgba8888Mcu422(s32 x, s32 y); // 00235270
    void writeRgba8888Mcu440(s32 x, s32 y); // 00235338
    void writeRgba8888Mcu420(s32 x, s32 y); // 002353FC
    void writeAbgr8888BlockMcu444(s32 x, s32 y); // 0023550C
    void writeAbgr8888BlockMcu422(s32 x, s32 y); // 00235608
    void writeAbgr8888BlockMcu440(s32 x, s32 y); // 00235718
    void writeAbgr8888BlockMcu420(s32 x, s32 y); // 0023580C
    void writeBgr888Mcu444(s32 x, s32 y); // 00235948
    void writeBgr888Mcu422(s32 x, s32 y); // 00235A24
    void writeBgr888Mcu440(s32 x, s32 y); // 00235AF4
    void writeBgr888Mcu420(s32 x, s32 y); // 00235BCC
    void writeAbgr8888Mcu444(s32 x, s32 y); // 00235CDC
    void writeAbgr8888Mcu422(s32 x, s32 y); // 00235DBC
    void writeAbgr8888Mcu440(s32 x, s32 y); // 00235E84
    void writeAbgr8888Mcu420(s32 x, s32 y); // 00235F48
    void writeYuyvMcu444Clipped(s32 x, s32 y); // 00201510
    void writeYuyvMcu422Clipped(s32 x, s32 y); // 00201B98
    void writeYuyvMcu440Clipped(s32 x, s32 y); // 00201840
    void writeYuyvMcu420Clipped(s32 x, s32 y); // 00201F98
    void writeRgb565Mcu444Clipped(s32 x, s32 y); // 002031F8
    void writeRgb565Mcu422Clipped(s32 x, s32 y); // 00203448
    void writeRgb565Mcu440Clipped(s32 x, s32 y); // 002032F4
    void writeRgb565Mcu420Clipped(s32 x, s32 y); // 00203580
    void writeRgb565BlockMcu444Clipped(s32 x, s32 y); // 00294844
    void writeRgb565BlockMcu422Clipped(s32 x, s32 y); // 00294AC8
    void writeRgb565BlockMcu440Clipped(s32 x, s32 y); // 00294954
    void writeRgb565BlockMcu420Clipped(s32 x, s32 y); // 00294C0C
    void writeRgb888Mcu444Clipped(s32 x, s32 y); // 001FFDC4
    void writeRgb888Mcu422Clipped(s32 x, s32 y); // 00200274
    void writeRgb888Mcu440Clipped(s32 x, s32 y); // 001FFFF4
    void writeRgb888Mcu420Clipped(s32 x, s32 y); // 00200534
    void writeBgr888BlockMcu444Clipped(s32 x, s32 y); // 00203D70
    void writeBgr888BlockMcu422Clipped(s32 x, s32 y); // 0020403C
    void writeBgr888BlockMcu440Clipped(s32 x, s32 y); // 00203EA8
    void writeBgr888BlockMcu420Clipped(s32 x, s32 y); // 002041B0
    void writeRgba8888Mcu444Clipped(s32 x, s32 y); // 00201418
    void writeRgba8888Mcu422Clipped(s32 x, s32 y); // 00201A64
    void writeRgba8888Mcu440Clipped(s32 x, s32 y); // 00201708
    void writeRgba8888Mcu420Clipped(s32 x, s32 y); // 00201E0C
    void writeAbgr8888BlockMcu444Clipped(s32 x, s32 y); // 002939F8
    void writeAbgr8888BlockMcu422Clipped(s32 x, s32 y); // 00293CF4
    void writeAbgr8888BlockMcu440Clipped(s32 x, s32 y); // 00293B48
    void writeAbgr8888BlockMcu420Clipped(s32 x, s32 y); // 00293E70
    void writeBgr888Mcu444Clipped(s32 x, s32 y); // 001FFCC8
    void writeBgr888Mcu422Clipped(s32 x, s32 y); // 00200144
    void writeBgr888Mcu440Clipped(s32 x, s32 y); // 001FFEBC
    void writeBgr888Mcu420Clipped(s32 x, s32 y); // 002003A8
    void writeAbgr8888Mcu444Clipped(s32 x, s32 y); // 00201320
    void writeAbgr8888Mcu422Clipped(s32 x, s32 y); // 00201930
    void writeAbgr8888Mcu440Clipped(s32 x, s32 y); // 002015D0
    void writeAbgr8888Mcu420Clipped(s32 x, s32 y); // 00201C80
    void writeYuyvMcu444Shrunk(s32 x, s32 y); // 00202364
    void writeYuyvMcu422Shrunk(s32 x, s32 y); // 00202BB0
    void writeYuyvMcu440Shrunk(s32 x, s32 y); // 0020276C
    void writeYuyvMcu420Shrunk(s32 x, s32 y); // 0020308C
    void writeRgb565Mcu444Shrunk(s32 x, s32 y); // 00203718
    void writeRgb565Mcu422Shrunk(s32 x, s32 y); // 00203A04
    void writeRgb565Mcu440Shrunk(s32 x, s32 y); // 00203868
    void writeRgb565Mcu420Shrunk(s32 x, s32 y); // 00203B94
    void writeRgb565BlockMcu444Shrunk(s32 x, s32 y); // 00294DC0
    void writeRgb565BlockMcu422Shrunk(s32 x, s32 y); // 002950F0
    void writeRgb565BlockMcu440Shrunk(s32 x, s32 y); // 00294F30
    void writeRgb565BlockMcu420Shrunk(s32 x, s32 y); // 002952A4
    void writeRgb888Mcu444Shrunk(s32 x, s32 y); // 002007FC
    void writeRgb888Mcu422Shrunk(s32 x, s32 y); // 00200DEC
    void writeRgb888Mcu440Shrunk(s32 x, s32 y); // 00200ACC
    void writeRgb888Mcu420Shrunk(s32 x, s32 y); // 00201148
    void writeBgr888BlockMcu444Shrunk(s32 x, s32 y); // 0020439C
    void writeBgr888BlockMcu422Shrunk(s32 x, s32 y); // 00293614
    void writeBgr888BlockMcu440Shrunk(s32 x, s32 y); // 00204538
    void writeBgr888BlockMcu420Shrunk(s32 x, s32 y); // 002937E0
    void writeRgba8888Mcu444Shrunk(s32 x, s32 y); // 00202218
    void writeRgba8888Mcu422Shrunk(s32 x, s32 y); // 00202A2C
    void writeRgba8888Mcu440Shrunk(s32 x, s32 y); // 002025DC
    void writeRgba8888Mcu420Shrunk(s32 x, s32 y); // 00202EBC
    void writeAbgr8888BlockMcu444Shrunk(s32 x, s32 y); // 0029406C
    void writeAbgr8888BlockMcu422Shrunk(s32 x, s32 y); // 0029441C
    void writeAbgr8888BlockMcu440Shrunk(s32 x, s32 y); // 0029421C
    void writeAbgr8888BlockMcu420Shrunk(s32 x, s32 y); // 0029460C
    void writeBgr888Mcu444Shrunk(s32 x, s32 y); // 002006C8
    void writeBgr888Mcu422Shrunk(s32 x, s32 y); // 00200C68
    void writeBgr888Mcu440Shrunk(s32 x, s32 y); // 00200948
    void writeBgr888Mcu420Shrunk(s32 x, s32 y); // 00200F78
    void writeAbgr8888Mcu444Shrunk(s32 x, s32 y); // 002020CC
    void writeAbgr8888Mcu422Shrunk(s32 x, s32 y); // 002028A8
    void writeAbgr8888Mcu440Shrunk(s32 x, s32 y); // 0020244C
    void writeAbgr8888Mcu420Shrunk(s32 x, s32 y); // 00202CEC
    bool readExif(s32 size); // 001FDCE0
    bool readMpf(s32 size); // 001FE5D8
    void startBits(); // 00233590
    void finishBits(); // 002335E0
    bool setUp(void* output, u32 outputSize, void* data, u32 dataSize, s32 maxWidth, s32 maxHeight, JpegPixelFormat format, bool isThumbnail, bool isHeaderOnly, nn::jpeg::DecodeParam* param); // 0023A84C
    void transformBlock(u8* output, s32 quantTableStart); // 00233A74
    void decodeBlock(s32 tableId, s16* lastDc); // 00233614
    static bool getUserData(nn::jpeg::TagData* tagData, nn::jpeg::JpegDecoder* decoder, s32 index); // 002165D0
    void decode(); // 002397A0

    u8* mData; // 0
    u32 mDataSize; // 4
    u32 mOutputSize; // 8
    s32 mRestartCounter; // C
    s32 mRestartInterval; // 10
    u8* mOutput; // 14
    u16 mWidth; // 18
    u16 mHeight; // 1A
    u16 mMaxWidth; // 1C
    u16 mMaxHeight; // 1E
    u16 mRequiredWidth; // 20
    u16 mRequiredHeight; // 22
    s16 mLastDcs[3]; // 24
    s8 mFreeBits; // 2A
    u8 mLastByte; // 2B
    u8 mSamplingH; // 2C
    u8 mSamplingV; // 2D
    u8 mMcuWidth; // 2E
    u8 mMcuHeight; // 2F
    u8 mLumaBlockNum; // 30
    u8 unk31[0x1];
    bool mHasMpIndex; // 32
    bool mHasMpAttributes; // 33
    u8* mMpfSegment; // 34
    s32 mStride; // 38
    s32 mOutputHeight; // 3C
    void* mWriteMcu; // 40
    JpegError mError; // 44
    u8 mMcuError; // 45
    u8 unk46[0x2];
    JpegPixelFormat mPixelFormat; // 48
    bool mIsExifLittleEndian; // 49
    bool mHasExif; // 4A
    bool mIsHeaderOnly; // 4B
    bool mIsThumbnail; // 4C
    u8 mShrinkShift; // 4D
    u8 unk4E[0x2];
    u32 mLeftBits; // 50
    u32 mPosition; // 54
    u8* mDataLast; // 58
    u32 mFoundParts; // 5C
    u32 mRequiredParts; // 60
    u32 mFlags; // 64
    u8* mTiffHeader; // 68
    u8* mBitPosition; // 6C
    u32 mBits; // 70
    s32 mRowSizes[3]; // 74
    s16 mQuantTables[3][64]; // 80
    s16 mCoefs[64]; // 200
    u8 unk280[0x100];
    u8 mCb[64]; // 380
    u8 mCr[64]; // 3C0
    u8 mLuma[4][64]; // 400
    u8 mHuffmanTables[6144]; // 500
    u16 mHuffmanCodes[257]; // 1D00
    s8 mHuffmanSizes[257]; // 1F02
    u8 unk2003[0x1];
    nn::jpeg::DecodedTag mExifTags[48]; // 2004
    nn::jpeg::DecodedTag mMpfTags[15]; // 2244
    u8 mMpInfo[120]; // 22F8
};
