enum JpegMarker
{
    cJpegMarker_Start = 0xFF,
    cJpegMarker_BaselineFrame = 0xC0,
    cJpegMarker_ExtendedFrame = 0xC1,
    cJpegMarker_HuffmanTables = 0xC4,
    cJpegMarker_StartOfImage = 0xD8,
    cJpegMarker_EndOfImage = 0xD9,
    cJpegMarker_StartOfScan = 0xDA,
    cJpegMarker_QuantTables = 0xDB,
    cJpegMarker_RestartInterval = 0xDD,
    cJpegMarker_App1 = 0xE1,        // Exif
    cJpegMarker_App2 = 0xE2,        // Multi-Picture Format
};

// What was found of a picture so far (mFoundParts, mRequiredParts).
enum JpegPart
{
    cJpegPart_Frame = 0x1,
    cJpegPart_LumaDcTable = 0x10,
    cJpegPart_ChromaDcTable = 0x20,
    cJpegPart_LumaAcTable = 0x40,
    cJpegPart_ChromaAcTable = 0x80,
    cJpegPart_HuffmanTables = 0xF0,
    cJpegPart_QuantTables = 0x1000,
    cJpegPart_Picture = 0x10000,
};

enum { cJpegFlag_StandardHuffmanTables = 0x1 };
enum { cQuantTableNum = 3, cBlockSize = 64 };
enum { cHuffmanCodeSizeMax = 16, cHuffmanCodeNumMax = 256, cShortCodeSizeMax = 8 };

// The two parts of a Huffman table in mHuffmanTables; first those of this kind for all four tables...
struct HuffmanSymbols
{
    u8 mCodeNums[cHuffmanCodeSizeMax + 1];                              // for each size
    u8 mPadding[3];
    u8 mSymbols[cHuffmanCodeNumMax];                                    // only 16 for the tables of the first coefficient
};

// ... and then those of this kind.
struct HuffmanSearch
{
    s32 mFirstCodes[cHuffmanCodeSizeMax + 1];                           // for each size
    s32 mLastCodes[cHuffmanCodeSizeMax + 2];
    u16 mFirstIndices[cHuffmanCodeSizeMax + 1];
    u8 mShortSizes[1 << cShortCodeSizeMax];                             // for each value of the next eight bits
    u8 mShortSymbols[1 << cShortCodeSizeMax];
};

enum
{
    cHuffmanSymbolsOffset_Ac = 0x24,
    cHuffmanSymbolsOffset_Chroma = 0x138,
    cHuffmanSearchOffset = 0x270,
    cHuffmanSearchOffset_Ac = sizeof(HuffmanSearch),
    cHuffmanSearchOffset_Chroma = 2 * sizeof(HuffmanSearch),
    cHuffmanTablesSize = 0x1800,
    // of the last table's symbols for short codes
    cLastShortSymbolsOffset = cHuffmanSearchOffset + 3 * sizeof(HuffmanSearch) + 0x1AE,
};

static bool failDecoding(nn::jpeg::JpegDecoder* decoder, JpegError error)
{
    if (decoder->mError == cJpegError_None) decoder->mError = error;
    return false;
}

static u32 readBigEndian16(const u8* data)
{
    return data[0] << 8 | data[1];
}

static s32 alignToFormat(s32 size, JpegPixelFormat format, bool isWidth)
{
    switch (format) {
    case cJpegPixelFormat_Yuyv422:
        return isWidth ? size + 1 & ~1 : size;
    case cJpegPixelFormat_Rgb565:
    case cJpegPixelFormat_Rgb888:
    case cJpegPixelFormat_Rgba8888:
    case cJpegPixelFormat_Bgr888:
    case cJpegPixelFormat_Abgr8888:
        return size;
    case cJpegPixelFormat_Rgb565Block8:
    case cJpegPixelFormat_Bgr888Block8:
    case cJpegPixelFormat_Abgr8888Block8:
        return size + 7 & ~7;
    default:
        return 0;
    }
}

