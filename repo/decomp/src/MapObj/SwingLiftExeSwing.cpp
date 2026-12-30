#include "Library/Area/SwitchOnAreaGroupUpdate.hpp"
#include "Library/Movement/SwingMovement.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/SwingLift.hpp"
#include "Types.hpp"

void SwingLift::exeSwing()
{
    f32 volume;
    f32 pitch;
    mSwingMovement->updateNerve();
    f32 angleSpeed = mSwingAngle - mPrevAngle;
    bool is10M = mIs10M;
    if (!(angleSpeed > 0.0f)) angleSpeed = -angleSpeed;
    if (!is10M) {
        volume = 0.1f + angleSpeed * 0.2f;
        if (volume < 0.0f) {
            volume = 0.0f;
        } else if (volume > 1.0f) {
            volume = 1.0f;
        }
        pitch = 0.05f + angleSpeed * 0.2f;
        if (!(pitch < 0.0f)) {
            if (!(pitch > 2.0f)) goto L38;
            goto L37;
        }
    } else {
        volume = 0.1f + angleSpeed * 0.5f;
        if (volume < 0.0f) {
            volume = 0.0f;
        } else if (volume > 1.0f) {
            volume = 1.0f;
        }
        pitch = 0.05f + angleSpeed * 0.27f;
        if (!(pitch < 0.0f)) {
            if (!(pitch > 2.0f)) goto L38;
            goto L37;
        }
    }
    pitch = 0.0f;
    goto L38;
L37:;
    pitch = 2.0f;
L38:;
    if (volume > 0.2f) al::holdSeByNameWithVolumePitch(&((al::IUseAudioKeeper&)*this), "SeOjLvMetalSwingLiftMove", volume, pitch);
    mPrevAngle = mSwingAngle;
}
