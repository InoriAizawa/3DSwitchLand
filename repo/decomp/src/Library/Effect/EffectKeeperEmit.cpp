#include "Library/Effect/EffectKeeperEmit.hpp"

#include "Library/Effect/EffectKeeperFind.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Types.hpp"

void al::EffectKeeper::emitEffect(const char* effectName, sead::Vector3f* pos)
{
    mIsNeedUpdate = true;
    s32 i = 0;
    if (mEffectNum > 0) {
        while (!al::isEqualString(effectName, mEffects[i]->mName)) {
            i++;
            if (mEffectNum <= i) return;
        }
        al::Effect* effects = mEffects[i];
        if (effects) effects->emit(pos);
    }
}

void al::deleteEffect(al::IUseEffectKeeper* user, const char* effectName)
{
    al::EffectKeeper* effectKeeper = user->getEffectKeeper();
    s32 i = 0;
    if (effectKeeper->mEffectNum > 0) {
        while (!al::isEqualString(effectName, effectKeeper->mEffects[i]->mName)) {
            i++;
            if (effectKeeper->mEffectNum <= i) return;
        }
        al::Effect* effects = effectKeeper->mEffects[i];
        if (effects) effects->tryDelete();
    }
}
