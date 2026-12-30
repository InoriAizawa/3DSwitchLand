#include "Player/PlayerActionSwimHipDrop.hpp"
#include "Player/PlayerActionSwimHipDropState.hpp"

bool PlayerActionSwimHipDrop::isEnd()
{
    return mState == cPlayerActionSwimHipDropState_End ? 1 : 0;
}