static bool chooseMcuWriter(nn::jpeg::JpegDecoder* decoder)
{
    // The tables' first entry is for a sampling of 1 by 1.
    const s32 index = decoder->mPixelFormat * 4 + decoder->mSamplingV * 2 + decoder->mSamplingH;
    decoder->mWriteMcu = NULL;
    const bool isWhole = (decoder->mWidth & decoder->mMcuWidth - 1) == 0 && (decoder->mHeight & decoder->mMcuHeight - 1) == 0;
    if (isWhole) decoder->mWriteMcu = sWriteMcuFunctions[index];
    if (decoder->mWriteMcu == NULL) {
        decoder->mWriteMcu = sWriteMcuClippedFunctions[index];
        if (decoder->mWriteMcu == NULL) return failDecoding(decoder, cJpegError_Internal);
    }
    if (decoder->mShrinkShift != 0) {
        decoder->mWriteMcu = sWriteMcuShrunkFunctions[index];
        if (decoder->mWriteMcu == NULL) return failDecoding(decoder, cJpegError_Internal);
    }
    return true;
}

// The picture's size and how its colors are stored.
static bool readFrame(nn::jpeg::JpegDecoder* decoder, u32 segmentSize)
{
    const u8* segment = &decoder->mData[decoder->mPosition];
    decoder->mHeight = readBigEndian16(&segment[3]);
    decoder->mWidth = readBigEndian16(&segment[5]);
    const u8 sampling = segment[9];
    decoder->mPosition += segmentSize;
    if (decoder->mIsHeaderOnly) return true;

    if (sampling != 0x11 && sampling != 0x21 && sampling != 0x12 && sampling != 0x22) return failDecoding(decoder, cJpegError_UnsupportedSampling);
    decoder->mSamplingH = sampling >> 4;
    decoder->mSamplingV = sampling & 0xF;
    decoder->mMcuWidth = (sampling >> 4) * 8;
    decoder->mMcuHeight = (sampling & 0xF) * 8;

    const s32 width = decoder->mWidth;
    const s32 height = decoder->mHeight;
    if (width == 0 || height == 0 || width > decoder->mMaxWidth || height > decoder->mMaxHeight) return failDecoding(decoder, cJpegError_PictureTooLarge);
    if (decoder->mRequiredWidth != 0 && decoder->mRequiredWidth != width) return failDecoding(decoder, cJpegError_WrongSize);
    if (decoder->mRequiredHeight != 0 && decoder->mRequiredHeight != height) return failDecoding(decoder, cJpegError_WrongSize);

    const s32 roundUp = lsl(1, decoder->mShrinkShift) - 1;
    const u32 outputWidth = alignToFormat(asr(width + roundUp, decoder->mShrinkShift), decoder->mPixelFormat, true);
    const u32 outputHeight = alignToFormat(asr(height + roundUp, decoder->mShrinkShift), decoder->mPixelFormat, false);
    if ((u32)decoder->mStride < outputWidth) decoder->mStride = outputWidth;
    if ((u32)decoder->mOutputHeight < outputHeight) decoder->mOutputHeight = outputHeight;
    const u32 outputSize = nn::jpeg::calcPictureSize(decoder->mStride, decoder->mOutputHeight, decoder->mPixelFormat);
    if (outputSize > decoder->mOutputSize) return failDecoding(decoder, cJpegError_Internal);

    if (decoder->mSamplingH == 0 || decoder->mSamplingH > 2 || decoder->mSamplingV == 0 || decoder->mSamplingV > 2) return failDecoding(decoder, cJpegError_UnsupportedSampling);
    decoder->mLumaBlockNum = decoder->mSamplingH * decoder->mSamplingV;
    if (!chooseMcuWriter(decoder)) return false;
    decoder->mFoundParts |= cJpegPart_Frame;
    decoder->mRequiredParts |= cJpegPart_Picture;
    return true;
}

// Gives each symbol its code: they count up, and get a bit longer where the next size starts.
static bool makeHuffmanCodes(nn::jpeg::JpegDecoder* decoder, const HuffmanSymbols* table)
{
    s32 num = 0;
    for (s32 size = 1; size <= cHuffmanCodeSizeMax; size++) {
        for (s32 i = 1; i <= table->mCodeNums[size] && num <= cHuffmanCodeNumMax; i++) decoder->mHuffmanSizes[num++] = size;
    }
    if (num > cHuffmanCodeNumMax) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
    decoder->mHuffmanSizes[num] = 0;

    s32 code = 0;
    s32 index = 0;
    for (s32 size = decoder->mHuffmanSizes[0]; decoder->mHuffmanSizes[index] != 0; size++) {
        while (decoder->mHuffmanSizes[index] == size) {
            decoder->mHuffmanCodes[index++] = code++;
            if (index > cHuffmanCodeNumMax) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
        }
        code <<= 1;
    }
    return true;
}

