#include "Player/PlayerRollingCheckerHolder.hpp"

#include "Player/PlayerRollingAttackChecker.hpp"

PlayerRollingCheckerHolder::PlayerRollingCheckerHolder(PlayerRollingAttackChecker* rollingChecker)
{
    mRollingChecker = rollingChecker;
}
