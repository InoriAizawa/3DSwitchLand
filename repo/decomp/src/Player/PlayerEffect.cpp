#include "Player/PlayerEffect.hpp"

#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Effect/EffectIsEmitting.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerModelHolder.hpp"
#include "Raw.hpp"
#include "Types.hpp"

PlayerEffect::PlayerEffect(PlayerModelHolder* modelHolder)
{
    mModelHolder = modelHolder;
}

void PlayerEffect::tryDelete(const char* name)
{
    PlayerModelHolder* modelHolder = mModelHolder;
    al::IUseEffectKeeper* models = (al::IUseEffectKeeper*)(void*)modelHolder->mModels[modelHolder->mFigure];
    if (models) models = (al::IUseEffectKeeper*)((u8*)models + 0x4);
    al::tryDeleteEffect(models, name);
}

void PlayerEffect::emit(const char* name)
{
    PlayerModelHolder* modelHolder = mModelHolder;
    al::IUseEffectKeeper* models = (al::IUseEffectKeeper*)(void*)modelHolder->mModels[modelHolder->mFigure];
    if (models) models = (al::IUseEffectKeeper*)((u8*)models + 0x4);
    al::emitEffect(models, name, NULL);
}

bool PlayerEffect::isAlive(const char* name)
{
    PlayerModelHolder* modelHolder = mModelHolder;
    al::IUseEffectKeeper* models = (al::IUseEffectKeeper*)(void*)modelHolder->mModels[modelHolder->mFigure];
    if (models) models = (al::IUseEffectKeeper*)((u8*)models + 0x4);
    return al::isEffectEmitting(models, name);
}
