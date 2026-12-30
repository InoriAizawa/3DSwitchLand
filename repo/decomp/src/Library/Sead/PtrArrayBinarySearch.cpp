#include "Library/Sead/PtrArrayBinarySearch.hpp"

#include "System/Container.hpp"
#include "Types.hpp"

// The array has to be sorted; -1 if nothing in it is equal to the key.
s32 al::binarySearchPtrArray(sead::PtrArrayImpl* array, void* key, void* compare)
{
    s32 middle;
    s32 result;
    s32 ptrNum = array->mPtrNum;
    if (ptrNum != 0) {
        s32 high = ptrNum - 1;
        s32 low = 0;
        if (high > 0) {
            for (;;) {
                middle = (s32)(low + high + ((u32)(low + high) >> 0x1F)) >> 1;
                s32 order = ((s32 (*)(s32, s32))compare)((s32)array->mPtrs[middle], (s32)key);
                if (order > 0) {
                    high = middle;
                } else {
                    if (order >= 0) break;
                    low = middle + 1;
                    if (order == 0) break;
                }
                if (high <= low) goto L18;
            }
            return middle;
        }
    L18:;
        if (((s32 (*)(s32, s32))compare)((s32)array->mPtrs[low], (s32)key) == 0) {
            result = low;
            return result;
        }
    }
    result = -1;
    return result;
}
