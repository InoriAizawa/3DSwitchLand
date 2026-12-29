#include "Layout/PauseMenuUpdateConfirm.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/PauseMenu.hpp"
#include "Layout/PauseMenuParts.hpp"
#include "Layout/WindowConfirm.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/QuatAxes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PauseMenuNrvSelect.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

bool PauseMenu::updateConfirm(al::Nerve* nextNerve)
{
    s32 i;
    rp::updateButtonGroup(mButtonGroup);
    if (!al::isFirstStep(this)) {
        if (!mConfirmWindow->isDecided()) {
            if (mConfirmWindow->isCanceled() && !mConfirmWindow->mIsAlive) {
                mButtonGroup->resume();
                mButtonGroup->reset();
                for (i = 0; i < 3; i++) {
                    s32 buttonIndex = (u8)i;
                    if (buttonIndex == 1) {
                        bool isDisableCourseSelect = mIsDisableCourseSelect;
                        if (!isDisableCourseSelect) {
                            bool isEnableCourseSelect = rp::isPlayerOnGround((al::LiveActor*)isDisableCourseSelect);
                            if (!isEnableCourseSelect) {
                                isEnableCourseSelect = rp::isPlayerBindAction();
                                if (!isEnableCourseSelect) {
                                    isEnableCourseSelect = rp::isPlayerSwim((al::LiveActor*)isEnableCourseSelect);
                                    if (!isEnableCourseSelect) goto L54;
                                }
                            }
                            if (rp::isPlayerNotOnDamageFloor((al::LiveActor*)isEnableCourseSelect)) goto L57;
                        }
                    } else {
                        if (buttonIndex != 2) goto L57;
                        bool isDisableTitle = mIsDisableTitle;
                        if (!isDisableTitle) {
                            bool isEnableTitle = rp::isPlayerOnGround((al::LiveActor*)isDisableTitle);
                            if (!isEnableTitle) {
                                isEnableTitle = rp::isPlayerBindAction();
                                if (!isEnableTitle) {
                                    isEnableTitle = rp::isPlayerSwim((al::LiveActor*)isEnableTitle);
                                    if (!isEnableTitle) goto L54;
                                }
                            }
                            if (rp::isPlayerNotOnDamageFloor((al::LiveActor*)isEnableTitle)) goto L57;
                        }
                    }
                L54:;
                    rp::disableButton(mButtonGroup, i);
                L57:;
                }
                al::setNerve((al::LiveActor*)this, &sPauseMenuNrvSelect);
                return true;
            }
        } else {
            al::setNerve((al::LiveActor*)this, nextNerve);
        }
    } else {
        mButtonGroup->pause();
    }
    return false;
}
