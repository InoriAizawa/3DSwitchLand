#include "Player/PlayerActor.hpp"
#include "Player/PlayerSound.hpp"
#include "Player/PlayerStateInfo.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActor::startTailAttack()
{
    s32 seName[3];
    mIsTailAttack = 1;
    mTailAttackFrame = 0;
    PlayerStateInfo* stateInfo = mStateInfo;
    if (stateInfo->isSwim() || stateInfo->isSwimSurface()) {
        PlayerSound* sound = mSound;
        new (((sead::SafeString*)seName)) sead::SafeString("SePmTailAttackAddWater");
        sound->startSe((*(sead::SafeString*)seName));
    }
}

void PlayerActor::invalidateTailAttackSensor()
{
    mTailAttackFlags &= ~2;
}

void PlayerActor::validateTailAttackSensor()
{
    mTailAttackFlags |= 2;
}
