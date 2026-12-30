#include "Library/Sead/TextStreamFormat.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Sead/BinaryStreamFormat.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sead/MutexTypes.hpp"
#include "Library/Sead/S_00426020.hpp"
#include "Library/Sead/StringUtilParseU64.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003D9F7C[];

void sead::Mutex::unlock()
{
    s32 v2;
    s32 result = svc<0x14, 0x1>(v2, mHandle.mValue);
    if ((s32)((u32)result >> 0x1F) == 0) return;
    nn::err::handleFailedResult(result);
}

void sead::TextStreamFormat::readText_(sead::StreamSrc* src)
{
    s32 readCharacter[3];
    s32 string[3];
    sead::FixedSafeString<1024>* fixedSafeString;
    s8 trailByte;
    sead::FixedSafeString<1024>* fixedSafeString2;
    s32 length = 0;
    s32 commentEnd = 0;
    s32 isQuoted = 0;
    s32 isMultiByte = 0;
    data_00426020->unk0 = 0;
    field<s32>(readCharacter, 0x8) = (s32)data_003D9C3C;
    for (;;) {
        s32 readNum = vcall<s32>(src, 0x0, (s32)readCharacter, 1);
        if (readNum == 0) break;
        if (commentEnd != 0) {
            s8 commentCharacter = field<s8>(readCharacter, 0x0);
            if ((u32)((u8)commentCharacter - 0x81) <= 0x1E || (u32)((u8)commentCharacter - 0xE0) <= 0xF) {
                s32 v8 = vcall<s32>(src, 0x0, (s32)readCharacter, 1);
                if (v8 != 0) continue;
                break;
            }
            if (commentCharacter != commentEnd) {
                if (commentEnd != 0x2F) continue;
                commentEnd = 0x2A;
                continue;
            }
            if (commentEnd == 0x2A) {
                commentEnd = 0x2F;
                continue;
            }
            commentEnd = 0;
            field<u8>(readCharacter, 0x0) = *(mDelimiter.mBufferSize - 1 >= 0 ? mDelimiter.mStringTop : &cEmptyString[0]);
        }
        if (isQuoted == 0) {
            if (length == 0 && field<u8>(readCharacter, 0x0) == 0x22) {
                isQuoted = 1;
                continue;
            }
            s8 character = field<s8>(readCharacter, 0x0);
            bool v11 = mDelimiter.include(field<s8>(readCharacter, 0x0));
            s32 isDelimiter = v11 ? 1 : 0;
            if ((isDelimiter - 1 & character) == 0) {
                if (data_00426020->unk0 == 0) continue;
                break;
            }
            sTextWorkBuffer.append(character);
            u8 v13 = field<u8>(readCharacter, 0x0);
            length++;
            if ((u32)(v13 - 0x81) > 0x1E && (u32)(v13 - 0xE0) > 0xF) {
                isMultiByte = 0;
                if (length >= 1) {
                    s32 v17 = (s32)(length - 1 >= 0 && length - 1 <= data_00426024 - 1 ? (u8*)data_00426020 + length - 0x1 : (u8*)(void*)cEmptyString);
                    if (field<u8>(v17, 0x0) == 0x23) {
                        length--;
                        commentEnd = 0xA;
                        sTextWorkBuffer.trim(length);
                    }
                }
                if (length < 2) continue;
                s32 v18 = (s32)(length - 2 >= 0 && length - 2 <= data_00426024 - 1 ? (u8*)data_00426020 + length - 0x2 : (u8*)(void*)cEmptyString);
                if (field<u8>(v18, 0x0) == 0x2F) {
                    s32 v19 = (s32)(length - 1 >= 0 && length - 1 <= data_00426024 - 1 ? (u8*)data_00426020 + length - 0x1 : (u8*)(void*)cEmptyString);
                    if (field<u8>(v19, 0x0) == 0x2F) {
                        fixedSafeString2 = &sTextWorkBuffer;
                        length -= 2;
                        commentEnd = 0xA;
                        fixedSafeString2->trim(length);
                        continue;
                    }
                }
                s32 v20 = (s32)(length - 2 >= 0 && length - 2 <= data_00426024 - 1 ? (u8*)data_00426020 + length - 0x2 : (u8*)(void*)cEmptyString);
                if (field<u8>(v20, 0x0) != 0x2F) continue;
                s32 v21 = (s32)(length - 1 >= 0 && length - 1 <= data_00426024 - 1 ? (u8*)data_00426020 + length - 0x1 : (u8*)(void*)cEmptyString);
                if (field<u8>(v21, 0x0) != 0x2A) continue;
                fixedSafeString2 = &sTextWorkBuffer;
                length -= 2;
                commentEnd = 0x2A;
                fixedSafeString2->trim(length);
                continue;
            }
            s32 v14 = vcall<s32>(src, 0x0, (s32)readCharacter, 1);
            if (v14 == 0) break;
            fixedSafeString = &sTextWorkBuffer;
            trailByte = field<s8>(readCharacter, 0x0);
            fixedSafeString->append(trailByte);
        } else {
            s8 quotedCharacter = field<s8>(readCharacter, 0x0);
            if (quotedCharacter == 0x22) {
                if (isMultiByte != 0 || length <= 1) break;
                s32 v23 = (s32)(length - 1 >= 0 && length - 1 <= data_00426024 - 1 ? (u8*)data_00426020 + length - 0x1 : (u8*)(void*)cEmptyString);
                if (field<u8>(v23, 0x0) != 0x5C) break;
                field<s32>(((sead::SafeString*)string), 0x0) = field<s32>(readCharacter, 0x8);
                ((sead::SafeString*)string)->mStringTop = "\"";
                sTextWorkBuffer.copyAt(length - 1, (*(sead::SafeString*)string), 1);
                continue;
            }
            sTextWorkBuffer.append(quotedCharacter);
            u8 v24 = field<u8>(readCharacter, 0x0);
            length++;
            if ((u32)(v24 - 0x81) > 0x1E && (u32)(v24 - 0xE0) > 0xF) {
                isMultiByte = 0;
                continue;
            }
            s32 v25 = vcall<s32>(src, 0x0, (s32)readCharacter, 1);
            if (v25 == 0) break;
            fixedSafeString = &sTextWorkBuffer;
            trailByte = field<s8>(readCharacter, 0x0);
            fixedSafeString->append(trailByte);
        }
        isMultiByte = 1;
        length++;
    }
}

