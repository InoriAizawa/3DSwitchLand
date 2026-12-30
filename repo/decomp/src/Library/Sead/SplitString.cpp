#include "Library/Sead/SplitString.hpp"

#include "Library/Nn/GxLowCommand.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003A2F60[];

// The head is copied into the buffer; the tail starts after the character at the index. A negative index gives the whole string as the head and an empty tail.
void al::splitString(sead::SafeString* head, sead::BufferedSafeString* headBuffer, sead::SafeString* tail, const sead::SafeString& string, s32 splitIndex)
{
    if (splitIndex < 0) {
        head->mStringTop = string.mStringTop;
        tail->mStringTop = (const char*)data_003F3620;
        return;
    }
    headBuffer->copy(string, splitIndex);
    head->mStringTop = headBuffer->mStringTop;
    s32 length = string.calcLength();
    tail->mStringTop = splitIndex + 1 < 0 || length < splitIndex + 1 ? (const char*)data_003F3620 : &string.mStringTop[splitIndex + 1];
}

s32 al::findColonIndex(const sead::SafeString& string)
{
    s32 isSame;
    s32 length = string.calcLength();
    s32 colonLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)data_003A2F60))->calcLength();
    s32 index = 0;
    if (length - colonLength >= 0) {
        do {
            if (((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(&string.mStringTop[index]))->isEqual((const char*)data_003A2F60, colonLength)) {
                isSame = 1;
            } else {
                isSame = 0;
            }
            if (isSame != 0) return index;
            index++;
        } while (length - colonLength >= index);
    }
    index = -1;
    return index;
}

void heapSortPtrArray(sead::PtrArrayImpl* array, void* compare)
{
    s32 ptrNum = array->mPtrNum;
    void** ptrs = array->mPtrs;
    s32 root = (s32)(ptrNum + ((u32)ptrNum >> 0x1F)) >> 1;
    while (root >= 1) {
        s32 hole = root;
        s32 child = root << 1;
        s32 childPos = child;
        s32 lastPos = ptrNum;
        void* item = ptrs[hole - 1];
        while (childPos <= lastPos) {
            if (childPos < lastPos && ((s32 (*)(s32, s32))compare)((s32)ptrs[child - 1], (s32)ptrs[child]) < 0) child++;
            void** childPtr = &ptrs[child];
            if (((s32 (*)(s32, s32))compare)((s32)item, (s32)childPtr[-1]) >= 0) break;
            void** holePtr = &ptrs[hole];
            hole = child;
            child <<= 1;
            childPos = child;
            lastPos = ptrNum;
            holePtr[-1] = childPtr[-1];
        }
        root--;
        ptrs[hole - 1] = item;
    }
    while (ptrNum > 1) {
        void** lastPtr = &ptrs[ptrNum];
        void* lastItem = lastPtr[-1];
        ptrNum--;
        s32 lastHole = 1;
        s32 nextChild = 2;
        lastPtr[-1] = *ptrs;
        if (ptrNum >= 2) {
            do {
                if (nextChild < ptrNum && ((s32 (*)(s32, s32))compare)((s32)ptrs[nextChild - 1], (s32)ptrs[nextChild]) < 0) nextChild++;
                void** nextChildPtr = &ptrs[nextChild];
                if (((s32 (*)(s32, s32))compare)((s32)lastItem, (s32)nextChildPtr[-1]) >= 0) break;
                void** lastHolePtr = &ptrs[lastHole];
                lastHole = nextChild;
                nextChild <<= 1;
                lastHolePtr[-1] = nextChildPtr[-1];
            } while (ptrNum >= nextChild);
        }
        ptrs[lastHole - 1] = lastItem;
    }
}
