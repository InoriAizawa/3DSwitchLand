typedef bool (*IsLessAreaLight)(const al::AreaLight&, const al::AreaLight&);

static inline void copyLight(al::AreaLight* to, const al::AreaLight& from)
{
    to->mName = from.mName;
    to->mInterpolateStep = from.mInterpolateStep;
    to->mPlayerLight.copy(from.mPlayerLight);
    to->mCharaLight.copy(from.mCharaLight);
    to->mObjLight.copy(from.mObjLight);
}

static inline s32 countAreaLight(const al::AreaLight* begin, const al::AreaLight* end)
{
    return ((const u8*)end - (const u8*)begin) / (s32)sizeof(al::AreaLight);
}

static inline const al::AreaLight& medianAreaLight(const al::AreaLight& a, const al::AreaLight& b, const al::AreaLight& c, IsLessAreaLight isLess)
{
    if (isLess(a, b)) {
        if (isLess(b, c)) return b;
        return isLess(a, c) ? c : a;
    }
    if (isLess(a, c)) return a;
    return isLess(b, c) ? c : b;
}

// Puts what is less than the pivot in front; returns where the others begin.
static inline al::AreaLight* partitionAreaLight(al::AreaLight* begin, al::AreaLight* end, al::AreaLight pivot, IsLessAreaLight isLess)
{
    for (;;) {
        while (isLess(*begin, pivot)) begin++;
        do {
            end--;
        } while (isLess(pivot, *end));
        if (begin >= end) return begin;
        al::AreaLight swapped = *begin;
        copyLight(begin, *end);
        copyLight(end, swapped);
        begin++;
    }
}

static inline void heapSortAreaLight(al::AreaLight* begin, al::AreaLight* end, void* isLess)
{
    s32 num = countAreaLight(begin, end);
    for (s32 i = num / 2 - 1; i >= 0; i--) al::adjustAreaLightHeap(begin, i, num, begin[i], isLess);
    while (countAreaLight(begin, end) > 1) {
        end--;
        al::AreaLight last = *end;
        copyLight(end, *begin);
        al::adjustAreaLightHeap(begin, 0, countAreaLight(begin, end), last, isLess);
    }
}

void al::sortAreaLight(al::AreaLight* begin, al::AreaLight* end, s32 depthLimit, void* isLess)
{
    // Up to 16 are left to the insertion sort that follows.
    while (countAreaLight(begin, end) > 16) {
        if (depthLimit == 0) {
            heapSortAreaLight(begin, end, isLess);
            return;
        }
        const al::AreaLight& pivot = medianAreaLight(begin[0], begin[countAreaLight(begin, end) / 2], end[-1], (IsLessAreaLight)isLess);
        al::AreaLight* middle = partitionAreaLight(begin, end, pivot, (IsLessAreaLight)isLess);
        al::sortAreaLight(middle, end, depthLimit, isLess);
        end = middle;
        depthLimit /= 2;
    }
}