void sead::Mutex::lock()
{
    nn::Handle handle;
    s32 index[2];
    handle.mValue = mHandle.mValue;
    s32 result = nn::svc::WaitSynchronizationN((s32*)index, &handle, 1, false, -1, -1);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::handleFailedResult(result);
}

u32 sead::TextStreamFormat::readMemBlock(sead::StreamSrc* src, u8* buffer, u32 size)
{
    u32 outSize;
    sTextWorkMutex.lock();
    readText_(src);
    s32 length = sTextWorkBuffer.calcLength();
    outSize = 0;
    sead::Base64::decode(buffer, size, sTextWorkBuffer.cstr(), length, &outSize);
    s32 outSize2 = outSize;
    sTextWorkMutex.unlock();
    return outSize2;
}

void sead::TextStreamFormat::writeMemBlock(sead::StreamSrc* src, u8* buffer, u32 size)
{
    sTextWorkMutex.lock();
    data_00426020->unk0 = 0;
    s32 workSize = data_00426024;
    s32 groupNum = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)size)) >> 32) >> 1;
    s32 v5 = groupNum - (groupNum << 2);
    s32 restGroupNum = (s32)(v5 + size) == 0 ? (s32)(v5 + size) : 1;
    if ((u32)workSize <= (u32)((groupNum + restGroupNum) * 4 + 1)) {
        sTextWorkMutex.unlock();
        return;
    }
    const char* encoded = sTextWorkBuffer.cstr();
    s32 v7 = (s32)(((s64)0x55555556 * (s32)size) >> 32);
    s32 wholeGroupNum = v7 - (v7 >> 0x1F);
    s32 v9 = wholeGroupNum - (wholeGroupNum << 2);
    ((char*)encoded)[((s32)(v9 + size) == 0 ? (s32)(v9 + size) : 1) * 4 + wholeGroupNum * 4] = 0;
    sead::Base64::encode(encoded, buffer, size, false);
    s32 length = sTextWorkBuffer.calcLength();
    vcall<void>(src, 0x4, 0x2DE7A8, 1);
    const char* encodedText = sTextWorkBuffer.cstr();
    vcall<void>(src, 0x4, (s32)encodedText, length);
    vcall<void>(src, 0x4, 0x2DE7A8, 1);
    const char* delimiter = mDelimiter.cstr();
    vcall<void>(src, 0x4, (s32)delimiter, 1);
    sTextWorkMutex.unlock();
}

void sead::TextStreamFormat::skip(sead::StreamSrc* src, u32 size)
{
    sTextWorkMutex.lock();
    readText_(src);
    sTextWorkMutex.unlock();
}

void sead::TextStreamFormat::flush(sead::StreamSrc* src)
{

}

s8 sead::TextStreamFormat::readS8(sead::StreamSrc* src, s32 endian)
{
    s32 value[4];
    sTextWorkMutex.lock();
    field<u8>(value, 0x0) = 0;
    readText_(src);
    sead::StringUtil::tryParseS8((s8*)value, sTextWorkBuffer.cstr(), -1);
    s8 result = field<s8>(value, 0x0);
    sTextWorkMutex.unlock();
    return result;
}

u8 sead::TextStreamFormat::readU8(sead::StreamSrc* src, s32 endian)
{
    s32 value[4];
    sTextWorkMutex.lock();
    field<u8>(value, 0x0) = 0;
    readText_(src);
    sead::StringUtil::tryParseU8((u8*)value, sTextWorkBuffer.cstr(), -1);
    u8 result = field<u8>(value, 0x0);
    sTextWorkMutex.unlock();
    return result;
}

