#include "Library/Collision/CollidedWall.hpp"

#include "Item/Collider.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerCollision.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

sead::Vector3f* al::getCollidedWallNormal(al::LiveActor* actor)
{
    return &actor->mCollider->mWallHitInfo.mTriangle.getFaceNormal();
}

sead::Vector3f* al::getCollidedWallPos(al::LiveActor* actor)
{
    return &actor->mCollider->mWallHitInfo.mHitPosition;
}

void rp::movePuppetInAirNoGround(PlayerBindPuppet* puppet)
{
    PlayerCollision* collision = puppet->getCollision();
    collision->moveInAirNoGround();
}

s32 al::getPlayingBgmKeyNumber()
{
    return al::getSceneAudio()->mBgmDirector->getPlayingKeyNumber();
}

void rp::createBlockRailHolder()
{
    al::createSceneObj(cSceneObjId_BlockRailHolder);
}
