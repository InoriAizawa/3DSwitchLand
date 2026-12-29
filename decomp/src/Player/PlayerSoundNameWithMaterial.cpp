#include "Player/PlayerSoundNameWithMaterial.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerGroundFollower.hpp"
#include "System/GameSystem.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 PlayerSoundNameWithMaterial::convertSoundId(s32 soundId)
{
    PlayerCollisionHit groundHit2;
    PlayerCollisionHit groundHit;
    s32 soundCode;
    s32 floorCode;
    s32 convertedId = soundId;
    PlayerCollision* collision = mCollision;
    if (!collision->isOnGround()) {
        soundCode = mSoundCode;
    } else {
        groundHit.mNormal.x = 0.0f;
        groundHit.mNormal.y = 0.0f;
        groundHit.mNormal.z = 0.0f;
        groundHit.mFloorCode = 0;
        groundHit.mWallCode = 0;
        groundHit.mSoundCode = 0;
        groundHit.mCollisionParts = NULL;
        PlayerCollision* collision2 = mCollision;
        collision2->getGroundHit(&groundHit);
        soundCode = groundHit.mSoundCode;
        mSoundCode = soundCode;
    }
    PlayerCollision* collision3 = mCollision;
    if (!collision3->isOnGround()) {
        floorCode = mFloorCode;
    } else {
        groundHit2.mNormal.x = 0.0f;
        groundHit2.mNormal.y = 0.0f;
        groundHit2.mNormal.z = 0.0f;
        groundHit2.mFloorCode = 0;
        groundHit2.mWallCode = 0;
        groundHit2.mSoundCode = 0;
        groundHit2.mCollisionParts = NULL;
        PlayerCollision* collision4 = mCollision;
        collision4->getGroundHit(&groundHit2);
        floorCode = groundHit2.mFloorCode;
        mFloorCode = floorCode;
    }
    const char* soundCodeName = rp::getSoundCodeName(soundCode);
    s32 v5 = floorCode;
    s32 v6 = 2;
    if (v5 != v6) {
        v5 = floorCode;
        v6 = 3;
    }
    const char* materialName = soundCodeName;
    if (v5 == v6) materialName = rp::getFloorCodeName(floorCode);
    sead::FormatFixedSafeString<128> soundName("%sAt%s", al::getSoundName(convertedId), materialName);
    s32 materialSoundId = al::getSoundId(soundName);
    if (materialSoundId != cInvalidSoundId) convertedId = materialSoundId;
    return convertedId;
}

PlayerSoundNameWithMaterial::PlayerSoundNameWithMaterial()
{
    mCollision = NULL;
    mSoundCode = 0;
    mFloorCode = 0;
}

const char* rp::getFloorCodeName(s32 floorCode)
{
    return sFloorCodeNames[floorCode];
}

const char* rp::getSoundCodeName(s32 soundCode)
{
    return sSoundCodeNames[soundCode];
}
