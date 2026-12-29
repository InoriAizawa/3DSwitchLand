#include "Layout/PhotoNumberSort.hpp"

#include "Types.hpp"

// Sorts by the number, down to runs of 16 that the caller puts in order itself.
void rp::introSortPhotoFileNumbers(u32* begin, u32* end, s32 depth)
{
    u32 rightValue;
    s32 v = (s32)((u8*)end + -(s32)begin);
    s32 depthLeft = depth;
    if (16 < v >> 2) {
        while (depthLeft != 0) {
            s32 num = (s32)((u8*)end + -(s32)begin) >> 2;
            u32* middle = &begin[((s32)(num + ((u32)num >> 0x1F)) >> 1)];
            s32 firstNumber = *begin & 0x3FFF;
            u32* left = begin;
            u32* right = end;
            u32* pivotPos = &end[-1];
            s32 lastNumber = end[-1] & 0x3FFF;
            s32 middleNumber = *middle & 0x3FFF;
            if ((u32)firstNumber >= (u32)middleNumber) {
                if ((u32)firstNumber < (u32)lastNumber) goto LA1;
                if ((u32)middleNumber < (u32)lastNumber) goto LA8;
            } else if ((u32)middleNumber >= (u32)lastNumber) {
                if ((u32)firstNumber < (u32)lastNumber) goto LA8;
                goto LA1;
            }
            pivotPos = middle;
            goto LA8;
        LA1:;
            pivotPos = begin;
        LA8:;
            s32 pivot = *pivotPos & 0x3FFF;
            for (;;) {
                u32 leftValue = *left;
                if ((leftValue & 0x3FFF) < (u32)pivot) {
                    left = &left[1];
                } else {
                    do {
                        rightValue = right[-1];
                        right = &right[-1];
                    } while ((u32)pivot < (rightValue & 0x3FFF));
                    if (left >= right) break;
                    u32* swapPos = left;
                    left = &left[1];
                    *swapPos = *right;
                    *right = leftValue;
                }
            }
            rp::introSortPhotoFileNumbers(left, end, depthLeft);
            end = left;
            depthLeft = (s32)(depthLeft + ((u32)depthLeft >> 0x1F)) >> 1;
            v = (s32)((u8*)left + -(s32)begin);
            if (16 >= v >> 2) return;
        }
        s32 heapSize = (s32)((u8*)end + -(s32)begin);
        if (2 <= heapSize >> 2) {
            s32 v11 = (heapSize >> 2) - 2;
            s32 root = (s32)(v11 + ((u32)v11 >> 0x1F)) >> 1;
            for (;;) {
                s32 hole = root;
                u32 rootValue = begin[root];
                s32 child = (root << 1) + 2;
                while (child < heapSize >> 2) {
                    u32* childPos = &begin[child];
                    s32 isLeftLarger = (*childPos & 0x3FFF) >= (childPos[-1] & 0x3FFF) ? 0 : 1;
                    if (isLeftLarger != 0) child--;
                    u32* holePos = &begin[hole];
                    u32 childValue = begin[child];
                    hole = child;
                    child = (child << 1) + 2;
                    *holePos = childValue;
                }
                if (child == heapSize >> 2) {
                    u32* lastHolePos = &begin[hole];
                    hole = child - 1;
                    *lastHolePos = begin[child - 1];
                }
                v = (s32)((s32)(hole + ((u32)(hole - 1) >> 0x1F)) - 1) >> 1;
                while (hole > root) {
                    u32 parentValue = begin[v];
                    if ((parentValue & 0x3FFF) >= (rootValue & 0x3FFF)) break;
                    begin[hole] = parentValue;
                    hole = v;
                    v = (s32)((s32)(v + ((u32)(v - 1) >> 0x1F)) - 1) >> 1;
                }
                begin[hole] = rootValue;
                if (root == 0) break;
                root--;
            }
        }
        if (1 < heapSize >> 2) {
            do {
                if (begin != end) {
                    u32 lastValue = end[-1];
                    s32 restNum = (s32)((u8*)end + -(s32)begin - 0x4) >> 2;
                    end[-1] = *begin;
                    s32 hole2 = 0;
                    s32 top = hole2;
                    s32 i = 2;
                    if (restNum > 2) {
                        do {
                            u32* childPos2 = &begin[i];
                            s32 isLeftLarger2 = (*childPos2 & 0x3FFF) >= (childPos2[-1] & 0x3FFF) ? 0 : 1;
                            if (isLeftLarger2 != 0) i--;
                            u32* holePos2 = &begin[hole2];
                            u32 childValue2 = begin[i];
                            hole2 = i;
                            i = (i << 1) + 2;
                            *holePos2 = childValue2;
                        } while (i < restNum);
                    }
                    if (i == restNum) {
                        u32* lastHolePos2 = &begin[hole2];
                        hole2 = i - 1;
                        *lastHolePos2 = begin[i - 1];
                    }
                    s32 parent = (s32)((s32)(hole2 + ((u32)(hole2 - 1) >> 0x1F)) - 1) >> 1;
                    while (hole2 > top) {
                        u32 parentValue2 = begin[parent];
                        if ((parentValue2 & 0x3FFF) >= (lastValue & 0x3FFF)) break;
                        begin[hole2] = parentValue2;
                        hole2 = parent;
                        parent = (s32)((s32)(parent + ((u32)(parent - 1) >> 0x1F)) - 1) >> 1;
                    }
                    begin[hole2] = lastValue;
                }
                end = &end[-1];
                v = (s32)((u8*)end + -(s32)begin);
            } while (1 < v >> 2);
        }
    }
}

