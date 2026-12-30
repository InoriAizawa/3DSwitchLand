#include "Library/Effect/EffectSystemResourceInfo.hpp"

#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Eft/Resource.hpp"
#include "Library/Nw/ResEmitterSet.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Util/StructInits.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::EffectSystem::initResourceInfo(al::EffectResourceInfo* resourceInfo)
{
    s32 isInfiniteEmission;
    s32 setId = mSystem->SearchEmitterSetID(resourceInfo->mResourceName, 0);
    s32 v3 = setId * 5;
    resourceInfo->mResourceId = setId;
    s32 emitterNumOffset = (v3 << 3) + 8;
    s32 isInfiniteLife = 0;
    nw::eft::ResEmitterSet* setTable = (*mSystem->mResources)->mEmitterSets;
    s32 emitterIndex = isInfiniteLife;
    s32 emitterNum = field<s32>(setTable, emitterNumOffset);
    if (emitterNum > 0) {
        s32 emitterTable = field<s32>(setTable, v3 * 8 + 0x4);
        while (field<s32>(field<s32>(emitterTable, emitterIndex * 8 + 0x4), 0x74) != 0x7FFFFFFF) {
            emitterIndex++;
            if (emitterNum <= emitterIndex) goto L25;
        }
        isInfiniteEmission = 1;
        goto L26;
    }
L25:;
    isInfiniteEmission = isInfiniteLife;
L26:;
    resourceInfo->mIsInfiniteEmission = isInfiniteEmission;
    nw::eft::ResEmitterSet* setTable2 = (*mSystem->mResources)->mEmitterSets;
    s32 i = 0;
    s32 emitterNum2 = field<s32>(setTable2, emitterNumOffset);
    if (emitterNum2 > 0) {
        s32 emitterTable2 = field<s32>(setTable2, v3 * 8 + 0x4);
        while (field<s32>(field<s32>(emitterTable2, i * 8 + 0x4), 0x84) != 0x7FFFFFFF) {
            i++;
            if (emitterNum2 <= i) goto L39;
        }
        isInfiniteLife = 1;
    }
L39:;
    resourceInfo->mIsInfiniteLife = isInfiniteLife;
}
