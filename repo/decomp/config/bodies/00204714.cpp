static inline void copyLight(al::MapLight* to, const al::MapLight& from)
{
    to->mName = from.mName;
    to->mLight.copy(from.mLight);
}

void al::adjustMapLightHeap(al::MapLight* lights, s32 hole, s32 num, al::MapLight value, void* isLess)
{
    bool (*less)(const al::MapLight&, const al::MapLight&) = (bool (*)(const al::MapLight&, const al::MapLight&))isLess;
    s32 top = hole;
    s32 child = 2 * hole + 2;
    while (child < num) {
        if (less(lights[child], lights[child - 1])) child--;
        copyLight(&lights[hole], lights[child]);
        hole = child;
        child = 2 * child + 2;
    }
    if (child == num) {
        copyLight(&lights[hole], lights[child - 1]);
        hole = child - 1;
    }

    al::MapLight pushed = value;
    s32 parent = (hole - 1) / 2;
    while (hole > top && less(lights[parent], pushed)) {
        copyLight(&lights[hole], lights[parent]);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    copyLight(&lights[hole], pushed);
}
