static inline void copyLight(al::MapLight* to, const al::MapLight& from)
{
    to->mName = from.mName;
    to->mLight.copy(from.mLight);
}

void al::insertionSortMapLight(al::MapLight* begin, al::MapLight* end, void* isLess)
{
    bool (*less)(const al::MapLight&, const al::MapLight&) = (bool (*)(const al::MapLight&, const al::MapLight&))isLess;
    if (begin == end) return;
    for (al::MapLight* next = begin + 1; next != end; next++) {
        al::MapLight value = *next;
        if (less(value, *begin)) {
            // It is the smallest so far: all others go one up.
            al::MapLight* to = next + 1;
            al::MapLight* from = next;
            for (s32 i = next - begin; i > 0; i--) {
                --to;
                --from;
                copyLight(to, *from);
            }
            copyLight(begin, value);
        } else {
            al::MapLight inserted = value;
            al::MapLight* hole = next;
            for (al::MapLight* previous = next - 1; less(inserted, *previous); previous--) {
                copyLight(hole, *previous);
                hole = previous;
            }
            copyLight(hole, inserted);
        }
    }
}
