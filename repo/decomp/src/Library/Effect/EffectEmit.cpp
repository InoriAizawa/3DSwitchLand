#include "Library/Effect/EffectEmit.hpp"

#include "Library/Effect/EffectEmitEmitter.hpp"
#include "Library/Effect/EffectKeeperFind.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Util/StructInits.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::Effect::emit(sead::Vector3f* pos)
{
    s32 i = 0;
    if (mEmitterNum > 0) {
        do {
            al::EffectEmitter* emitter = mEmitters[i];
            const char* materialType = emitter->mResourceInfo->mMaterialType;
            const char* materialName = mMaterialName.cstr();
            if ((((s32)materialType | (s32)materialName) == 0 || (materialType && materialName && al::isEqualString(materialType, materialName))) && emitter->isNeedEmit()) emitEmitter(emitter, pos);
            al::EffectResourceInfo* resourceInfo = emitter->mResourceInfo;
            i++;
            if (resourceInfo->mIsInfiniteEmission || resourceInfo->mIsInfiniteLife) mIsEmitting = true;
        } while (mEmitterNum > i);
    }
}

bool al::EffectKeeper::tryEmitEffect(const char* effectName, sead::Vector3f* pos)
{
    al::Effect* foundEffect;
    mIsNeedUpdate = true;
    s32 i = 0;
    if (mEffectNum > 0) {
        while (!al::isEqualString(effectName, mEffects[i]->mName)) {
            i++;
            if (mEffectNum <= i) goto L19;
        }
        foundEffect = mEffects[i];
        goto L1A;
    }
L19:;
    foundEffect = NULL;
L1A:;
    al::Effect* effect = foundEffect;
    s32 isEmitted = 0;
    s32 emitterIndex = isEmitted;
    if (foundEffect->mEmitterNum > 0) {
        do {
            al::EffectEmitter* emitter = effect->mEmitters[emitterIndex];
            const char* materialType = emitter->mResourceInfo->mMaterialType;
            const char* materialName = effect->mMaterialName.cstr();
            if ((((s32)materialType | (s32)materialName) == 0 || (materialType && materialName && al::isEqualString(materialType, materialName))) && emitter->isNeedEmit()) {
                effect->emitEmitter(emitter, pos);
                isEmitted = 1;
            }
            al::EffectResourceInfo* resourceInfo = emitter->mResourceInfo;
            emitterIndex++;
            if (resourceInfo->mIsInfiniteEmission || resourceInfo->mIsInfiniteLife) effect->mIsEmitting = true;
        } while (effect->mEmitterNum > emitterIndex);
    }
    return isEmitted;
}
