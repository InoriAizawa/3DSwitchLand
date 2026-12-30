#include "Player/PlayerActionDead.hpp"

#include "Layout/PaneMovementSound.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAreaChecker.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerCameraPosition.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerWearBox.hpp"
#include "Player/PuppetControl.hpp"

void PlayerActionDead::moveCollision()
{
    PlayerCollision* collision = mCollision;
    collision->moveNoCollision();
}

void PlayerActionDead::move()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    PlayerCameraPosition* cameraPosition = mCameraPosition;
    sead::Vector3f* position = &cameraPosition->getPosition();
    vector.setSub(*position, mProperty->mPosition);
    vector2 = vector;
    al::verticalizeVec(&vector2, mProperty->mUpVec, vector2);
    if (!al::normalizeOrZero(&vector2)) mProperty->mFrontVec = vector2;
}

PlayerActionDead::PlayerActionDead(IUsePlayerAnimator* animator, PlayerProperty* property, PlayerInput* input, PlayerCollision* collision, PlayerCameraPosition* cameraPosition, PlayerAreaChecker* areaChecker, PlayerWearBox* wearBox, PlayerAttack* attack)
{
    mAnimator = animator;
    mProperty = property;
    mInput = input;
    mCollision = collision;
    mCameraPosition = cameraPosition;
    mAreaChecker = areaChecker;
    mWearBox = wearBox;
    mAttack = attack;
}
