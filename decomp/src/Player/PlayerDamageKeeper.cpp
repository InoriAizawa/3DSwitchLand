#include "Player/PlayerDamageKeeper.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Camera/CameraShakeMiddle.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerDamageInvalidTimer.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerSound.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerDamageKeeper::startInvalid()
{
    PlayerDamageInvalidTimer* damageInvalidTimer = mDamageInvalidTimer;
    PlayerConst* playerConst = rp::getPlayerConst();
    s32 damageInvalidFrame = playerConst->getDamageInvalidFrame();
    damageInvalidTimer->start(damageInvalidFrame);
}

void PlayerDamageKeeper::damage()
{
    s32 string3[2];
    s32 string2[2];
    s32 string[2];
    if (mFigureStatus->mFigure == cPlayerFigure_Mini) {
        mIsLastDamage = true;
    } else {
        PlayerSound* sound = mSound;
        s32 v2 = sound->isInWater();
        PlayerSound* sound2 = mSound;
        field<s32>(((sead::SafeString*)string), 0x0) = (s32)data_003D9C3C;
        if (v2 == 0) {
            ((sead::SafeString*)string)->mStringTop = "SePvDamageS";
            sound2->startSe((*(sead::SafeString*)string));
            PlayerSound* sound3 = mSound;
            new (((sead::SafeString*)string2)) sead::SafeString("SePmDamageS");
            sound3->startSe((*(sead::SafeString*)string2));
        } else {
            ((sead::SafeString*)string)->mStringTop = "SePvDamageSWater";
            sound2->startSe((*(sead::SafeString*)string));
            PlayerSound* sound4 = mSound;
            new (((sead::SafeString*)string3)) sead::SafeString("SePmDamageSWater");
            sound4->startSe((*(sead::SafeString*)string3));
        }
    }
    mFigureStatus->damage();
    if (0 != 0) return;
    rp::startCameraShakeMiddle();
}

PlayerDamageKeeper::PlayerDamageKeeper(PlayerFigureStatus* figureStatus, PlayerDamageInvalidTimer* damageInvalidTimer, PlayerSound* sound)
{
    mIsLastDamage = false;
    mFigureStatus = figureStatus;
    mDamageInvalidTimer = damageInvalidTimer;
    mSound = sound;
}

void PlayerFigureStatus::damage()
{
    PlayerFigure b10;
    s32 bc;
    s32* p = unk8;
    b10 = mFigure;
    ((void (*)(s32, s32, s32))field<s32>(*p, 0x0))((s32)&bc, (s32)p, (s32)&b10);
    mNextFigure = (PlayerFigure)bc;
    mChangeState = 2;
}

bool PlayerDamageKeeper::isLastDamage()
{
    return mIsLastDamage;
}
