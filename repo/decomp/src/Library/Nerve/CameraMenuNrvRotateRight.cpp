#include "Library/Nerve/CameraMenuNrvRotateRight.hpp"

#include "Input/PadHoldLeft.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/ButtonLuigiParts.hpp"
#include "Layout/CameraMenu.hpp"
#include "Library/Camera/CameraReset.hpp"
#include "Library/Camera/CameraRotateEnable.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CameraMenuNrvRotateLeft.hpp"
#include "Library/Nerve/CameraMenuNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "System/StaticInitializersWarpCube.hpp"

void CameraMenu::exeRotate()
{
    if (mIsEnabled) {
        if (!al::isEnableRotateCamera()) {
            rp::disableButton(mButtons, 0);
            rp::disableButton(mButtons, 1);
            mIsEnabled = false;
            goto L24;
        }
        if (mIsEnabled) goto L24;
    }
    if (al::isEnableRotateCamera()) {
        rp::enableButton(mButtons, 0);
        rp::enableButton(mButtons, 1);
        mIsEnabled = true;
    }
L24:;
    rp::updateButtonGroup(mButtons);
    if (mIsEnabled) {
        if (al::isNerve((al::LiveActor*)this, &sCameraMenuNrvRotateRight)) {
            if (!al::isPadHoldRight(0) && mIsPadUsed) {
                rp::releaseButton(mButtons, 1);
                al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyGyroCameraMoveIn");
            }
            if (!rp::isButtonPushed(mButtons, 1)) goto L6A;
        }
        if (al::isNerve((al::LiveActor*)this, &sCameraMenuNrvRotateLeft)) {
            if (!al::isPadHoldLeft(0) && mIsPadUsed) {
                rp::releaseButton(mButtons, 0);
                al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyGyroCameraMoveIn");
            }
            if (!rp::isButtonPushed(mButtons, 0)) goto L6A;
        }
        return;
    L6A:;
        al::resetCurrentCamera();
    }
    mIsPadUsed = false;
    al::setNerve((al::LiveActor*)this, &sCameraMenuNrvWait);
}

void CameraMenuNrvRotateRight::execute(al::NerveKeeper* a1)
{
    ((CameraMenu*)a1->mHost)->exeRotate();
}
