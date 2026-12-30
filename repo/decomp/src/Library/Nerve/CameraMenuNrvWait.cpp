#include "Library/Nerve/CameraMenuNrvWait.hpp"

#include "Camera/SceneCameraUtil.hpp"
#include "Input/PadHoldLeft.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/ButtonLuigiParts.hpp"
#include "Layout/CameraMenu.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Camera/CameraRotateEnable.hpp"
#include "Library/Camera/CameraRotator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CameraMenuNrvRotateLeft.hpp"
#include "Library/Nerve/CameraMenuNrvRotateRight.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void CameraMenuNrvWait::execute(al::NerveKeeper* a1)
{
    CameraMenu* host = (CameraMenu*)a1->mHost;
    if (host->mIsEnabled) {
        if (!al::isEnableRotateCamera()) {
            rp::disableButton(host->mButtons, 0);
            rp::disableButton(host->mButtons, 1);
            host->mIsEnabled = false;
            goto L24;
        }
        if (host->mIsEnabled) goto L24;
    }
    if (al::isEnableRotateCamera()) {
        rp::enableButton(host->mButtons, 0);
        rp::enableButton(host->mButtons, 1);
        host->mIsEnabled = true;
    }
L24:;
    rp::updateButtonGroup(host->mButtons);
    if (host->mIsEnabled) {
        if (al::isPadHoldLeft(0)) {
            rp::pushButton(host->mButtons, 0);
            host->mIsPadUsed = true;
        }
        if (rp::isButtonPushed(host->mButtons, 0)) {
            al::addCameraRotateDirection();
            al::setNerve((al::LiveActor*)host, &sCameraMenuNrvRotateLeft);
            return;
        }
        if (al::isPadHoldRight(0)) {
            rp::pushButton(host->mButtons, 1);
            host->mIsPadUsed = true;
        }
        if (rp::isButtonPushed(host->mButtons, 1)) {
            al::subCameraRotateDirection();
            al::setNerve((al::LiveActor*)host, &sCameraMenuNrvRotateRight);
        }
    }
}

void al::addCameraRotateDirection()
{
    al::CameraDirector* cameraDirector = al::getCameraDirector();
    al::CameraRotator* rotator = cameraDirector->mRotator;
    s32 direction = rotator->mDirection + 1;
    if (direction < -1) {
        direction = -1;
    } else if (direction > 1) {
        direction = 1;
    }
    rotator->mDirection = direction;
}

void al::subCameraRotateDirection()
{
    al::CameraDirector* cameraDirector = al::getCameraDirector();
    al::CameraRotator* rotator = cameraDirector->mRotator;
    s32 direction = rotator->mDirection - 1;
    if (direction < -1) {
        direction = -1;
    } else if (direction > 1) {
        direction = 1;
    }
    rotator->mDirection = direction;
}

void rp::pushButton(ButtonGroup* group, s32 id)
{
    ButtonBase* buttonBase = rp::getButton(group, id);
    buttonBase->push();
}
