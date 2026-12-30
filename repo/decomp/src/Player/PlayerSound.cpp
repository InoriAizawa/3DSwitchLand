#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Sound/SeStop.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHolder.hpp"
#include "Player/PlayerSound.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerSound::setPowerUpInRoom(bool isPowerUpInRoom)
{
    mIsPowerUpInRoom = isPowerUpInRoom;
}

al::Se* PlayerSound::startSystemSe(s32 kind)
{
    const char* seName;
    if (kind == 0) {
        bool isPowerUpInRoom = mIsPowerUpInRoom;
        mIsPowerUpInRoom = false;
        seName = isPowerUpInRoom ? "SeSyPowerUpInRoom" : "SeSyPowerUp";
    } else {
        if (kind != 1) return NULL;
        seName = "SeOjSyPowerDown";
    }
    if (seName) {
        const char* playSeName = seName;
        PlayerModelHolder* modelHolder = mModelHolder;
        al::IUseAudioKeeper* audioKeeper = (al::IUseAudioKeeper*)(void*)modelHolder->mModels[modelHolder->mFigure];
        if (audioKeeper) audioKeeper = (al::IUseAudioKeeper*)((u8*)audioKeeper + 0x8);
        return al::startSeByName(audioKeeper, playSeName);
    }
    return NULL;
}

void PlayerSound::clearPowerUpInRoom()
{
    mIsPowerUpInRoom = false;
}

void PlayerSound::init(PlayerModelHolder* modelHolder, PlayerInput* input)
{
    mModelHolder = modelHolder;
    mInput = input;
}

bool PlayerSound::isInWater()
{
    return mIsInWater;
}

PlayerSound::PlayerSound()
{
    mModelHolder = NULL;
    mInput = NULL;
    mLastMoveFrame = 0.0f;
    mIsPowerUpInRoom = false;
    mIsInWater = false;
    mIsInWaterBefore = false;
}

void PlayerSound::stopSe(const sead::SafeString& name, s32 fadeFrame)
{
    PlayerModelHolder* modelHolder = mModelHolder;
    al::IUseAudioKeeper* models = (al::IUseAudioKeeper*)(void*)modelHolder->mModels[modelHolder->mFigure];
    if (models) models = (al::IUseAudioKeeper*)((u8*)models + 0x8);
    al::stopSeByName(models, name, fadeFrame);
}

void PlayerSound::holdSe(const sead::SafeString& name, s32 frame)
{
    PlayerModelHolder* modelHolder = mModelHolder;
    al::IUseAudioKeeper* models = (al::IUseAudioKeeper*)(void*)modelHolder->mModels[modelHolder->mFigure];
    if (models) models = (al::IUseAudioKeeper*)((u8*)models + 0x8);
    al::holdSeByName(models, name, frame);
}

al::Se* PlayerSound::startSe(const sead::SafeString& name)
{
    PlayerModelHolder* modelHolder = mModelHolder;
    al::IUseAudioKeeper* models = (al::IUseAudioKeeper*)(void*)modelHolder->mModels[modelHolder->mFigure];
    if (models) models = (al::IUseAudioKeeper*)((u8*)models + 0x8);
    return al::startSeByName(models, name);
}
