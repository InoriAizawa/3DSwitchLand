#include "Library/Sead/ControllerMgrInstance.hpp"

#include "Layout/ButtonTouchParts.hpp"
#include "Library/Sead/ControllerMgr.hpp"

void sead::setControllerMgrInstance(sead::ControllerMgr* controllerMgr)
{
    if (!sControllerMgr) {
        sControllerMgr = controllerMgr;
        controllerMgr->mIsInstance = true;
    }
}
