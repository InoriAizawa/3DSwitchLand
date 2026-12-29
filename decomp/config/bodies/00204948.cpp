static inline void copyLight(al::AreaLight* to, const al::AreaLight& from)
{
    to->mName = from.mName;
    to->mInterpolateStep = from.mInterpolateStep;
    to->mPlayerLight.copy(from.mPlayerLight);
    to->mCharaLight.copy(from.mCharaLight);
    to->mObjLight.copy(from.mObjLight);
}

void al::adjustAreaLightHeap(al::AreaLight* lights, s32 hole, s32 num, al::AreaLight value, void* isLess)
{
    bool (*less)(const al::AreaLight&, const al::AreaLight&) = (bool (*)(const al::AreaLight&, const al::AreaLight&))isLess;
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

    al::AreaLight pushed = value;
    s32 parent = (hole - 1) / 2;
    while (hole > top && less(lights[parent], pushed)) {
        copyLight(&lights[hole], lights[parent]);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    copyLight(&lights[hole], pushed);
}
