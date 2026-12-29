#include "Player/PlayerThrowerRef.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerActionGraphCurrent.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerBoomerangThrower.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionMsgSender.hpp"
#include "Player/PlayerFloorTouchMsgSender.hpp"
#include "Player/PlayerGroundFollower.hpp"
#include "Player/PlayerHipDropMsgSender.hpp"
#include "Player/PlayerModelHolder.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerRollingMsgSender.hpp"
#include "Player/PlayerStateInfo.hpp"
#include "Player/PlayerThrowObjPool.hpp"
#include "Player/PlayerThrowerRefIsThrowable.hpp"
#include "Player/PlayerTouchMsgSender.hpp"
#include "Player/PlayerUpperPunchChecker.hpp"
#include "Player/PlayerUpperPunchMsgSender.hpp"
#include "Player/PlayerWaterFlow.hpp"
#include "Player/PlayerWaterHeightChecker.hpp"
#include "Types.hpp"

// Object 003A8C44 stands in for the fire balls until PlayerActor::initPlayer has made them.
void PlayerFireBallThrowerRef::throwObj()
{
    PlayerThrowObjPool* thrower = mThrower;
    thrower->throwObj();
}

// Object 003A8C54 stands in for the boomerang until PlayerActor::initPlayer has made it.
void PlayerBoomerangThrowerRef::startThrow()
{
    PlayerBoomerangThrower* thrower = mThrower;
    thrower->startThrow();
}

// PlayerParts::update calls it once the player's collision has moved.
void PlayerAfterMoveUpdater::update()
{
    PlayerCollisionHit playerCollisionHit;
    bool isOnGround;
    PlayerActor* player = mPlayer;
    PlayerCollision* collision = player->mParts->mCollision;
    if (collision->isOnGround()) {
        playerCollisionHit.mNormal.x = 0.0f;
        playerCollisionHit.mNormal.y = 0.0f;
        playerCollisionHit.mNormal.z = 0.0f;
        playerCollisionHit.mFloorCode = 0;
        playerCollisionHit.mWallCode = 0;
        playerCollisionHit.mSoundCode = 0;
        playerCollisionHit.mCollisionParts = NULL;
        PlayerCollision* collision2 = player->mParts->mCollision;
        collision2->getGroundHit(&playerCollisionHit);
        const char* groundMaterialName = al::getMaterialCodeName(playerCollisionHit.mFloorCode, playerCollisionHit.mSoundCode);
        PlayerModelHolder* modelHolder = player->mModelHolder;
        al::IUseEffectKeeper* model = (al::IUseEffectKeeper*)(void*)modelHolder->mModels[modelHolder->mFigure];
        const char* materialName = groundMaterialName;
        if (model) model = (al::IUseEffectKeeper*)((u8*)model + 0x4);
        al::setEffectMaterialCode(model, materialName);
    }
    PlayerActor* player2 = mPlayer;
    PlayerStateInfo* stateInfo = player2->mStateInfo;
    bool isSwim = stateInfo->isSwim();
    PlayerModelHolder* modelHolder2 = player2->mModelHolder;
    al::IUseEffectKeeper* currentModel = (al::IUseEffectKeeper*)(void*)modelHolder2->mModels[modelHolder2->mFigure];
    s32 isInWater = isSwim;
    if (currentModel) currentModel = (al::IUseEffectKeeper*)((u8*)currentModel + 0x4);
    al::setEffectInWater(currentModel, isInWater);
    PlayerActor* player3 = mPlayer;
    PlayerProperty* property = player3->mParts->mProperty;
    player3->mWaterHeightChecker->update(property->mPosition, property->mOppositeGravity);
    PlayerActor* player4 = mPlayer;
    player4->mWaterFlow->update(player4->mParts->mProperty->mPosition);
    PlayerActor* player5 = mPlayer;
    PlayerAction* currentAction = player5->mParts->mActionGraph->getCurrentAction();
    player5->mUpperPunchChecker->update(currentAction);
    PlayerFloorTouchMsgSender* floorTouchMsgSender = player5->mFloorTouchMsgSender;
    PlayerCollisionMsgSender* collisionMsgSender = player5->mCollisionMsgSender;
    floorTouchMsgSender->send(collisionMsgSender);
    PlayerRollingMsgSender* rollingMsgSender = player5->mRollingMsgSender;
    bool isAccepted = rollingMsgSender->send(collisionMsgSender);
    PlayerParts* parts = player5->mParts;
    if (isAccepted) {
        parts->mIsRollingAttackAccepted = true;
    } else {
        parts->mIsRollingAttackAccepted = false;
    }
    PlayerTouchMsgSender* touchMsgSender = player5->mTouchMsgSender;
    touchMsgSender->send(collisionMsgSender);
    PlayerHipDropMsgSender* hipDropMsgSender = player5->mHipDropMsgSender;
    hipDropMsgSender->send(collisionMsgSender);
    PlayerUpperPunchMsgSender* upperPunchMsgSender = player5->mUpperPunchMsgSender;
    upperPunchMsgSender->vf00(collisionMsgSender);
    mPlayer->checkDamageFloor();
    PlayerActor* player6 = mPlayer;
    PlayerCollision* collision3 = player6->mParts->mCollision;
    isOnGround = collision3->isOnGround();
    player6->mMoveEffect->setOnGround(isOnGround);
}
