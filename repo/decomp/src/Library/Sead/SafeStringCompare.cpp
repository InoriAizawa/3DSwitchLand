#include "Library/Sead/SafeStringCompare.hpp"

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// -1, 0 or 1, like strcmp.
s32 compareString(const sead::SafeString& string, const sead::SafeString& other)
{
    vcall<void>(&string, 0x8);
    const char* chars = string.cstr();
    const char* otherChars = other.cstr();
    if (chars != otherChars) {
        const char* stringTop = string.mStringTop;
        s32 i = 0;
        for (;;) {
            s32 character = (s8)stringTop[i];
            if (character == 0 && otherChars[i] == 0) return 0;
            if (character == 0) break;
            s32 otherCharacter = (s8)otherChars[i];
            if (otherCharacter != 0) {
                if (character < otherCharacter) break;
                if (character <= otherCharacter) {
                    i++;
                    if (0xFFFF > i) continue;
                    return 0;
                }
            }
            return 1;
        }
        return -1;
    }
    return 0;
}

// -1 if the token isn't in the text.
s32 findStringIndex(const sead::SafeString& string, const sead::SafeString& token)
{
    s32 isEqual;
    s32 length = string.calcLength();
    s32 tokenLength = token.calcLength();
    s32 i = 0;
    if (length - tokenLength >= 0) {
        for (;;) {
            if (((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(&string.mStringTop[i]))->isEqual(token, tokenLength)) {
                isEqual = 1;
            } else {
                isEqual = 0;
            }
            if (isEqual != 0) break;
            i++;
            if (length - tokenLength < i) return -1;
        }
        return i;
    }
    return -1;
}