void sead::TextStreamFormat::rewind(sead::StreamSrc* src)
{
    vcall<void>(src, 0xC);
}

s16 sead::TextStreamFormat::readS16(sead::StreamSrc* src, s32 endian)
{
    s32 value[4];
    sTextWorkMutex.lock();
    field<u16>(value, 0x0) = 0;
    readText_(src);
    sead::StringUtil::tryParseS16((s16*)value, sTextWorkBuffer.cstr(), -1);
    s16 result = field<s16>(value, 0x0);
    sTextWorkMutex.unlock();
    return result;
}

s32 sead::TextStreamFormat::readS32(sead::StreamSrc* src, s32 endian)
{
    s32 value[4];
    sTextWorkMutex.lock();
    field<s32>(value, 0x0) = 0;
    readText_(src);
    sead::StringUtil::tryParseS32((s32*)value, sTextWorkBuffer.cstr(), -1);
    s32 result = field<s32>(value, 0x0);
    sTextWorkMutex.unlock();
    return result;
}

u16 sead::TextStreamFormat::readU16(sead::StreamSrc* src, s32 endian)
{
    s32 value[4];
    sTextWorkMutex.lock();
    field<u16>(value, 0x0) = 0;
    readText_(src);
    sead::StringUtil::tryParseU16_((u16*)value, sTextWorkBuffer.cstr(), -1);
    u16 result = field<u16>(value, 0x0);
    sTextWorkMutex.unlock();
    return result;
}

u64 sead::TextStreamFormat::readU64(sead::StreamSrc* src, s32 endian)
{
    s32 value[4];
    sTextWorkMutex.lock();
    field<s32>(value, 0x0) = 0;
    field<s32>(value, 0x4) = 0;
    readText_(src);
    sead::StringUtil::tryParseU64_((u64*)value, sTextWorkBuffer.cstr(), -1);
    s32 result = field<s32>(value, 0x0);
    sTextWorkMutex.unlock();
    return result;
}

void sead::TextStreamFormat::writeS8(sead::StreamSrc* src, s32 endian, s8 value)
{
    sead::FixedSafeString<32> text;
    text.format("%d", value);
    s32 length = text.calcLength();
    const char* writtenText = text.cstr();
    vcall<void>(src, 0x4, (s32)writtenText, length);
    const char* delimiter = mDelimiter.cstr();
    vcall<void>(src, 0x4, (s32)delimiter, 1);
}

void sead::TextStreamFormat::writeU8(sead::StreamSrc* src, s32 endian, u8 value)
{
    sead::FixedSafeString<32> text;
    text.format("%u", value);
    s32 length = text.calcLength();
    const char* writtenText = text.cstr();
    vcall<void>(src, 0x4, (s32)writtenText, length);
    const char* delimiter = mDelimiter.cstr();
    vcall<void>(src, 0x4, (s32)delimiter, 1);
}

void sead::TextStreamFormat::writeS16(sead::StreamSrc* src, s32 endian, s16 value)
{
    sead::FixedSafeString<32> text;
    text.format("%d", value);
    s32 length = text.calcLength();
    const char* writtenText = text.cstr();
    vcall<void>(src, 0x4, (s32)writtenText, length);
    const char* delimiter = mDelimiter.cstr();
    vcall<void>(src, 0x4, (s32)delimiter, 1);
}

void sead::TextStreamFormat::writeS32(sead::StreamSrc* src, s32 endian, s32 value)
{
    sead::FixedSafeString<32> text;
    text.format("%d", value);
    s32 length = text.calcLength();
    const char* writtenText = text.cstr();
    vcall<void>(src, 0x4, (s32)writtenText, length);
    const char* delimiter = mDelimiter.cstr();
    vcall<void>(src, 0x4, (s32)delimiter, 1);
}

void sead::TextStreamFormat::writeU16(sead::StreamSrc* src, s32 endian, u16 value)
{
    sead::FixedSafeString<32> text;
    text.format("%u", value);
    s32 length = text.calcLength();
    const char* writtenText = text.cstr();
    vcall<void>(src, 0x4, (s32)writtenText, length);
    const char* delimiter = mDelimiter.cstr();
    vcall<void>(src, 0x4, (s32)delimiter, 1);
}

void sead::TextStreamFormat::writeU64(sead::StreamSrc* src, s32 endian, u64 value)
{
    sead::FixedSafeString<32> text;
    text.format("%llu", value);
    s32 length = text.calcLength();
    const char* writtenText = text.cstr();
    vcall<void>(src, 0x4, (s32)writtenText, length);
    const char* delimiter = mDelimiter.cstr();
    vcall<void>(src, 0x4, (s32)delimiter, 1);
}

sead::TextStreamFormat::TextStreamFormat()
    : mDelimiter(" \t\r\n")
{
}

void sead::TextStreamFormat::destruct_()
{
    field<s32>(this, 0x0) = (s32)data_003D9F7C;
}

