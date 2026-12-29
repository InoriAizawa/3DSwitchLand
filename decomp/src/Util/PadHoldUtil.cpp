#include "Util/PadHoldUtil.hpp"

#include "Layout/ButtonTouchParts.hpp"
#include "Layout/DualWipe.hpp"
#include "Library/Controller/PadReplayInput.hpp"
#include "Library/Sead/Controller.hpp"
#include "Library/Sead/ControllerBase.hpp"
#include "Library/Sead/ControllerMgr.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Types.hpp"

sead::Vector2f& al::getPadLeftStick(s32 port)
{
    sead::ControllerBase* controllerBase = al::getPadReplayInput(port);
    if (!controllerBase) {
        sead::ControllerMgr* controllerMgr = sControllerMgr;
        if ((u32)controllerMgr->mControllers.mPtrNum > (u32)port) {
            sead::Controller* controller = controllerMgr->mControllers.unsafeAt(port);
            if (controller) {
                controllerBase = &controller->mBase;
                return controllerBase->mLeftStick;
            }
        }
        controllerBase = NULL;
    }
    return controllerBase->mLeftStick;
}

bool rp::isPadHoldDash(s32 port)
{
    bool isHold;
    if (!al::isPadHoldX(port)) {
        isHold = al::isPadHoldY(port);
        if (!isHold) return isHold;
    }
    isHold = true;
    return isHold;
}

bool rp::isPadTriggerXY(s32 port)
{
    s32 isTrigger;
    if (!al::isPadTriggerX(port)) {
        isTrigger = (s32)al::isPadTriggerY(port);
        if (isTrigger == 0) return isTrigger;
    }
    isTrigger = 1;
    return isTrigger;
}

bool rp::isPadHoldSquat(s32 port)
{
    bool isHold;
    if (!al::isPadHoldL(port)) {
        isHold = al::isPadHoldR(port);
        if (!isHold) return isHold;
    }
    isHold = true;
    return isHold;
}

bool rp::isPadHoldJump(s32 port)
{
    bool isHold;
    if (!al::isPadHoldA(port)) {
        isHold = al::isPadHoldB(port);
        if (!isHold) return isHold;
    }
    isHold = true;
    return isHold;
}
