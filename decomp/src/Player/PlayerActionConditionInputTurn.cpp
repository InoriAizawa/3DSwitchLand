#include "Player/PlayerActionConditionInputTurn.hpp"

#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PuppetControl.hpp"
#include "Types.hpp"

bool PlayerActionConditionInputTurn::isMet()
{
    sead::Vector3f inputDir;
    s32 isTurn;
    PlayerInput* input = mInput;
    sead::Vector3f* moveInput = &input->getMoveInput();
    f32 inputX = moveInput->x;
    f32 y = moveInput->y;
    inputDir.z = moveInput->z;
    inputDir.x = inputX;
    inputDir.y = y;
    al::verticalizeVec(&inputDir, mProperty->mUpVec, inputDir);
    if (!al::normalizeOrZero(&inputDir)) {
        PlayerConst* playerConst = rp::getPlayerConst();
        f32 turnStartDegree_ = playerConst->getTurnStartDegree();
        sead::Vector3f* frontVec = &mProperty->mFrontVec;
        f32 dot = inputDir.x * frontVec->x + inputDir.y * frontVec->y + inputDir.z * frontVec->z;
        if (dot <= cosF(turnStartDegree_ * 0.017453292f)) {
            isTurn = 1;
            return isTurn;
        }
    }
    isTurn = 0;
    return isTurn;
}

PlayerActionConditionInputTurn::PlayerActionConditionInputTurn(PlayerInput* input, PlayerProperty* property)
{
    mInput = input;
    mProperty = property;
}
