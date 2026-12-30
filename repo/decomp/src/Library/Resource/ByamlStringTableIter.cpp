#include "Library/Resource/ByamlStringTableIter.hpp"

#include "Library/Crt/StringCompare.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Sead/SafeStringCompare.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nngxMoveCommandbufferPointer(s32 size)
{
    sCommandPointer = (u32*)((u8*)sCommandPointer + size);
}

void nn::fnd::convertDaysToDate(s32* year, s32* month, s32* day, s32 days)
{
    s32 resultMonth;
    s32 v = (s32)(((s64)0x396B06BD * (days - 0x3C)) >> 32);
    s32 v2 = (v >> 0xF) - (v >> 0x1F);
    s32 v3 = (s32)(((s64)0x396B06BD * (days - 0x3C)) >> 32);
    s32 v4 = ((v3 >> 0xF) - (v3 >> 0x1F)) * (-0x23AB1) + days - 0x3C;
    s32 v5 = v4;
    if (v5 < 0) v4 += 0x23AB1;
    s32 v6 = (s32)((join(0, v4) + (s64)(s32)(s32)0xE5AC81FB * v4) >> 32);
    if (v5 < 0) v2--;
    s32 v7 = (v6 >> 0xF) - (v6 >> 0x1F);
    s32 v8 = (s32)((join(0, v4) + (s64)(s32)(s32)0xE5AC81FB * v4) >> 32);
    s32 v9 = v4 + (((v8 >> 0xF) - (v8 >> 0x1F)) * (-0x23AB) << 2);
    s32 v10 = (s32)(((s64)0x166DB073 * v9) >> 32);
    s32 v11 = (s32)(((s64)0x166DB073 * v9) >> 32);
    s32 v12 = ((v11 >> 7) - (v11 >> 0x1F)) * (-0x5B5) + v9;
    s32 v13 = (s32)((join(0, v12) + (s64)(s32)(s32)0xB38CF9B1 * v12) >> 32);
    s32 v14 = (v13 >> 8) - (v13 >> 0x1F);
    s32 v15 = (s32)((join(0, v12) + (s64)(s32)(s32)0xB38CF9B1 * v12) >> 32);
    s32 v16 = ((v15 >> 8) - (v15 >> 0x1F)) * (-0x16D) + v12;
    s32 v17 = v16 * 5 + 2;
    s32 v18 = (s32)((join(0, v17) + (s64)(s32)(s32)0xD62B80D7 * v17) >> 32);
    s32 resultYear = v2 * 0x190 + v7 * 0x64 + ((v10 >> 7) - (v10 >> 0x1F)) * 4 + v14 + 0x7D0;
    s32 v20 = (v18 >> 7) - (v18 >> 0x1F);
    s32 v21 = v20 * 0x11;
    s32 v22 = (s32)(((s64)0x66666667 * (v21 * 9 + 2)) >> 32);
    s32 resultDay = v16 - ((v22 >> 1) - (v22 >> 0x1F)) + 1;
    if (v14 == 4 || v7 == 4) {
        v20 = 0xB;
        resultDay = 0x1D;
        resultYear--;
    } else if (v20 <= 9) {
        resultMonth = v20 + 3;
        goto L56;
    }
    resultMonth = v20 - 9;
    resultYear++;
L56:;
    if (year) *year = resultYear;
    if (month) *month = resultMonth;
    if (day) *day = resultDay;
}

s32 al::ByamlStringTableIter::findStringIndex(const char* string)
{
    s32 low = 0;
    s32 high = *mTable >> 8;
    while (low < high) {
        s32 middle = (low + high) / 2;
        s32 order = strcmp(string, (const char*)mTable + mTable[middle + 1]);
        if (order == 0) return middle;
        if (order > 0) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return -1;
}
