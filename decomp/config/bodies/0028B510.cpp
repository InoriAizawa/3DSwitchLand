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
