#include "Library/Nn/JpegMpEntry.hpp"

#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/JpegError.hpp"
#include "Library/Nn/JpegMpoDecoderTag.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Library/Nn/JpegWriteMcu.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Raw.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "Types.hpp"
#include <stdarg.h>

bool nn::jpeg::JpegMpoDecoder::findMpfSegment(nn::jpeg::MpfSegmentPlace* place, void* data, u32 dataSize)
{
    if (mIsInitialized) {
        nn::jpeg::JpegDecoder* decoder = mDecoder;
        if (decoder->setUp(NULL, 0, data, dataSize, 0, 0, cJpegPixelFormat_Yuyv422, false, true, &mParam)) {
            decoder->decode();
            if (decoder->mError == cJpegError_None) {
                u8* mpfSegment = decoder->mMpfSegment;
                if (!mpfSegment) {
                    decoder->mError = (JpegError)223;
                } else {
                    u8* p = &mpfSegment[(s32)data * -1];
                    u32 v4 = 0;
                    s32 segmentSize = rev16(field<u16>(mpfSegment, 0x2)) + 2;
                    s32 restSize = (s32)(dataSize - (s32)&mpfSegment[(s32)data * -1 + segmentSize]);
                    if ((u32)(s32)p != (u32)v4) {
                        p = (u8*)restSize;
                        v4 = 0;
                        if ((u32)(s32)p != (u32)v4) {
                            p = &mpfSegment[(s32)data * -1 + restSize];
                            v4 = dataSize;
                        }
                    }
                    if ((u32)(s32)p < (u32)v4) {
                        place->mFile = NULL;
                        place->mOffset = 0;
                        place->mEnd = NULL;
                        place->mRestSize = 0;
                        place->mOffset = (s32)&mpfSegment[(s32)data * -1];
                        place->mFile = (u8*)data;
                        place->mEnd = &decoder->mMpfSegment[segmentSize];
                        place->mRestSize = restSize;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool nn::jpeg::readMpEntry(nn::jpeg::MpEntry* outEntry, nn::jpeg::MpIndex* mpIndex, s32 index)
{
    if (mpIndex->mMpEntriesSize >= (u32)((index << 4) + 16)) {
        s32 entryOffset = (index << 4) + mpIndex->mMpEntriesOffset;
        if (mpIndex->mFileSize >= (u32)(entryOffset + 16)) {
            bool isLittleEndian = mpIndex->mIsLittleEndian;
            u8* entry = &mpIndex->mFile[entryOffset];
            s32 attribute = field<s32>(entry, 0x0);
            outEntry->mAttribute = isLittleEndian ? attribute & 0xFFFFFF | entry[3] << 0x18 : rev(attribute) & ~0xFF | entry[3];
            s32 size = field<s32>(entry, 0x4);
            outEntry->mSize = isLittleEndian ? size & 0xFFFFFF | entry[7] << 0x18 : rev(size) & ~0xFF | entry[7];
            s32 v4 = field<s32>(entry, 0x8);
            s32 imageOffset = isLittleEndian ? v4 & 0xFFFFFF | entry[11] << 0x18 : rev(v4) & ~0xFF | entry[11];
            outEntry->mOffset = imageOffset;
            if (imageOffset != 0) outEntry->mOffset = imageOffset + mpIndex->mTiffHeaderOffset;
            s32 dependentImage1 = field<u16>(entry, 0xC);
            if (!isLittleEndian) dependentImage1 = rev16(dependentImage1);
            outEntry->mDependentImage1 = dependentImage1;
            s32 dependentImage2 = field<u16>(entry, 0xE);
            if (!isLittleEndian) dependentImage2 = rev16(dependentImage2);
            outEntry->mDependentImage2 = dependentImage2;
            outEntry->mFile = mpIndex->mFile;
            return true;
        }
    }
    return false;
}

bool nn::jpeg::JpegMpoDecoder::readMpIndex(nn::jpeg::MpIndex* mpIndex, void* data, u32 dataSize)
{
    if (mIsInitialized) {
        nn::jpeg::JpegDecoder* decoder = mDecoder;
        if (decoder->setUp(NULL, 0, data, dataSize, 0, 0, cJpegPixelFormat_Yuyv422, false, true, &mParam)) {
            decoder->decode();
            if (decoder->mError == cJpegError_None) {
                if (decoder->mHasMpIndex) {
                    copy<7>(mpIndex, (void*)decoder->mMpInfo);
                    copy<5>(&mpIndex->mTiffHeaderOffset, &decoder->mMpInfo[28]);
                    return true;
                }
                decoder->mError = (JpegError)223;
            }
        }
    }
    return false;
}

s32 rp::formatPhotoString(const char* outString, const char* format, ...)
{
    const char* out = outString;
    va_list args;
    va_start(args, format);
    s32 length = _printf_char_common(format, &out, args, (void*)&putCharToBuffer);
    va_end(args);
    putCharToBuffer(0, &out);
    return length;
}

void PhotoInfo::setExtension(const char16* extension)
{
    rp::copyPhotoNameUpper(&mExtension[0], 4, extension);
}

void rp::copyPhotoNameUpper(const char* outName, s32 maxLength, const char16* name)
{
    s32 v5;
    s32 v6;
    al::getStringLength(name);
    s32 index = maxLength <= 0 ? 0 : maxLength & 1;
    for (s32 i = 0; i < index; i++) {
        s32 name2 = name[i];
        if ((u32)(name2 - 0x61) <= 0x19) name2 -= 32;
        ((char*)outName)[i] = name2;
        if ((s8)name2 == 0) return;
    }
    if (index < maxLength) {
        do {
            const char16* p = &name[index];
            s32 p2 = *p;
            if ((u32)(p2 - 0x61) <= 0x19) p2 -= 32;
            ((char*)outName)[index] = p2;
            if ((s8)p2 == 0) break;
            s32 p3 = p[1];
            if ((u32)(p3 - 0x61) <= 0x19) p3 -= 32;
            const char* p4 = &outName[index];
            s32 v4 = (s8)p3;
            v5 = v4;
            v6 = 0;
            if (v5 != v6) {
                index += 2;
                v5 = index;
                v6 = maxLength;
            }
            ((char*)p4)[1] = v4;
        } while (v5 < v6);
    }
}

void PhotoInfo::setExtension(const char* extension)
{
    rp::copyPhotoNameUpper(&mExtension[0], 4, extension);
}

void rp::copyPhotoNameUpper(const char* outName, s32 maxLength, const char* name)
{
    s32 v5;
    s32 v6;
    strlen(name);
    s32 index = maxLength <= 0 ? 0 : maxLength & 1;
    for (s32 i = 0; i < index; i++) {
        s32 name2 = (s8)name[i];
        if ((u32)(name2 - 0x61) <= 0x19) name2 -= 32;
        ((char*)outName)[i] = name2;
        if ((s8)name2 == 0) return;
    }
    if (index < maxLength) {
        do {
            s32 name3 = (s8)name[index];
            if ((u32)(name3 - 0x61) <= 0x19) name3 -= 32;
            ((char*)outName)[index] = name3;
            if ((s8)name3 == 0) break;
            s32 name4 = (s8)name[index + 1];
            if ((u32)(name4 - 0x61) <= 0x19) name4 -= 32;
            const char* p = &outName[index];
            s32 v4 = (s8)name4;
            v5 = v4;
            v6 = 0;
            if (v5 != v6) {
                index += 2;
                v5 = index;
                v6 = maxLength;
            }
            ((char*)p)[1] = v4;
        } while (v5 < v6);
    }
}