static bool makeHuffmanSearch(nn::jpeg::JpegDecoder* decoder, HuffmanSearch* search, const HuffmanSymbols* table)
{
    s32 index = 0;
    for (s32 size = 1; size <= cHuffmanCodeSizeMax; size++) {
        if (table->mCodeNums[size] == 0) {
            search->mLastCodes[size] = -1;
            continue;
        }
        search->mFirstIndices[size] = index;
        search->mFirstCodes[size] = decoder->mHuffmanCodes[index];
        index += table->mCodeNums[size];
        if (index > cHuffmanCodeNumMax) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
        search->mLastCodes[size] = decoder->mHuffmanCodes[index - 1];
    }
    search->mLastCodes[cHuffmanCodeSizeMax + 1] = 0xFFFFF;              // no code is above it: a search ends here
    return true;
}

// Short codes are looked up with the next eight bits, whatever follows the code.
static bool makeShortHuffmanCodes(nn::jpeg::JpegDecoder* decoder, HuffmanSearch* search, const HuffmanSymbols* table)
{
    const s32 sizesOffset = search->mShortSizes - decoder->mHuffmanTables;
    const s32 symbolsOffset = search->mShortSymbols - decoder->mHuffmanTables;
    s32 index = 0;
    for (s32 size = 1; size <= cShortCodeSizeMax; size++) {
        for (s32 i = 1; i <= table->mCodeNums[size]; i++, index++) {
            if (index > cHuffmanCodeNumMax) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
            const s32 num = 1 << cShortCodeSizeMax - size;
            const s32 first = decoder->mHuffmanCodes[index] << cShortCodeSizeMax - size;
            if (first + cLastShortSymbolsOffset < 0 || first + num - 1 + cLastShortSymbolsOffset >= cHuffmanTablesSize) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
            for (s32 entry = first; entry < first + num; entry++) {
                if (sizesOffset + entry < 0 || symbolsOffset + entry >= cHuffmanTablesSize) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
                decoder->mHuffmanTables[sizesOffset + entry] = size;
                decoder->mHuffmanTables[symbolsOffset + entry] = table->mSymbols[index];
            }
        }
    }
    return true;
}

static bool readHuffmanTables(nn::jpeg::JpegDecoder* decoder, u32 segmentSize)
{
    const u8* data = decoder->mData;
    u32 position = decoder->mPosition + 2;
    if (position >= decoder->mDataSize) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
    decoder->mPosition += segmentSize;
    while (position < decoder->mPosition) {
        if (position + 1 + cHuffmanCodeSizeMax >= decoder->mDataSize) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
        const u8 id = data[position++];
        const bool isChroma = (id & 0x1) != 0;
        const bool isAc = (id & 0x10) != 0;
        HuffmanSymbols* table = (HuffmanSymbols*)&decoder->mHuffmanTables[(isChroma ? cHuffmanSymbolsOffset_Chroma : 0) + (isAc ? cHuffmanSymbolsOffset_Ac : 0)];
        HuffmanSearch* search = (HuffmanSearch*)&decoder->mHuffmanTables[cHuffmanSearchOffset + (isChroma ? cHuffmanSearchOffset_Chroma : 0) + (isAc ? cHuffmanSearchOffset_Ac : 0)];

        s32 symbolNum = 0;
        table->mCodeNums[0] = 0;
        for (s32 size = 1; size <= cHuffmanCodeSizeMax; size++) {
            table->mCodeNums[size] = data[position++];
            symbolNum += table->mCodeNums[size];
        }
        if (position + symbolNum >= decoder->mDataSize) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
        for (s32 i = 0; i < symbolNum; i++) table->mSymbols[i] = data[position++];

        if (!makeHuffmanCodes(decoder, table)) return false;
        if (!makeHuffmanSearch(decoder, search, table)) return false;
        if (!makeShortHuffmanCodes(decoder, search, table)) return false;

        switch (id) {
        case 0x00:
            decoder->mFoundParts |= cJpegPart_LumaDcTable;
            break;
        case 0x01:
            decoder->mFoundParts |= cJpegPart_ChromaDcTable;
            break;
        case 0x10:
            decoder->mFoundParts |= cJpegPart_LumaAcTable;
            break;
        case 0x11:
            decoder->mFoundParts |= cJpegPart_ChromaAcTable;
            break;
        default:
            return failDecoding(decoder, cJpegError_Internal);
        }
    }
    return true;
}

