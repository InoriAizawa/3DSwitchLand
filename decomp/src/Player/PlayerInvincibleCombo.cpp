#include "Player/PlayerInvincibleCombo.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerSound.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerInvincibleCombo::reset()
{
    mCount = 0;
}

void PlayerInvincibleCombo::add(const sead::Vector3f& pos)
{
    s32 string[3];
    s32 v = mCount + 1;
    mCount = v;
    if ((u32)v > 4) rp::getOneUp(pos.x, pos.y, pos.z);
    s32 count = mCount;
    if ((u32)count > 2) {
        s32 v4 = count - 2;
        if (v4 < 0) {
            v4 = 0;
        } else if (v4 > 6) {
            v4 = 6;
        }
        PlayerSound* sound = mSound;
        new (((sead::SafeString*)string)) sead::SafeString("SeSyBeatEnemySequentially");
        al::setSeParam(sound->startSe((*(sead::SafeString*)string)), 0, (s16)v4);
    }
}

PlayerInvincibleCombo::PlayerInvincibleCombo(PlayerSound* sound)
{
    mSound = sound;
    mCount = 0;
}
