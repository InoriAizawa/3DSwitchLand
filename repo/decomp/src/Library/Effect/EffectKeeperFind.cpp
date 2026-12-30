#include "Library/Effect/EffectKeeperFind.hpp"

#include "Library/Anim/AnimResourceInit.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::AnimPlayerSimple::isAnimOneTime(const char* animName)
{
    al::AnimResource* animResource = mResourceTable->find(animName);
    return field<u8>(animResource->mResource, 0x10) == 0 ? 1 : 0;
}

al::Effect* al::EffectKeeper::findEffect(const char* effectName)
{
    s32 i = 0;
    if (mEffectNum > 0) {
        while (!al::isEqualString(effectName, mEffects[i]->mName)) {
            i++;
            if (mEffectNum <= i) return NULL;
        }
        return mEffects[i];
    }
    return NULL;
}
