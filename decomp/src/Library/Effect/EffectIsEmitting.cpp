#include "Library/Effect/EffectIsEmitting.hpp"

#include "Library/Effect/EffectEmitEmitter.hpp"
#include "Library/Effect/EffectKeeperFind.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Types.hpp"

bool al::isEffectEmitting(al::IUseEffectKeeper* user, const char* effectName)
{
    al::Effect* effect = user->getEffectKeeper()->findEffect(effectName);
    s32 i = 0;
    if (effect->mEmitterNum > 0) {
        while (!effect->mEmitters[i]->isAlive()) {
            i++;
            if (effect->mEmitterNum <= i) return false;
        }
        return true;
    }
    return false;
}
