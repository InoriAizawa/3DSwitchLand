#include "Player/PlayerActionConditionInputFront.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerProperty.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

bool PlayerActionConditionInputFront::isMet()
{
    sead::Vector3f inputDir;
    PlayerInput* input = mInput;
    s32 isFront = input->isMove();
    if (isFront != 0) {
        PlayerInput* input2 = mInput;
        sead::Vector3f* moveInput = &input2->getMoveInput();
        f32 inputX = moveInput->x;
        f32 inputY = moveInput->y;
        inputDir.z = moveInput->z;
        inputDir.x = inputX;
        inputDir.y = inputY;
        al::normalize(&inputDir);
        sead::Vector3f* frontVec = &mProperty->mFrontVec;
        isFront = inputDir.x * frontVec->x + inputDir.y * frontVec->y + inputDir.z * frontVec->z <= 0.70710677f ? 0 : 1;
    }
    return isFront;
}

PlayerActionConditionInputFront::PlayerActionConditionInputFront(PlayerInput* input, PlayerProperty* property)
{
    mInput = input;
    mProperty = property;
}