// Sorts down to runs of 16 that the caller puts in order itself.
void rp::introSortPhotoDirectoryNumbers(s32* begin, s32* end, s32 depth)
{
    s32 rightValue;
    s32* swapPos;
    s32 v = (s32)((u8*)end + -(s32)begin);
    s32 depthLeft = depth;
    if (16 < v >> 2) {
        while (depthLeft != 0) {
            s32 firstNumber = *begin;
            s32 num = (s32)((u8*)end + -(s32)begin) >> 2;
            s32 lastNumber = end[-1];
            s32* left = begin;
            s32* right = end;
            s32* middle = &begin[((s32)(num + ((u32)num >> 0x1F)) >> 1)];
            s32* pivotPos = &end[-1];
            s32 middleNumber = *middle;
            if (firstNumber >= middleNumber) {
                if (firstNumber < lastNumber) goto L8A;
                if (middleNumber < lastNumber) goto L91;
            } else if (middleNumber >= lastNumber) {
                if (firstNumber < lastNumber) goto L91;
                goto L8A;
            }
            pivotPos = middle;
            goto L91;
        L8A:;
            pivotPos = begin;
        L91:;
            s32 pivot = *pivotPos;
            for (;;) {
                s32 leftValue = *left;
                if (leftValue < pivot) {
                    left = &left[1];
                } else {
                    do {
                        rightValue = right[-1];
                        right = &right[-1];
                    } while (rightValue > pivot);
                    swapPos = left;
                    if (left >= right) break;
                    left = &left[1];
                    *swapPos = rightValue;
                    *right = leftValue;
                }
            }
            rp::introSortPhotoDirectoryNumbers(swapPos, end, depthLeft);
            end = swapPos;
            depthLeft = (s32)(depthLeft + ((u32)depthLeft >> 0x1F)) >> 1;
            v = (s32)((u8*)swapPos + -(s32)begin);
            if (16 >= v >> 2) return;
        }
        s32 heapSize = (s32)((u8*)end + -(s32)begin);
        if (2 <= heapSize >> 2) {
            s32 v7 = (heapSize >> 2) - 2;
            s32 root = (s32)(v7 + ((u32)v7 >> 0x1F)) >> 1;
            for (;;) {
                s32 hole = root;
                s32 rootValue = begin[root];
                s32 child = (root << 1) + 2;
                while (child < heapSize >> 2) {
                    s32 isLeftLarger = begin[child] >= begin[child - 1] ? 0 : 1;
                    if (isLeftLarger != 0) child--;
                    begin[hole] = begin[child];
                    hole = child;
                    child = (child << 1) + 2;
                }
                if (child == heapSize >> 2) {
                    begin[hole] = begin[child - 1];
                    hole = child - 1;
                }
                v = (s32)((s32)(hole + ((u32)(hole - 1) >> 0x1F)) - 1) >> 1;
                while (hole > root) {
                    s32 parentValue = begin[v];
                    if (parentValue >= rootValue) break;
                    begin[hole] = parentValue;
                    hole = v;
                    v = (s32)((s32)(v + ((u32)(v - 1) >> 0x1F)) - 1) >> 1;
                }
                begin[hole] = rootValue;
                if (root == 0) break;
                root--;
            }
        }
        if (1 < heapSize >> 2) {
            do {
                if (begin != end) {
                    s32 lastValue = end[-1];
                    s32 restNum = (s32)((u8*)end + -(s32)begin - 0x4) >> 2;
                    end[-1] = *begin;
                    s32 hole2 = 0;
                    s32 top = hole2;
                    s32 i = 2;
                    if (restNum > 2) {
                        do {
                            s32 isLeftLarger2 = begin[i] >= begin[i - 1] ? 0 : 1;
                            if (isLeftLarger2 != 0) i--;
                            begin[hole2] = begin[i];
                            hole2 = i;
                            i = (i << 1) + 2;
                        } while (i < restNum);
                    }
                    if (i == restNum) {
                        begin[hole2] = begin[i - 1];
                        hole2 = i - 1;
                    }
                    s32 parent = (s32)((s32)(hole2 + ((u32)(hole2 - 1) >> 0x1F)) - 1) >> 1;
                    while (hole2 > top) {
                        s32 parentValue2 = begin[parent];
                        if (parentValue2 >= lastValue) break;
                        begin[hole2] = parentValue2;
                        hole2 = parent;
                        parent = (s32)((s32)(parent + ((u32)(parent - 1) >> 0x1F)) - 1) >> 1;
                    }
                    begin[hole2] = lastValue;
                }
                end = &end[-1];
                v = (s32)((u8*)end + -(s32)begin);
            } while (1 < v >> 2);
        }
    }
}
