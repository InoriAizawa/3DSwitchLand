#include "Library/Sead/StringUtilParseU64.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool sead::StringUtil::tryParseU64(u64* value, const sead::SafeString& string, s32 base)
{
    s32 parsed[2];
    s32 sign;
    sead::SafeStringIterator iterator;
    s32 detectedBase;
    bool result;
    detectedBase = base;
    iterator.mIndex = 0;
    iterator.unk0 = (s32)data_003D9C2C;
    iterator.mString = (sead::SafeString*)&string;
    sead::StringUtil::parseSign(&sign, &iterator);
    if (detectedBase <= 0) {
        result = sead::StringUtil::tryParseBase(&detectedBase, &iterator, string);
        if (!result) return result;
    }
    s32 usedBase = detectedBase;
    if (usedBase == 0xA) {
        s32 valueLow = 0;
        s32 parsed2 = sign;
        s32 v7 = valueLow;
        s32 v8 = valueLow;
        s32 v9 = valueLow;
        s32 valueHigh = valueLow;
        s32 v11 = valueLow;
        s32 v12 = valueLow;
        s32 isSuccess = 0;
        for (;;) {
            sead::SafeString* string2 = iterator.mString;
            s32 index = iterator.mIndex;
            s32 length = string2->calcLength();
            s32 character = (s8)*(index >= 0 && length >= index ? &string2->mStringTop[index] : &cEmptyString[0]);
            if (character > 0x39 || character - 0x30 < 0) break;
            if ((s32)((join(valueHigh, 0) + join(~v12, 0) + join(((u32)valueLow >= (u32)v11), 0)) >> 32) != 0) {
                s32 v16 = ~((s32)0x99999999 >> 2);
                if ((s32)((join(v16, 0) + join(~valueHigh, 0) + join(((u32)(s32)(s32)0x99999999 >= (u32)valueLow), 0)) >> 32) != 0) {
                    s32 productLow = (s32)((s64)((u64)(u32)valueLow * (u32)0xA));
                    s32 productHigh = valueLow * 0 + (valueHigh * 0xA + (s32)(((s64)((u64)(u32)valueLow * (u32)0xA)) >> 32));
                    if (parsed2 >= 0) {
                        s32 v19 = -1 - (character - 0x30 >> 0x1F) - (((u32)-1 >= (u32)(character - 0x30)) ^ 1);
                        s32 v20 = -1 - (character - 0x30);
                        if ((s32)((join(v19, 0) + join(~productHigh, 0) + join(((u32)v20 >= (u32)productLow), 0)) >> 32) == 0) return isSuccess;
                    } else {
                        s32 v21 = v9 + (character - 0x30 >> 0x1F) + ((u32)(v8 + character - 0x30) < (u32)(character - 0x30));
                        s32 v22 = v8 + character - 0x30;
                        if ((s32)((join(productHigh, 0) + join(~v21, 0) + join(((u32)productLow >= (u32)v22), 0)) >> 32) == 0) return isSuccess;
                    }
                    v7 = 1;
                    s32 signedDigit = parsed2 * (character - 0x30);
                    iterator.mIndex++;
                    valueLow = signedDigit + productLow;
                    valueHigh = productHigh + (signedDigit >> 0x1F) + ((u32)(signedDigit + productLow) < (u32)productLow);
                    continue;
                }
            }
            return isSuccess;
        }
        if (v7 == 0) return isSuccess;
        if (value) {
            field<s32>(value, 0x0) = valueLow;
            field<s32>(value, 0x4) = valueHigh;
        }
        isSuccess = 1;
        return isSuccess;
    }
    result = sead::StringUtil::tryParseDigits((u64*)parsed, &iterator, usedBase);
    if (result) {
        s32 signValue = sign;
        s32 parsedLow = field<s32>(parsed, 0x0);
        field<s32>(value, 0x4) = parsedLow * (signValue >> 0x1F) + (field<s32>(parsed, 0x4) * signValue + (s32)(((s64)((u64)(u32)parsedLow * (u32)signValue)) >> 32));
        result = true;
        field<s32>(value, 0x0) = (s32)((s64)((u64)(u32)parsedLow * (u32)signValue));
    }
    return result;
}

// Reads digits, letters too, up to the first character that isn't one; false for no digit or a number too large.
bool sead::StringUtil::tryParseDigits(u64* value, sead::SafeStringIterator* iterator, s32 base)
{
    s32 digit;
    s32 result;
    s32 valueLow = 0;
    s32 valueHigh = valueLow;
    s32 isParsed = valueLow;
    for (;;) {
        sead::SafeString* string = iterator->mString;
        s32 index = iterator->mIndex;
        const char* chars = string->mStringTop;
        s32 length = string->calcLength();
        s32 character = (s8)tolower((s8)*(index < 0 || length < index ? &cEmptyString[0] : &chars[index]));
        if (character <= 0x39) {
            digit = character - 0x30;
        } else {
            if ((u32)(character - 0x61) > 5) break;
            digit = character - 0x57;
        }
        if (digit < 0 || base <= digit) break;
        s32 limitHigh = (s32)(((s64)((u64)join(-1, -1) / (u64)join(base, base >> 0x1F))) >> 32);
        s32 limitLow = (s32)((s64)((u64)join(-1, -1) / (u64)join(base, base >> 0x1F)));
        if ((s32)((join(limitHigh, 0) + join(~valueHigh, 0) + join(((u32)limitLow >= (u32)valueLow), 0)) >> 32) != 0) {
            s32 productLow = (s32)((s64)((u64)(u32)valueLow * (u32)base));
            s32 productHigh = valueLow * (base >> 0x1F) + (valueHigh * base + (s32)(((s64)((u64)(u32)valueLow * (u32)base)) >> 32));
            s32 restHigh = -1 - (digit >> 0x1F) - (((u32)-1 >= (u32)digit) ^ 1);
            if ((s32)((join(restHigh, 0) + join(~productHigh, 0) + join(((u32)(-1 - digit) >= (u32)productLow), 0)) >> 32) != 0) {
                valueLow = productLow + digit;
                isParsed = 1;
                valueHigh = productHigh + (digit >> 0x1F) + ((u32)(productLow + digit) < (u32)digit);
                iterator->mIndex++;
                continue;
            }
        }
        result = 0;
        return result;
    }
    result = isParsed;
    if (result == 0) return result;
    if (value) {
        field<s32>(value, 0x0) = valueLow;
        field<s32>(value, 0x4) = valueHigh;
    }
    return true;
}
