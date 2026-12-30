#include "Player/PlayerActionConditionHipDrop.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerArrowChecker.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Types.hpp"

bool PlayerActionConditionHipDrop::isMet()
{
    sead::Vector3f startSum;
    sead::Vector3f scaledUp;
    sead::Vector3f startOffset;
    sead::Vector3f start;
    sead::Vector3f arrow;
    sead::Vector3f scaledGravity;
    s32 result;
    PlayerInput* input = mInput;
    if (input->isTriggerStatue()) {
        PlayerArrowChecker* arrowChecker = mArrowChecker;
        sead::Vector3f* gravity = &mProperty->mGravity;
        PlayerConst* playerConst = rp::getPlayerConst();
        scaledGravity.setMul(*gravity, playerConst->getHipDropGroundHeightMin() + 75.0f);
        arrow = scaledGravity;
        PlayerProperty* property = mProperty;
        scaledUp.setMul(property->mOppositeGravity, 75.0f);
        startOffset = scaledUp;
        startSum.setAdd(property->mPosition, startOffset);
        start = startSum;
        if (!arrowChecker->check(start, arrow)) {
            result = 1;
            return result;
        }
    }
    result = 0;
    return result;
}

PlayerActionConditionHipDrop::PlayerActionConditionHipDrop(PlayerInput* input, PlayerProperty* property, PlayerArrowChecker* arrowChecker)
{
    mInput = input;
    mProperty = property;
    mArrowChecker = arrowChecker;
}