void sead::Base64::decode(u8* dst, u32 dstSize, const char* src, u32 srcSize, u32* outSize)
{
    s32 value4;
    s32 outIndex = 0;
    if ((s32)(srcSize & 3) == 0) {
        for (s32 srcIndex = 0; srcIndex < (s32)srcSize; srcIndex += 4) {
            s32 character1 = (s8)*src;
            const char* rest = &src[1];
            s32 value1 = character1 - 0x41;
            if ((u32)value1 > 0x19) {
                if ((u32)(character1 - 0x61) <= 0x19) {
                    value1 = character1 - 0x47;
                } else {
                    value1 = (u32)(character1 - 0x30) <= 9 ? character1 + 4 : (character1 == 0x2B || character1 == 0x2D ? 0x3E : (character1 == 0x2F || character1 == 0x5F ? 0x3F : 64));
                }
            }
            s32 character2 = (s8)*rest;
            s32 sextet1 = value1 & 0x3F;
            s32 value2 = character2 - 0x41;
            if ((u32)value2 > 0x19) {
                if ((u32)(character2 - 0x61) <= 0x19) {
                    value2 = character2 - 0x47;
                } else {
                    value2 = (u32)(character2 - 0x30) <= 9 ? character2 + 4 : (character2 == 0x2B || character2 == 0x2D ? 0x3E : (character2 == 0x2F || character2 == 0x5F ? 0x3F : 64));
                }
            }
            s32 character3 = (s8)rest[1];
            s32 sextet2 = value2 & 0x3F;
            s32 value3 = character3 - 0x41;
            if ((u32)value3 > 0x19) {
                if ((u32)(character3 - 0x61) <= 0x19) {
                    value3 = character3 - 0x47;
                } else {
                    value3 = (u32)(character3 - 0x30) <= 9 ? character3 + 4 : (character3 == 0x2B || character3 == 0x2D ? 0x3E : (character3 == 0x2F || character3 == 0x5F ? 0x3F : 64));
                }
            }
            s32 character4 = (s8)rest[2];
            src = &rest[3];
            s32 sextet3 = value3 & 0x7F;
            if ((u32)(character4 - 0x41) <= 0x19) {
                value4 = character4 - 0x41;
            } else if ((u32)(character4 - 0x61) <= 0x19) {
                value4 = character4 - 0x47;
            } else {
                value4 = (u32)(character4 - 0x30) <= 9 ? character4 + 4 : (character4 == 0x2B || character4 == 0x2D ? 0x3E : (character4 == 0x2F || character4 == 0x5F ? 0x3F : 64));
            }
            s32 sextet4 = value4 & 0x7F;
            if ((s32)dstSize <= outIndex) return;
            dst[outIndex] = sextet1 << 2 | (u32)sextet2 >> 4;
            outIndex++;
            if ((u32)sextet3 < 64) {
                if ((s32)dstSize <= outIndex) return;
                dst[outIndex] = sextet2 << 4 | (u32)sextet3 >> 2;
                outIndex++;
                if ((u32)sextet4 < 64) {
                    if ((s32)dstSize <= outIndex) return;
                    dst[outIndex] = sextet4 | sextet3 << 6;
                    outIndex++;
                }
            }
        }
        if (outSize) *outSize = outIndex;
    }
}

void sead::Base64::encode(const char* dst, u8* src, u32 size, bool isUrlSafe)
{
    s32 alphabet = (s32)(isUrlSafe ? (void*)"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_" : (void*)"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/");
    s32 v2 = (s32)(((s64)0x55555556 * (s32)size) >> 32);
    s32 groupNum = v2 - (v2 >> 0x1F);
    s32 wholeGroupSize = groupNum * 3;
    if (wholeGroupSize + 2 > 2) {
        s32 v5 = (s32)(((s64)0x55555556 * (wholeGroupSize + 2)) >> 32);
        u8* srcGroup = src;
        const char* dstGroup = dst;
        s32 restGroupNum = v5 - (v5 >> 0x1F);
        s32 doneGroupNum = restGroupNum;
        do {
            restGroupNum--;
            *((char*)dstGroup) = field<u8>(alphabet, (*srcGroup >> 2));
            ((char*)dstGroup)[1] = field<u8>(alphabet, ((u32)(*srcGroup << 0x1E) >> 0x1A | (u32)(srcGroup[1] & 0xF0) >> 4));
            ((char*)dstGroup)[2] = field<u8>(alphabet, ((u32)(srcGroup[1] << 0x1C) >> 0x1A | (u32)(srcGroup[2] & 0xC0) >> 6));
            u8 lastByte = srcGroup[2];
            srcGroup = &srcGroup[3];
            ((char*)dstGroup)[3] = field<u8>(alphabet, (lastByte & 0x3F));
            dstGroup = &dstGroup[4];
        } while (restGroupNum != 0);
        dst = &dst[doneGroupNum * 4];
        src = &src[doneGroupNum * 3];
    }
    if ((s32)(size - wholeGroupSize) == 1) {
        *((char*)dst) = field<u8>(alphabet, (*src >> 2));
        ((char*)dst)[1] = field<u8>(alphabet, (*src & 3) * 16);
        ((char*)dst)[2] = 0x3D;
    } else {
        if ((s32)(size - wholeGroupSize) != 2) return;
        *((char*)dst) = field<u8>(alphabet, (*src >> 2));
        ((char*)dst)[1] = field<u8>(alphabet, ((u32)(*src << 0x1E) >> 0x1A | (u32)(src[1] & 0xF0) >> 4));
        ((char*)dst)[2] = field<u8>(alphabet, (src[1] & 0xF) * 4);
    }
    ((char*)dst)[3] = 0x3D;
}

