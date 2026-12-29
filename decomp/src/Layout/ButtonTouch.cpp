#include "Layout/ButtonTouchParts.hpp"

#include "Layout/ButtonTouch.hpp"
#include "Library/Collision/CollidedWallUtil.hpp"
#include "Library/Controller/PadReplayInput.hpp"
#include "Library/Layout/PaneMessage.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Sead/Controller.hpp"
#include "Library/Sead/ControllerBase.hpp"
#include "Library/Sead/ControllerMgr.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void rp::convertTouchPosToLayoutPos(sead::Vector2f* outPos, const sead::Vector2f& touchPos)
{
    f32 x = 120.0f - touchPos.y;
    outPos->x = touchPos.x - 160.0f;
    outPos->y = x;
}

sead::Vector2f& al::getPadTouchPos(s32 port)
{
    sead::ControllerBase* controllerBase = al::getPadReplayInput(port);
    if (!controllerBase) {
        sead::ControllerMgr* sControllerMgr2 = sControllerMgr;
        if ((u32)sControllerMgr2->mControllers.mPtrNum > (u32)port) {
            sead::Controller* p = sControllerMgr2->mControllers.unsafeAt(port);
            if (p) {
                controllerBase = &p->mBase;
                return controllerBase->mPointer;
            }
        }
        controllerBase = NULL;
    }
    return controllerBase->mPointer;
}

ButtonTouch::ButtonTouch(nw::lyt::Pane* pane)
{
    mPane = pane;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mCenter.x = sead::Vector3f::zero.x;
    mCenter.y = y;
    mCenter.z = z;
    mSize = *&sead::Vector2f::zero;
    mIsDisabled = false;
    f32 m = pane->mGlobalMtx.m[1][3];
    f32 m2 = pane->mGlobalMtx.m[2][3];
    mCenter.x = pane->mGlobalMtx.m[0][3];
    mCenter.y = m;
    mCenter.z = m2;
    f32 y2 = pane->mSize.y;
    mSize.x = pane->mSize.x;
    mSize.y = y2;
}

bool ButtonTouch::isRelease()
{
    sead::ControllerBase* touchPad;
    s32 isReleased;
    if (mIsDisabled) {
        isReleased = 0;
    } else {
        sead::ControllerMgr* sControllerMgr2 = sControllerMgr;
        sead::Controller* controller = (sead::Controller*)sControllerMgr2->mControllers.mPtrNum;
        s32 v2 = 0;
        if ((u32)(s32)controller > (u32)v2) {
            sead::Controller* firstController = *sControllerMgr2->mControllers.ptrs();
            controller = firstController;
            v2 = 0;
            if ((u32)(s32)controller != (u32)v2) {
                touchPad = &firstController->mBase;
                goto LF;
            }
        }
        touchPad = NULL;
    LF:;
        isReleased = touchPad->mPointerFlag & 4;
        if (isReleased != 0) isReleased = 1;
    }
    return isReleased;
}

bool ButtonTouch::isHold()
{
    sead::ControllerBase* touchPad;
    s32 isHeld;
    if (mIsDisabled) {
        isHeld = 0;
    } else {
        sead::ControllerMgr* sControllerMgr2 = sControllerMgr;
        sead::Controller* controller = (sead::Controller*)sControllerMgr2->mControllers.mPtrNum;
        s32 v2 = 0;
        if ((u32)(s32)controller > (u32)v2) {
            sead::Controller* firstController = *sControllerMgr2->mControllers.ptrs();
            controller = firstController;
            v2 = 0;
            if ((u32)(s32)controller != (u32)v2) {
                touchPad = &firstController->mBase;
                goto LF;
            }
        }
        touchPad = NULL;
    LF:;
        isHeld = touchPad->mPointerFlag & 1;
        if (isHeld != 0) isHeld = 1;
    }
    return isHeld;
}

bool ButtonTouch::isHoldInPane()
{
    sead::Vector2f touchPos;
    sead::ControllerBase* touchPad;
    if (!mIsDisabled) {
        sead::ControllerMgr* sControllerMgr2 = sControllerMgr;
        if (sControllerMgr2->mControllers.mPtrNum != 0) {
            sead::Controller* controller = *sControllerMgr2->mControllers.ptrs();
            if (controller) {
                touchPad = &controller->mBase;
                goto L10;
            }
        }
        touchPad = NULL;
    L10:;
        if ((s32)(touchPad->mPointerFlag & 1) != 0) {
            nw::lyt::Pane* pane = mPane;
            rp::convertTouchPosToLayoutPos(&touchPos, al::getPadTouchPos(0));
            return al::isInPane(pane, touchPos);
        }
    }
    return false;
}

bool ButtonTouch::isTriggerInPane()
{
    sead::Vector2f touchPos;
    sead::ControllerBase* touchPad;
    if (!mIsDisabled) {
        sead::ControllerMgr* sControllerMgr2 = sControllerMgr;
        if (sControllerMgr2->mControllers.mPtrNum != 0) {
            sead::Controller* controller = *sControllerMgr2->mControllers.ptrs();
            if (controller) {
                touchPad = &controller->mBase;
                goto L10;
            }
        }
        touchPad = NULL;
    L10:;
        if ((s32)(touchPad->mPointerFlag & 2) != 0) {
            nw::lyt::Pane* pane = mPane;
            rp::convertTouchPosToLayoutPos(&touchPos, al::getPadTouchPos(0));
            return al::isInPane(pane, touchPos);
        }
    }
    return false;
}
