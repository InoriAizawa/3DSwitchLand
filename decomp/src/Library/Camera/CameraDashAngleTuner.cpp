#include "Library/Camera/CameraDashAngleTuner.hpp"

#include "Library/Camera/CameraDashAngleTunerUpdate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__CameraDashAngleTunerNrvWait.hpp"

al::CameraDashAngleTuner::CameraDashAngleTuner()
{
    mIsEnable = true;
    mAddAngle = 0.0f;
    mZoomOutOffset = 0.0f;
    initNerve(&sCameraDashAngleTunerNrvWait, 0);
}