bool sead::StringUtil::tryParseS8(s8* value, const sead::SafeString& string, s32 base)
{
    s32 sign;
    sead::SafeStringIterator iterator;
    s32 b40[6];
    s32 detectedBase;
    s32 result;
    s32 digit;
    sead::SafeString* string2;
    s32 index;
    s32 length;
    s32 character;
    field<s32>(b40, 0x10) = (s32)value;
    field<s32>(b40, 0x14) = (s32)&string;
    detectedBase = base;
    iterator.mIndex = 0;
    iterator.unk0 = (s32)data_003D9C2C;
    iterator.mString = (sead::SafeString*)&string;
    sead::StringUtil::parseSign(&sign, &iterator);
    if (detectedBase <= 0) {
        result = sead::StringUtil::tryParseBase(&detectedBase, &iterator, string);
        if (result == 0) return result;
    }
    s32 usedBase = detectedBase;
    s32 isParsed = 0;
    if (usedBase != 0xA) {
        s32 magnitude = 0;
        s32 hasDigits = magnitude;
        field<s32>(b40, 0x4) = 0xFF;
        for (;;) {
            sead::SafeString* string3 = iterator.mString;
            s32 index2 = iterator.mIndex;
            s32 digitLength = string3->calcLength();
            s32 digitCharacter = (s8)tolower((s8)*(index2 >= 0 && digitLength >= index2 ? &string3->mStringTop[index2] : &cEmptyString[0]));
            if (digitCharacter <= 0x39) {
                digit = digitCharacter - 0x30;
            } else {
                if ((u32)(digitCharacter - 0x61) > 5) break;
                digit = digitCharacter - 0x57;
            }
            if (digit < 0 || usedBase <= digit) break;
            if ((u32)magnitude <= (u8)(0xFF / usedBase)) {
                s32 shiftedMagnitude = (u8)(magnitude * usedBase);
                if (field<s32>(b40, 0x4) - digit >= shiftedMagnitude) {
                    hasDigits = 1;
                    magnitude = (u8)(digit + shiftedMagnitude);
                    iterator.mIndex++;
                    continue;
                }
            }
            return false;
        }
        if (hasDigits == 0) return false;
        if ((s32)b40 != 0) field<u8>(b40, 0x0) = magnitude;
        field<u8>(field<s32>(b40, 0x10), 0x0) = field<u8>(b40, 0x0) * sign;
        return true;
    }
    s32 out = field<s32>(b40, 0x10);
    s32 number = 0;
    field<s32>(b40, 0x0) = sign;
    field<s32>(b40, 0x4) = -0x80;
    s32 hasDecimalDigits = number;
    field<s32>(b40, 0x8) = 0x7F;
    for (;;) {
        string2 = iterator.mString;
        index = iterator.mIndex;
        length = string2->calcLength();
        character = (s8)*(index >= 0 && length >= index ? &string2->mStringTop[index] : &cEmptyString[0]);
        if (character > 0x39 || character - 0x30 < 0) break;
        if (number >= -0xC && 0xC >= number) {
            s32 shiftedNumber = (s8)(number * 0xA);
            if (field<s32>(b40, 0x0) >= 0) {
                if (field<s32>(b40, 0x8) - (character - 0x30) < shiftedNumber) goto L73;
            } else if (field<s32>(b40, 0x4) + character - 0x30 > shiftedNumber) {
                goto L73;
            }
            hasDecimalDigits = 1;
            s32 newNumber = field<s32>(b40, 0x0) * (character - 0x30) + shiftedNumber;
            iterator.mIndex++;
            number = (s8)newNumber;
            continue;
        }
    L73:;
        result = isParsed;
        return result;
    }
    if (hasDecimalDigits == 0) goto L73;
    isParsed = 1;
    if (out == 0) goto L73;
    field<u8>(out, 0x0) = number;
    goto L73;
    return result;
}

