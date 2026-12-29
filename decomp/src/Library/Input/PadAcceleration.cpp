#include "Library/Input/PadAcceleration.hpp"

#include "Layout/ButtonTouchParts.hpp"
#include "Library/Sead/Controller.hpp"
#include "Library/Sead/ControllerAccelerometerAddonTypes.hpp"
#include "Library/Sead/ControllerAddon.hpp"
#include "Library/Sead/ControllerMgr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

sead::Vector3f* al::getPadAcceleration(s32 port)
{
    sead::ControllerAccelerometerAddon* accelerationAddon;
    sead::ControllerMgr* sControllerMgr2 = sControllerMgr;
    sead::Controller* controller = sControllerMgr2->mControllers.at(port);
    s32 listOffset = controller->mAddonsOffset;
    s32 addon = (s32)((u8*)controller->mAddons.mStartEnd.mNext + -listOffset);
    while (addon != (s32)((u8*)controller + -controller->mAddonsOffset + 0x13C)) {
        sead::ControllerAccelerometerAddon* controllerAccelerometerAddon = sead::DynamicCast<sead::ControllerAccelerometerAddon>((sead::ControllerAddon*)addon);
        accelerationAddon = controllerAccelerometerAddon ? controllerAccelerometerAddon : NULL;
        if (!accelerationAddon) {
            addon = field<s32>(addon, listOffset + 0x4) - listOffset;
            continue;
        }
        return &accelerationAddon->mAcceleration;
    }
    accelerationAddon = NULL;
    return &accelerationAddon->mAcceleration;
}
