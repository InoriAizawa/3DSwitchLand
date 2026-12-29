#include "Layout/ButtonBaseParts.hpp"

#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonPaneAnim.hpp"
#include "Layout/ButtonTouch.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Types.hpp"

void ButtonBase::disable()
{

}

void ButtonBase::decide()
{

}

void ButtonBase::push()
{

}

void ButtonBase::invalidate()
{
    ButtonPaneAnim* anim = mAnim;
    anim->hide();
    mTouch->mIsDisabled = true;
}

void rp::validateButton(ButtonGroup* group, s32 id, bool isKeepInput)
{
    ButtonBase* buttonBase = rp::getButton(group, id);
    ButtonPaneAnim* anim = buttonBase->mAnim;
    anim->show();
    if (!isKeepInput) buttonBase->mTouch->mIsDisabled = false;
}

void ButtonBase::release()
{

}

void ButtonBase::start()
{

}

void ButtonBase::enable()
{

}

ButtonBase::ButtonBase(ButtonTouch* touch, ButtonPaneAnim* anim, const char* name)
{
    mWaitAnimName = "Wait";
    mAudioKeeper = NULL;
    mTouch = touch;
    mAnim = anim;
}
