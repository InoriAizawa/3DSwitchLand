#include "Layout/PaneMovementSound.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/PaneMovementInputFunction.hpp"
#include "Layout/PaneMovementSoundCurve.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Nn/GxLowRequest.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Rail/BezierRailPartCalc.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SeStartWithPitch.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern const char* data_003F2DE0;

bool al::ByamlIter::tryGetFloatByKey(f32* value, const char* key)
{
    al::ByamlData byamlData;
    bool byamlDataByKey = getByamlDataByKey(&byamlData, key);
    if (byamlDataByKey) {
        if (byamlData.mType == 0xD2) {
            byamlDataByKey = true;
            *value = flt(byamlData.mValue);
        } else {
            byamlDataByKey = false;
        }
    }
    return byamlDataByKey;
}

bool al::tryGetByamlV2f(sead::Vector2f* vec, const al::ByamlIter& iter, const char* key)
{
    f32 vecX;
    f32 vecY;
    al::ByamlIter vecIter;
    s32 isFound = ((al::ByamlIter&)iter).tryGetIterByKey(&vecIter, key);
    if (isFound != 0) {
        vecX = 0.0f;
        s32 isAnyFound = 0;
        if (vecIter.tryGetFloatByKey(&vecX, (const char*)data_003A274C)) isAnyFound = 1;
        vecY = 0.0f;
        bool v6 = vecIter.tryGetFloatByKey(&vecY, (const char*)data_003A2750);
        f32 vecX2 = vecX;
        f32 vecY2 = vecY;
        if (v6) isAnyFound = 1;
        vec->x = vecX2;
        vec->y = vecY2;
        isFound = isAnyFound;
    }
    return isFound;
}

void PaneMovementSound::load(const al::ByamlIter& iter)
{
    s32 inputFunctionName[2];
    s32 i;
    ((al::ByamlIter&)iter).tryGetStringByKey(&mLabel, "Label");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mInputMin, "InputMin");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mInputHoldStart, "InputHoldStart");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mInputHoldEnd, "InputHoldEnd");
    field<s32>(inputFunctionName, 0x0) = 0;
    ((al::ByamlIter&)iter).tryGetStringByKey((const char**)inputFunctionName, "InputFunction");
    const char* functionName = (const char*)field<s32>(inputFunctionName, 0x0);
    if (functionName) {
        for (i = 0; i < 4; i++) {
            if (al::isEqualString((const char*)((s32*)&data_003F2DE0)[i * 2], functionName)) goto L29;
        }
    }
    i = 0;
L29:;
    mInputFunction = (PaneMovementInputFunction)i;
    al::ByamlIter volumeIter;
    if (((al::ByamlIter&)iter).tryGetIterByKey(&volumeIter, "Volume")) mVolume->load(volumeIter);
    al::ByamlIter pitchIter;
    if (((al::ByamlIter&)iter).tryGetIterByKey(&pitchIter, "Pitch")) mPitch->load(pitchIter);
}

PaneMovementSound::PaneMovementSound()
{
    mLabel = NULL;
    mInputMin = 0.0f;
    mInputHoldStart = 0.0f;
    mInputHoldEnd = 0.0f;
    mInputFunction = cPaneMovementInputFunction_None;
    mVolume = NULL;
    mPitch = NULL;
    void* volume = operator new(16);
    if (volume) {
        field<f32>(volume, 0x0) = 0.0f;
        field<f32>(volume, 0x4) = 0.0f;
        field<f32>(volume, 0x8) = 1.0f;
        field<f32>(volume, 0xC) = 1.0f;
    }
    mVolume = (PaneMovementSoundCurve*)volume;
    void* pitch = operator new(16);
    if (pitch) {
        field<f32>(pitch, 0x0) = 0.0f;
        field<f32>(pitch, 0x4) = 0.0f;
        field<f32>(pitch, 0x8) = 1.0f;
        field<f32>(pitch, 0xC) = 1.0f;
    }
    mPitch = (PaneMovementSoundCurve*)pitch;
}

bool al::isExistPane(al::LayoutActor* actor, const char* paneName)
{
    return al::isExistPaneImpl(actor, paneName);
}

bool rp::tryStartPaneMovementSound(al::IUseAudioKeeper* user, PaneMovementSound* sound, f32 value)
{
    f32 input;
    f32 volumeRate;
    const char* label;
    f32 pitchRate;
    if (sound) {
        label = sound->mLabel;
        if (!label) return (s32)label;
        PaneMovementInputFunction inputFunction = sound->mInputFunction;
        if (inputFunction != cPaneMovementInputFunction_None) {
            if (inputFunction != cPaneMovementInputFunction_Minus) {
                if (inputFunction != cPaneMovementInputFunction_Abs) {
                    if (inputFunction != cPaneMovementInputFunction_Square) goto L1C;
                    input = value * value;
                    goto L1F;
                }
                if (value > 0.0f) goto L1C;
            }
            input = -value;
            goto L1F;
        }
    L1C:;
        input = value;
    L1F:;
        if (input >= sound->mInputMin) {
            PaneMovementSoundCurve* volume = sound->mVolume;
            f32 volumeInput = value;
            if (!volume) {
                volumeRate = 1.0f;
            } else {
                if (inputFunction != cPaneMovementInputFunction_None) {
                    if (inputFunction != cPaneMovementInputFunction_Minus) {
                        if (inputFunction != cPaneMovementInputFunction_Abs) {
                            if (inputFunction != cPaneMovementInputFunction_Square) goto L3A;
                            volumeInput = value * value;
                            goto L3A;
                        }
                        if (volumeInput > 0.0f) goto L3A;
                    }
                    volumeInput = -value;
                }
            L3A:;
                volumeRate = volume->calc(volumeInput);
            }
            PaneMovementSoundCurve* pitch = sound->mPitch;
            f32 pitchInput = value;
            if (!pitch) {
                pitchRate = 1.0f;
            } else {
                PaneMovementInputFunction inputFunction2 = sound->mInputFunction;
                if (inputFunction2 != cPaneMovementInputFunction_None) {
                    if (inputFunction2 != cPaneMovementInputFunction_Minus) {
                        if (inputFunction2 != cPaneMovementInputFunction_Abs) {
                            if (inputFunction2 != cPaneMovementInputFunction_Square) goto L50;
                            pitchInput = value * value;
                            goto L50;
                        }
                        if (pitchInput > 0.0f) goto L50;
                    }
                    pitchInput = -value;
                }
            L50:;
                pitchRate = pitch->calc(pitchInput);
            }
            al::startSeByNameWithPitchAndVolume(user, sound->mLabel, pitchRate, volumeRate);
            return true;
        }
    }
    label = NULL;
    return (s32)label;
}

bool al::normalizeOrZero(sead::Vector2f* vec)
{
    f32 x = vec->x;
    f32 y = vec->y;
    if (!(x * x + y * y < 1.0000001e-6f)) {
        normalizeVector(vec);
        return false;
    }
    vec->x = 0.0f;
    vec->y = 0.0f;
    return true;
}

f32 al::getRandom(f32 min, f32 max)
{
    return min + sGlobalRandom->getF32() * (max - min);
}

void rp::appearCoinByBlowDown(al::LiveActor* actor, EnemyStateBlowDown* state)
{
    sead::Vector3f* vector3f = &al::getTrans(actor);
    rp::appearCoinByMsg(actor, *vector3f, state->mMsg);
}
