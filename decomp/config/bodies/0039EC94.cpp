typedef bool (*IsLessHitInfo)(const al::SphereMoveHitInfo&, const al::SphereMoveHitInfo&);

static inline s32 countHitInfo(const al::SphereMoveHitInfo* begin, const al::SphereMoveHitInfo* end)
{
    return ((const u8*)end - (const u8*)begin) / (s32)sizeof(al::SphereMoveHitInfo);
}

static inline const al::SphereMoveHitInfo& medianHitInfo(const al::SphereMoveHitInfo& a, const al::SphereMoveHitInfo& b, const al::SphereMoveHitInfo& c, IsLessHitInfo isLess)
{
    if (isLess(a, b)) {
        if (isLess(b, c)) return b;
        return isLess(a, c) ? c : a;
    }
    if (isLess(a, c)) return a;
    return isLess(b, c) ? c : b;
}

// Puts what is less than the pivot in front; returns where the others begin.
static inline al::SphereMoveHitInfo* partitionHitInfo(al::SphereMoveHitInfo* begin, al::SphereMoveHitInfo* end, al::SphereMoveHitInfo pivot, IsLessHitInfo isLess)
{
    for (;;) {
        while (isLess(*begin, pivot)) begin++;
        do {
            end--;
        } while (isLess(pivot, *end));
        if (begin >= end) return begin;
        al::SphereMoveHitInfo swapped = *begin;
        *begin = *end;
        *end = swapped;
        begin++;
    }
}

static inline void heapSortHitInfo(al::SphereMoveHitInfo* begin, al::SphereMoveHitInfo* end, void* isLess)
{
    s32 num = countHitInfo(begin, end);
    for (s32 i = num / 2 - 1; i >= 0; i--) al::adjustSphereMoveHitInfoHeap(begin, i, num, begin[i], isLess);
    while (countHitInfo(begin, end) > 1) {
        end--;
        al::SphereMoveHitInfo last = *end;
        *end = *begin;
        al::adjustSphereMoveHitInfoHeap(begin, 0, countHitInfo(begin, end), last, isLess);
    }
}

void al::sortSphereMoveHitInfo(al::SphereMoveHitInfo* begin, al::SphereMoveHitInfo* end, s32 depthLimit, void* isLess)
{
    // Up to 16 are left to the insertion sort that follows.
    while (countHitInfo(begin, end) > 16) {
        if (depthLimit == 0) {
            heapSortHitInfo(begin, end, isLess);
            return;
        }
        const al::SphereMoveHitInfo& pivot = medianHitInfo(begin[0], begin[countHitInfo(begin, end) / 2], end[-1], (IsLessHitInfo)isLess);
        al::SphereMoveHitInfo* middle = partitionHitInfo(begin, end, pivot, (IsLessHitInfo)isLess);
        al::sortSphereMoveHitInfo(middle, end, depthLimit, isLess);
        end = middle;
        depthLimit /= 2;
    }
}