bool sead::StringUtil::tryParseU8(u8* value, const sead::SafeString& string, s32 base)
{
    s32 sign;
    sead::SafeStringIterator iterator;
    s32 b40[6];
    s32 detectedBase;
    s32 result;
    s32 digit;
    sead::SafeString* string2;
    s32 index;
    s32 length;
    s32 character;
    field<s32>(b40, 0x10) = (s32)value;
    field<s32>(b40, 0x14) = (s32)&string;
    detectedBase = base;
    iterator.mIndex = 0;
    iterator.unk0 = (s32)data_003D9C2C;
    iterator.mString = (sead::SafeString*)&string;
    sead::StringUtil::parseSign(&sign, &iterator);
    if (detectedBase <= 0) {
        result = sead::StringUtil::tryParseBase(&detectedBase, &iterator, string);
        if (result == 0) return result;
    }
    s32 usedBase = detectedBase;
    s32 isParsed = 0;
    if (usedBase != 0xA) {
        s32 magnitude = 0;
        s32 hasDigits = magnitude;
        field<s32>(b40, 0x4) = 0xFF;
        for (;;) {
            sead::SafeString* string3 = iterator.mString;
            s32 index2 = iterator.mIndex;
            s32 digitLength = string3->calcLength();
            s32 digitCharacter = (s8)tolower((s8)*(index2 >= 0 && digitLength >= index2 ? &string3->mStringTop[index2] : &cEmptyString[0]));
            if (digitCharacter <= 0x39) {
                digit = digitCharacter - 0x30;
            } else {
                if ((u32)(digitCharacter - 0x61) > 5) break;
                digit = digitCharacter - 0x57;
            }
            if (digit < 0 || usedBase <= digit) break;
            if ((u32)magnitude <= (u8)(0xFF / usedBase)) {
                s32 shiftedMagnitude = (u8)(magnitude * usedBase);
                if (field<s32>(b40, 0x4) - digit >= shiftedMagnitude) {
                    hasDigits = 1;
                    magnitude = (u8)(digit + shiftedMagnitude);
                    iterator.mIndex++;
                    continue;
                }
            }
            return false;
        }
        if (hasDigits == 0) return false;
        if ((s32)b40 != 0) field<u8>(b40, 0x0) = magnitude;
        field<u8>(field<s32>(b40, 0x10), 0x0) = field<u8>(b40, 0x0) * sign;
        return true;
    }
    s32 number = 0;
    s32 out = field<s32>(b40, 0x10);
    field<s32>(b40, 0x0) = sign;
    s32 hasDecimalDigits = number;
    s32 minimum = number;
    field<s32>(b40, 0x4) = number;
    field<s32>(b40, 0x8) = 0xFF;
    for (;;) {
        string2 = iterator.mString;
        index = iterator.mIndex;
        length = string2->calcLength();
        character = (s8)*(index >= 0 && length >= index ? &string2->mStringTop[index] : &cEmptyString[0]);
        if (character > 0x39 || character - 0x30 < 0) break;
        if ((u32)number >= (u32)minimum && 0x19 >= (u32)number) {
            s32 shiftedNumber = (u32)(number * 0xA000000) >> 0x18;
            if (field<s32>(b40, 0x0) >= 0) {
                if (field<s32>(b40, 0x8) - (character - 0x30) < shiftedNumber) goto L72;
            } else if (field<s32>(b40, 0x4) + character - 0x30 > shiftedNumber) {
                goto L72;
            }
            hasDecimalDigits = 1;
            s32 newNumber = field<s32>(b40, 0x0) * (character - 0x30) + shiftedNumber;
            iterator.mIndex++;
            number = (u8)newNumber;
            continue;
        }
    L72:;
        result = isParsed;
        return result;
    }
    if (hasDecimalDigits == 0) goto L72;
    isParsed = 1;
    if (out == 0) goto L72;
    field<u8>(out, 0x0) = number;
    goto L72;
    return result;
}

