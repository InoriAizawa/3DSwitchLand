#include "Player/PlayerPuppetAnim.hpp"

#include "Camera/SceneCameraUtil.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerModel.hpp"
#include "Player/PlayerModelHolder.hpp"
#include "Player/PlayerPropertyFront.hpp"
#include "Types.hpp"

// Leaves the player as it stands and takes its particles away.
void PlayerPuppet::stopAnim()
{
    PlayerModelHolder* modelHolder = mPlayer->mModelHolder;
    al::setSklAnimFrameRate(modelHolder->mModels[modelHolder->mFigure], false, 0.0f);
    PlayerModelHolder* modelHolder2 = mPlayer->mModelHolder;
    al::IUseEffectKeeper* models = (al::IUseEffectKeeper*)(void*)modelHolder2->mModels[modelHolder2->mFigure];
    if (models) models = (al::IUseEffectKeeper*)((u8*)models + 0x4);
    al::tryKillEmitterAndParticleAll(models);
}
