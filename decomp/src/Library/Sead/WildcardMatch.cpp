#include "Library/Sead/WildcardMatch.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Types.hpp"

extern u8 data_003A21E4[];

const char* sead::matchPattern(const char**patternEnd, const char* text, const char**pattern, void* callback, void* userData)
{
    char nextSegmentChar;
    char nextChar;
    const char* textPos = text;
    const char* patternPos = *pattern;
    if (*text != 0) {
        for (;;) {
            s32 textChar = (s8)*textPos;
            s32 patternChar = (s8)*patternPos;
            if (textChar != patternChar) {
                if (patternChar != 0x3F) {
                    if (patternChar != 0x2A) {
                        if (*textPos == 0) goto L51;
                        goto L56;
                    }
                    patternPos = &patternPos[1];
                    const char* segmentEnd = patternPos;
                    if (*patternPos != 0) {
                        do {
                            s32 segmentChar = (s8)*segmentEnd;
                            if (segmentChar == 0x2A || segmentChar == 0x3F) break;
                            nextSegmentChar = segmentEnd[1];
                            segmentEnd = &segmentEnd[1];
                        } while (nextSegmentChar != 0);
                    }
                    const char* segmentLength = &segmentEnd[(s32)patternPos * -1];
                    const char* matchPos = textPos;
                    if (segmentEnd == patternPos) {
                        if (textChar != 0) {
                            do {
                                nextChar = matchPos[1];
                                matchPos = &matchPos[1];
                            } while (nextChar != 0);
                        }
                    } else {
                        if (textChar == 0) break;
                        for (;;) {
                            s32 matchNum = 0;
                            s32 charIndex = matchNum;
                            if ((s32)segmentLength > 0) {
                                do {
                                    s32 matchChar = (s8)matchPos[charIndex];
                                    if (matchChar == 0 || matchChar != (s8)patternPos[charIndex]) break;
                                    charIndex++;
                                    matchNum++;
                                } while (charIndex < (s32)segmentLength);
                            }
                            if ((u32)matchNum == (u32)(s32)segmentLength) break;
                            char nextMatchChar = matchPos[1];
                            matchPos = &matchPos[1];
                            if (nextMatchChar == 0) goto L5D;
                        }
                        if (!matchPos) break;
                    }
                    if (callback) ((void (*)(s32, s32, s32))callback)((s32)textPos, (s32)matchPos, (s32)userData);
                    textPos = matchPos;
                    goto L4E;
                }
                if (callback) ((void (*)(s32, s32, s32))callback)((s32)textPos, (s32)&textPos[1], (s32)userData);
            }
            textPos = &textPos[1];
            patternPos = &patternPos[1];
        L4E:;
            if (*textPos == 0) goto L51;
        }
    L5D:;
        if (!patternEnd) return textPos;
        *patternEnd = &patternPos[-1];
        return textPos;
    }
L51:;
    if (al::isEqualString(patternPos, (const char*)data_003A21E4)) patternPos = &patternPos[1];
L56:;
    if (patternEnd) *patternEnd = patternPos;
    return textPos;
}
