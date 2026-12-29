#include "Layout/ButtonAppear.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonDecide.hpp"
#include "Layout/ButtonPaneAnim.hpp"
#include "Layout/ButtonTouch.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonAppearNrvAppear.hpp"
#include "Library/Nerve/ButtonDecideNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/Application.hpp"

void ButtonAppear::start()
{
    al::setNerve((al::LiveActor*)this, &sButtonAppearNrvAppear);
}

ButtonAppear::ButtonAppear(ButtonTouch* touch, ButtonPaneAnim* anim, const char* waitAnimName)
    : ButtonDecide(touch, anim, waitAnimName)
{
    al::setNerve((al::LiveActor*)this, &sButtonAppearNrvAppear);
}

void ButtonAppearNrvAppear::execute(al::NerveKeeper* a1)
{
    ButtonAppear* host = (ButtonAppear*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        ButtonPaneAnim* anim = host->mAnim;
        anim->start("Appear", 0);
    }
    ButtonPaneAnim* anim2 = host->mAnim;
    if (!anim2->isEnd()) return;
    al::setNerve((al::LiveActor*)host, &sButtonDecideNrvWait);
}
