#include "Library/Crt/WideTokenizer.hpp"

#include "Types.hpp"

const char16* wcstok(const char16* text, const char16* separators, const char16**next)
{
    s32 i;
    s32 j;
    char16 separators3;
    char16 text3;
    char16 text4;
    char16 text2;
    if (!text) {
        text = *next;
        if (!text) return text;
    }
L6:;
    for (;;) {
        text2 = *text;
        if (text2 != 0) {
            i = 0;
            for (;;) {
                char16 separators2 = separators[i];
                if (separators2 == 0) break;
                if (separators2 == text2) {
                    if (separators[i] == 0) break;
                    text = &text[1];
                    goto L6;
                }
                i++;
            }
            if ((u16)text2 != 0) {
            L18_1:;
                const char16* token = text;
            L1A:;
                for (;;) {
                    j = 0;
                    for (;;) {
                        separators3 = separators[j];
                        if (separators3 != 0) {
                            text3 = *text;
                            if (separators3 == text3) break;
                            j++;
                            continue;
                        }
                    L30:;
                        text4 = text[1];
                        text = &text[1];
                        if (text4 != 0) goto L1A;
                    L33:;
                        *next = NULL;
                        return token;
                    }
                    if (separators[j] == 0) goto L30;
                    break;
                }
                if ((u16)text3 == 0) goto L33;
                *((char16*)text) = 0;
                *next = &text[1];
                return token;
            }
        }
    L2D:;
        *next = NULL;
        return NULL;
    }
    if ((u16)text2 != 0) goto L18_1;
    goto L2D;
}
