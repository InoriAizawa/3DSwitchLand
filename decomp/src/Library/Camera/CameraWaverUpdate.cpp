#include "Item/CoinChargerStart.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Types.hpp"

void al::CameraWaver::update(sead::LookAtCamera* lookAtCamera)
{
    s32 nextFrame;
    if (!al::isInAreaObj("CameraWaveArea", rp::getPlayerPos()) || !mIsEnable) {
        nextFrame = 0;
    } else {
        f32 posX = lookAtCamera->mPos.x;
        f32 posY = lookAtCamera->mPos.y;
        f32 posZ = lookAtCamera->mPos.z;
        f32 atX = lookAtCamera->mAt.x;
        f32 atY = lookAtCamera->mAt.y;
        f32 atZ = lookAtCamera->mAt.z;
        f32 waveSin = sinF((f32)mFrame * 1.5f * 0.017453292f);
        lookAtCamera->mPos.x = posX;
        f32 waveHeight = waveSin * 35.0f;
        lookAtCamera->mPos.y = posY + waveHeight;
        lookAtCamera->mPos.z = posZ;
        lookAtCamera->mAt.x = atX;
        lookAtCamera->mAt.y = atY + waveHeight;
        lookAtCamera->mAt.z = atZ;
        nextFrame = mFrame + 1;
    }
    mFrame = nextFrame;
}