bool sead::StringUtil::tryParseS32(s32* value, const sead::SafeString& string, s32 base)
{
    s32 sign;
    s32 b54[3];
    s32 iterator[8];
    s32 detectedBase;
    s32 result;
    s32 digit;
    sead::SafeString* safeString;
    s32 v9;
    s32 length;
    s32 character;
    field<s32>(iterator, 0x18) = (s32)value;
    field<s32>(iterator, 0x1C) = (s32)&string;
    detectedBase = base;
    field<s32>(iterator, 0x8) = 0;
    field<s32>(iterator, 0x0) = (s32)data_003D9C2C;
    field<s32>(iterator, 0x4) = (s32)&string;
    sead::StringUtil::parseSign(&sign, (sead::SafeStringIterator*)iterator);
    if (detectedBase <= 0) {
        result = sead::StringUtil::tryParseBase(&detectedBase, (sead::SafeStringIterator*)iterator, string);
        if (result == 0) return result;
    }
    s32 usedBase = detectedBase;
    s32 isParsed = 0;
    if (usedBase == 0xA) {
        s32 number = 0;
        s32 decimalSign = sign;
        field<s32>(iterator, 0xC) = (s32)(s32)0x80000000;
        s32 hasDecimalDigits = number;
        field<s32>(iterator, 0x10) = 0x7FFFFFFF;
        for (;;) {
            safeString = (sead::SafeString*)field<s32>(iterator, 0x4);
            v9 = field<s32>(iterator, 0x8);
            length = safeString->calcLength();
            character = (s8)*(v9 >= 0 && length >= v9 ? &safeString->mStringTop[v9] : &cEmptyString[0]);
            if (character > 0x39 || character - 0x30 < 0) break;
            if (number >= (0x7FFFFFFF >> 0x1F) + (s32)(s32)0xF3333334 && 0xCCCCCCC >= number) {
                s32 shiftedNumber = number * 0xA;
                if (decimalSign >= 0) {
                    if (field<s32>(iterator, 0x10) - (character - 0x30) < shiftedNumber) goto L72;
                } else if (field<s32>(iterator, 0xC) + character - 0x30 > shiftedNumber) {
                    goto L72;
                }
                hasDecimalDigits = 1;
                number = decimalSign * (character - 0x30) + shiftedNumber;
                field<s32>(iterator, 0x8)++;
                continue;
            }
        L72:;
            result = isParsed;
            return result;
        }
        if (hasDecimalDigits == 0) goto L72;
        isParsed = 1;
        if (!value) goto L72;
        *value = number;
        goto L72;
    }
    s32 magnitude = 0;
    s32 hasDigits = magnitude;
    field<s32>(b54, 0x4) = (u32)-1 / (u32)usedBase;
    for (;;) {
        sead::SafeString* safeString2 = (sead::SafeString*)field<s32>(iterator, 0x4);
        s32 v15 = field<s32>(iterator, 0x8);
        s32 digitLength = safeString2->calcLength();
        s32 digitCharacter = (s8)tolower((s8)*(v15 >= 0 && digitLength >= v15 ? &safeString2->mStringTop[v15] : &cEmptyString[0]));
        if (digitCharacter <= 0x39) {
            digit = digitCharacter - 0x30;
        } else {
            if ((u32)(digitCharacter - 0x61) > 5) break;
            digit = digitCharacter - 0x57;
        }
        if (digit < 0 || usedBase <= digit) break;
        if ((u32)magnitude <= (u32)field<s32>(b54, 0x4)) {
            s32 shiftedMagnitude = magnitude * usedBase;
            if ((u32)shiftedMagnitude <= (u32)(-1 - digit)) {
                magnitude = shiftedMagnitude + digit;
                hasDigits = 1;
                field<s32>(iterator, 0x8)++;
                continue;
            }
        }
        return false;
    }
    if (hasDigits == 0) return false;
    if ((s32)b54 != 0) field<s32>(b54, 0x0) = magnitude;
    *value = field<s32>(b54, 0x0) * sign;
    return true;
}

bool sead::StringUtil::tryParseS16(s16* value, const sead::SafeString& string, s32 base)
{
    s32 b64[1];
    s32 sign;
    sead::SafeStringIterator iterator;
    s32 detectedBase;
    s32 result;
    s32 digit;
    sead::SafeString* string2;
    s32 index;
    s32 length;
    s32 character;
    detectedBase = base;
    iterator.mIndex = 0;
    iterator.unk0 = (s32)data_003D9C2C;
    iterator.mString = (sead::SafeString*)&string;
    sead::StringUtil::parseSign(&sign, &iterator);
    if (detectedBase <= 0) {
        result = sead::StringUtil::tryParseBase(&detectedBase, &iterator, string);
        if (result == 0) return result;
    }
    s32 usedBase = detectedBase;
    s32 isParsed = 0;
    if (usedBase == 0xA) {
        field<s32>(b64, 0x0) = sign;
        s32 number = 0;
        s32 hasDecimalDigits = number;
        for (;;) {
            string2 = iterator.mString;
            index = iterator.mIndex;
            length = string2->calcLength();
            character = (s8)*(index >= 0 && length >= index ? &string2->mStringTop[index] : &cEmptyString[0]);
            if (character > 0x39 || character - 0x30 < 0) break;
            if (number >= -0xCCC && ((-0xCCC) ^ (-0x8000) >> 0xC) >= number) {
                s32 shiftedNumber = (s16)(number * 0xA);
                if (field<s32>(b64, 0x0) >= 0) {
                    if ((s32)(((u32)-0x8000 >> 0x11) - (character - 0x30)) < shiftedNumber) goto L73;
                } else if (character - 0x8030 > shiftedNumber) {
                    goto L73;
                }
                hasDecimalDigits = 1;
                s32 newNumber = field<s32>(b64, 0x0) * (character - 0x30) + shiftedNumber;
                iterator.mIndex++;
                number = (s16)newNumber;
                continue;
            }
        L73:;
            result = isParsed;
            return result;
        }
        if (hasDecimalDigits == 0) goto L73;
        isParsed = 1;
        if (!value) goto L73;
        *value = number;
        goto L73;
    }
    s32 magnitude = 0;
    s32 hasDigits = magnitude;
    for (;;) {
        sead::SafeString* string3 = iterator.mString;
        s32 index2 = iterator.mIndex;
        s32 digitLength = string3->calcLength();
        s32 digitCharacter = (s8)tolower((s8)*(index2 >= 0 && digitLength >= index2 ? &string3->mStringTop[index2] : &cEmptyString[0]));
        if (digitCharacter <= 0x39) {
            digit = digitCharacter - 0x30;
        } else {
            if ((u32)(digitCharacter - 0x61) > 5) break;
            digit = digitCharacter - 0x57;
        }
        if (digit < 0 || usedBase <= digit) break;
        if ((u32)magnitude <= (u16)(0xFFFF / usedBase)) {
            s32 shiftedMagnitude = (u16)(magnitude * usedBase);
            if (0xFFFF - digit >= shiftedMagnitude) {
                hasDigits = 1;
                magnitude = (u16)(digit + shiftedMagnitude);
                iterator.mIndex++;
                continue;
            }
        }
        return false;
    }
    if (hasDigits == 0) return false;
    if ((s32)b64 != 0) field<u16>(b64, 0x0) = magnitude;
    *value = field<u16>(b64, 0x0) * sign;
    return true;
}

