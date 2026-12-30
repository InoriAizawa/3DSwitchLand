/// A block's coefficients are written in this order: from the low frequencies to the high ones.
static const u8 sZigzagOrder[64] = {
    0,  1,  8,  16, 9,  2,  3,  10, 17, 24, 32, 25, 18, 11, 4,  5,
    12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6,  7,  14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63,
};

/// How many bits a coefficient takes.
static inline s32 getBitSize(s32 value)
{
    return 32 - clz(value < 0 ? -value : value);
}

/// Adds bits to the stream and writes the bytes that are full. A 0xFF gets a 0 behind it, so that it isn't taken for a marker.
/// Returns false when the output is full.
static inline bool writeBits(nn::jpeg::BitWriter* writer, u32 value, s32 size)
{
    s32 freeBits = writer->mBitCount - size;
    u32 bits = writer->mBits | value << freeBits;
    u8* position = writer->mPosition;
    for (s32 i = 0; i < 2 && freeBits <= 24; i++) {
        u32 byte = bits >> 24;
        bits <<= 8;
        *position++ = byte;
        freeBits += 8;
        if (position >= writer->mOutputLast) return false;
        if (byte == 0xFF) *position++ = bits;
    }
    writer->mBitCount = freeBits;
    writer->mBits = bits;
    writer->mPosition = position;
    return true;
}

/// Writes a value's code and behind it the value's own bits. A negative one is written less 1.
static inline bool writeCode(nn::jpeg::BitWriter* writer, const u8* sizes, const u32* codes, s32 symbol, s32 value, s32 size)
{
    s32 codeSize = sizes[symbol];
    if (!writeBits(writer, codes[symbol] & ~(0xFFFFFFFF << codeSize), codeSize)) return false;
    if (size == 0) return true;
    return writeBits(writer, (value < 0 ? value - 1 : value) & ~(0xFFFFFFFF << size), size);
}

bool nn::jpeg::JpegEncoder::encodeBlock(nn::jpeg::EncoderComponent* component)
{
    nn::jpeg::BitWriter* writer = (nn::jpeg::BitWriter*)&mBitCount;
    const nn::jpeg::HuffmanCodes* dcTable = component->mDcTable;
    s32 dc = component->mCoefs[0];
    s32 difference = dc - component->mLastDc;
    component->mLastDc = dc;
    mComponent = component;
    mAcSizes = component->mAcTable->mSizes;
    mAcCodes = component->mAcTable->mCodes;
    s32 size = getBitSize(difference);
    if (!writeCode(writer, dcTable->mSizes, dcTable->mCodes, size, difference, size)) return false;

    s32 zeroNum = 0;
    for (s32 i = 1; i < 64; i++) {
        s32 coef = component->mCoefs[sZigzagOrder[i]];
        if (coef == 0) {
            zeroNum++;
            continue;
        }
        for (; zeroNum >= 16; zeroNum -= 16) {
            if (!writeCode(writer, mAcSizes, mAcCodes, 0xF0, 0, 0)) return false;              // 16 zeros
        }
        size = getBitSize(coef);
        if (!writeCode(writer, mAcSizes, mAcCodes, size | zeroNum << 4, coef, size)) return false;
        zeroNum = 0;
    }
    if (zeroNum == 0) return true;
    return writeCode(writer, mAcSizes, mAcCodes, 0, 0, 0);                                      // the end of the block
}