// What each coefficient is multiplied with, together with what the transformation of a block leaves out.
static bool readQuantTables(nn::jpeg::JpegDecoder* decoder, u32 segmentSize)
{
    const u8* data = decoder->mData;
    u32 position = decoder->mPosition + 2;
    decoder->mPosition += segmentSize;
    while (position < decoder->mPosition) {
        const u8 info = data[position];
        const u32 id = info & 0xF;
        if (id >= cQuantTableNum) return failDecoding(decoder, cJpegError_BrokenQuantTable);
        position++;
        s16* table = decoder->mQuantTables[id];
        if ((info & 0xF0) != 0) {
            if (position + 2 * cBlockSize >= decoder->mDataSize) return failDecoding(decoder, cJpegError_QuantTableCutOff);
            for (s32 i = 0; i < cBlockSize; i++, position += 2) table[sQuantTablePositions[i]] = ((s32)readBigEndian16(&data[position]) * sIdctScales[i] * 0x20 + 0x8000) >> 16;
        } else {
            if (position + cBlockSize >= decoder->mDataSize) return failDecoding(decoder, cJpegError_QuantTableCutOff);
            for (s32 i = 0; i < cBlockSize; i++, position++) table[sQuantTablePositions[i]] = (data[position] * sIdctScales[i] + 0x400) >> 11;
        }
    }
    decoder->mFoundParts |= cJpegPart_QuantTables;
    return true;
}

// After each interval the picture's data starts anew at a whole byte, behind a marker.
static void restartScan(nn::jpeg::JpegDecoder* decoder)
{
    decoder->mRestartCounter = decoder->mRestartInterval;
    decoder->finishBits();
    if (decoder->mFreeBits > 7) decoder->mPosition -= decoder->mLastByte == cJpegMarker_Start ? 2 : 1;
    decoder->mPosition += 2;
    decoder->mFreeBits = 0;
    decoder->mLastDcs[2] = 0;
    decoder->mLastDcs[1] = 0;
    decoder->mLastDcs[0] = 0;
    decoder->startBits();
}

static bool decodeMcu(nn::jpeg::JpegDecoder* decoder)
{
    for (s32 i = 0; i < decoder->mLumaBlockNum; i++) {
        decoder->decodeBlock(0, &decoder->mLastDcs[0]);
        decoder->transformBlock(decoder->mLuma[i], 0);
    }
    decoder->decodeBlock(2, &decoder->mLastDcs[1]);
    decoder->transformBlock(decoder->mCb, cBlockSize);
    decoder->decodeBlock(2, &decoder->mLastDcs[2]);
    decoder->transformBlock(decoder->mCr, cBlockSize);
    return *(const s32*)&decoder->mError == 0;                          // mMcuError too, with one look
}

static bool decodeScan(nn::jpeg::JpegDecoder* decoder)
{
    enum { cScanHeadSize = 12 };

    if ((decoder->mFoundParts & cJpegPart_Picture) != 0) return failDecoding(decoder, cJpegError_BrokenScan);
    if ((decoder->mFoundParts & cJpegPart_Frame) == 0) return failDecoding(decoder, cJpegError_NoFrame);
    if ((decoder->mFoundParts & cJpegPart_QuantTables) == 0) return failDecoding(decoder, cJpegError_NoQuantTable);
    if ((cJpegPart_HuffmanTables & ~decoder->mFoundParts) != 0) {
        if ((decoder->mFlags & cJpegFlag_StandardHuffmanTables) == 0) return failDecoding(decoder, cJpegError_NoHuffmanTable);
        memcpy(decoder->mHuffmanTables, sStandardHuffmanTables, cHuffmanTablesSize);
    }
    if (decoder->mPosition + cScanHeadSize >= decoder->mDataSize) return failDecoding(decoder, cJpegError_BrokenScan);
    decoder->mPosition += cScanHeadSize;

    decoder->startBits();
    if (decoder->mWriteMcu == NULL) return failDecoding(decoder, cJpegError_Internal);
    for (s32 y = 0; y < decoder->mHeight; y += decoder->mMcuHeight) {
        for (s32 x = 0; x < decoder->mWidth; x += decoder->mMcuWidth) {
            if (decoder->mRestartInterval != 0 && --decoder->mRestartCounter == 0) restartScan(decoder);
            if (!decodeMcu(decoder)) {
                decoder->finishBits();
                if (decoder->mMcuError != 0) failDecoding(decoder, cJpegError_BrokenBlock);
                return false;
            }
            ((void (*)(nn::jpeg::JpegDecoder*, s32, s32))decoder->mWriteMcu)(decoder, x, y);
        }
    }
    decoder->finishBits();
    decoder->mFoundParts |= cJpegPart_Picture;
    return true;
}