bool sead::StringUtil::tryParseU16_(u16* value, const sead::SafeString& string, s32 base)
{
    return sead::StringUtil::tryParseU16(value, string, base);
}

bool sead::StringUtil::tryParseU16(u16* value, const sead::SafeString& string, s32 base)
{
    s32 b64[1];
    s32 sign;
    sead::SafeStringIterator iterator;
    s32 detectedBase;
    s32 result;
    s32 digit;
    sead::SafeString* string2;
    s32 index;
    s32 length;
    s32 character;
    detectedBase = base;
    iterator.mIndex = 0;
    iterator.unk0 = (s32)data_003D9C2C;
    iterator.mString = (sead::SafeString*)&string;
    sead::StringUtil::parseSign(&sign, &iterator);
    if (detectedBase <= 0) {
        result = sead::StringUtil::tryParseBase(&detectedBase, &iterator, string);
        if (result == 0) return result;
    }
    s32 usedBase = detectedBase;
    s32 isParsed = 0;
    if (usedBase != 0xA) {
        s32 magnitude = 0;
        s32 hasDigits = magnitude;
        for (;;) {
            sead::SafeString* string3 = iterator.mString;
            s32 index2 = iterator.mIndex;
            s32 digitLength = string3->calcLength();
            s32 digitCharacter = (s8)tolower((s8)*(index2 >= 0 && digitLength >= index2 ? &string3->mStringTop[index2] : &cEmptyString[0]));
            if (digitCharacter <= 0x39) {
                digit = digitCharacter - 0x30;
            } else {
                if ((u32)(digitCharacter - 0x61) > 5) break;
                digit = digitCharacter - 0x57;
            }
            if (digit < 0 || usedBase <= digit) break;
            if ((u32)magnitude <= (u16)(0xFFFF / usedBase)) {
                s32 shiftedMagnitude = (u16)(magnitude * usedBase);
                if (0xFFFF - digit >= shiftedMagnitude) {
                    hasDigits = 1;
                    magnitude = (u16)(digit + shiftedMagnitude);
                    iterator.mIndex++;
                    continue;
                }
            }
            return false;
        }
        if (hasDigits == 0) return false;
        if ((s32)b64 != 0) field<u16>(b64, 0x0) = magnitude;
        *value = field<u16>(b64, 0x0) * sign;
        return true;
    }
    s32 number = 0;
    s32 hasDecimalDigits = number;
    s32 minimum = number;
    s32 v9 = number;
    field<s32>(b64, 0x0) = sign;
    for (;;) {
        string2 = iterator.mString;
        index = iterator.mIndex;
        length = string2->calcLength();
        character = (s8)*(index >= 0 && length >= index ? &string2->mStringTop[index] : &cEmptyString[0]);
        if (character > 0x39 || character - 0x30 < 0) break;
        if ((u32)number >= (u32)minimum && 0x1999 >= (u32)number) {
            s32 shiftedNumber = 0xFFFF & number * 0xA;
            if (field<s32>(b64, 0x0) >= 0) {
                if (0xFFFF - (character - 0x30) < shiftedNumber) goto L71;
            } else if (v9 + character - 0x30 > shiftedNumber) {
                goto L71;
            }
            hasDecimalDigits = 1;
            s32 newNumber = field<s32>(b64, 0x0) * (character - 0x30) + shiftedNumber;
            iterator.mIndex++;
            number = (u16)newNumber;
            continue;
        }
    L71:;
        result = isParsed;
        return result;
    }
    if (hasDecimalDigits == 0) goto L71;
    isParsed = 1;
    if (!value) goto L71;
    *value = number;
    goto L71;
    return result;
}

bool sead::StringUtil::tryParseU64_(u64* value, const sead::SafeString& string, s32 base)
{
    return sead::StringUtil::tryParseU64(value, string, base);
}
