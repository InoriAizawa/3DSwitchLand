#include "Library/Camera/CameraTargetPos.hpp"

#include "Layout/PaneMovementInputFunction.hpp"
#include "Layout/PaneMovementSoundCurve.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::setCameraTargetPos(al::CameraTicket* ticket, sead::Vector3f* targetPos)
{
    al::Camera* camera = ticket->mCamera;
    camera->setTargetPos(targetPos);
}

bool rp::tryHoldPaneMovementSound(al::IUseAudioKeeper* user, PaneMovementSound* sound, f32 value, f32 isHeld)
{
    f32 volumeValue;
    const char* label;
    f32 pitchValue;
    if (sound) {
        label = sound->mLabel;
        if (!label) return (s32)label;
        f32 input = value;
        PaneMovementInputFunction inputFunction = sound->mInputFunction;
        s32 isHold = isHeld == 0.0f ? 0 : 1;
        if (inputFunction != cPaneMovementInputFunction_None) {
            if (inputFunction != cPaneMovementInputFunction_Minus) {
                if (inputFunction != cPaneMovementInputFunction_Abs) {
                    if (inputFunction != cPaneMovementInputFunction_Square) goto L20;
                    input = value * value;
                    goto L20;
                }
                if (input > 0.0f) goto L20;
            }
            input = -value;
        }
    L20:;
        f32 threshold = isHold != 0 ? sound->mInputHoldEnd : sound->mInputHoldStart;
        if (input >= threshold) {
            PaneMovementSoundCurve* volume = sound->mVolume;
            f32 volumeInput = value;
            if (!volume) {
                volumeValue = 1.0f;
            } else {
                if (inputFunction != cPaneMovementInputFunction_None) {
                    if (inputFunction != cPaneMovementInputFunction_Minus) {
                        if (inputFunction != cPaneMovementInputFunction_Abs) {
                            if (inputFunction != cPaneMovementInputFunction_Square) goto L3D;
                            volumeInput = value * value;
                            goto L3D;
                        }
                        if (volumeInput > 0.0f) goto L3D;
                    }
                    volumeInput = -value;
                }
            L3D:;
                volumeValue = volume->calc(volumeInput);
            }
            PaneMovementSoundCurve* pitch = sound->mPitch;
            f32 pitchInput = value;
            if (!pitch) {
                pitchValue = 1.0f;
            } else {
                PaneMovementInputFunction inputFunction2 = sound->mInputFunction;
                if (inputFunction2 != cPaneMovementInputFunction_None) {
                    if (inputFunction2 != cPaneMovementInputFunction_Minus) {
                        if (inputFunction2 != cPaneMovementInputFunction_Abs) {
                            if (inputFunction2 != cPaneMovementInputFunction_Square) goto L53;
                            pitchInput = value * value;
                            goto L53;
                        }
                        if (pitchInput > 0.0f) goto L53;
                    }
                    pitchInput = -value;
                }
            L53:;
                pitchValue = pitch->calc(pitchInput);
            }
            al::holdSeByNameWithPitchAndVolume(user, sound->mLabel, pitchValue, volumeValue);
            return true;
        }
    }
    label = NULL;
    return (s32)label;
}