// What went wrong is in mError.
void nn::jpeg::JpegDecoder::decode()
{
    const u8* data = mData;
    if (mPosition + 2 >= mDataSize || data[mPosition] != cJpegMarker_Start || data[mPosition + 1] != cJpegMarker_StartOfImage) {
        failDecoding(this, cJpegError_NoJpeg);
        return;
    }
    mPosition += 2;

    bool isInThumbnail = false;
    mRestartCounter = 0;
    mRestartInterval = 0;
    while (mPosition + 1 < mDataSize) {
        if (data[mPosition++] != cJpegMarker_Start) continue;
        const u8 marker = data[mPosition++];
        if (marker == cJpegMarker_EndOfImage) break;
        if (mPosition + 1 >= mDataSize) {
            failDecoding(this, cJpegError_SegmentCutOff);
            return;
        }
        const u32 segmentSize = readBigEndian16(&data[mPosition]);

        // The thumbnail is a whole picture inside the Exif data.
        if (marker == cJpegMarker_StartOfImage && !isInThumbnail) {
            if (mIsThumbnail) {
                isInThumbnail = true;
                mFoundParts = 0;
                mRequiredParts = 0;
                mRestartCounter = 0;
                mRestartInterval = 0;
            }
            continue;
        }
        if (marker == cJpegMarker_App1 && !isInThumbnail && !mHasExif) {
            mHasExif = true;
            if (!readExif(segmentSize)) {
                failDecoding(this, cJpegError_BrokenExif);
                return;
            }
            continue;
        }
        if (marker == cJpegMarker_App2 && !isInThumbnail) {
            if (!readMpf(segmentSize)) {
                failDecoding(this, cJpegError_BrokenMpf);
                return;
            }
            mPosition += segmentSize;
            continue;
        }

        if (marker == cJpegMarker_StartOfScan) {
            if (mIsHeaderOnly) {
                if (mIsThumbnail && !isInThumbnail) failDecoding(this, cJpegError_NoThumbnail);
                return;
            }
            if (!decodeScan(this)) return;
            break;
        }
        switch (marker) {
        case cJpegMarker_BaselineFrame:
        case cJpegMarker_ExtendedFrame:
            if (mPosition + 9 >= mDataSize) {
                failDecoding(this, cJpegError_BrokenFrame);
                return;
            }
            if (mIsThumbnail && !isInThumbnail) {
                failDecoding(this, cJpegError_NoThumbnail);
                return;
            }
            if (!readFrame(this, segmentSize)) return;
            break;
        case cJpegMarker_HuffmanTables:
            if (!readHuffmanTables(this, segmentSize)) return;
            break;
        case cJpegMarker_QuantTables:
            if (!readQuantTables(this, segmentSize)) return;
            break;
        case cJpegMarker_RestartInterval:
            if (mPosition + 3 >= mDataSize) {
                failDecoding(this, cJpegError_BrokenRestartInterval);
                return;
            }
            mRestartInterval = readBigEndian16(&data[mPosition + 2]);
            mRestartCounter = mRestartInterval + 1;
            mPosition += segmentSize;
            break;
        default:
            mPosition += segmentSize;
            break;
        }
    }

    if (mPosition > mDataSize) {
        failDecoding(this, cJpegError_PictureCutOff);
    } else if ((mFoundParts & cJpegPart_Picture) == 0) {
        failDecoding(this, cJpegError_NoScan);
    } else if ((mRequiredParts & ~mFoundParts) != 0) {
        failDecoding(this, cJpegError_MissingPart);
    }
}
