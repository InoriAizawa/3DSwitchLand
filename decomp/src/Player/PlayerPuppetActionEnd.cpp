#include "Player/PlayerPuppetActionEnd.hpp"

#include "Camera/SceneCameraUtil.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerModel.hpp"
#include "Player/PlayerModelHolder.hpp"

bool PlayerPuppet::isActionEnd()
{
    PlayerModelHolder* modelHolder = mPlayer->mModelHolder;
    return al::isActionEnd(modelHolder->mModels[modelHolder->mFigure]);
}
