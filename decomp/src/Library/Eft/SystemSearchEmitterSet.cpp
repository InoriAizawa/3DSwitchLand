#include "Library/Eft/SystemSearchEmitterSet.hpp"

#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Eft/Resource.hpp"
#include "Library/Nw/ResEmitterSet.hpp"
#include "Library/Nw/ResEmitterSetData.hpp"
#include "Library/Sead/SafeStringCompare.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 nw::eft::System::SearchEmitterSetID(const sead::SafeString& name, s32 resId)
{
    s32 middle;
    nw::eft::Resource* resources = mResources[resId];
    s32 first = 0;
    s32 last = resources->mHeader->mEmitterSetNum;
    if (last >= 0) {
        for (;;) {
            middle = first + ((s32)(last - first + ((u32)(last - first) >> 0x1F)) >> 1);
            s32 compareResult = compareString(name, &resources->mNameTable[resources->mEmitterSets[middle].mData->mNameOffset]);
            if (compareResult > 0) {
                first = middle + 1;
            } else {
                if (compareResult >= 0) break;
                last = middle - 1;
                if (compareResult == 0) break;
            }
            if (first > last) return -1;
        }
        return middle;
    }
    return -1;
}
