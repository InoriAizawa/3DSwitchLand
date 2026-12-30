#include "Player/PlayerTrampleCombo.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerSound.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerTrampleCombo::reset()
{
    mCount = 0;
}

void PlayerTrampleCombo::countUp(const sead::Vector3f& position)
{
    s32 seName[3];
    s32 nextCount = mCount + 1;
    mCount = nextCount;
    if ((u32)nextCount > 4) rp::getOneUp(position.x, position.y, position.z);
    s32 count = mCount;
    if ((u32)count > 2) {
        s32 seParam = count - 2;
        if (seParam < 0) {
            seParam = 0;
        } else if (seParam > 3) {
            seParam = 3;
        }
        PlayerSound* sound = mSound;
        new (((sead::SafeString*)seName)) sead::SafeString("SeSyBeatEnemySequentially");
        al::setSeParam(sound->startSe((*(sead::SafeString*)seName)), 0, (s16)seParam);
    }
}

PlayerTrampleCombo::PlayerTrampleCombo(PlayerSound* sound)
{
    mSound = sound;
    mCount = 0;
}
