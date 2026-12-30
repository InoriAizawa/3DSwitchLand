#include "Layout/TitleMenuDecide.hpp"

#include "Layout/ButtonBaseParts.hpp"
#include "Layout/ButtonInvalidate.hpp"
#include "Layout/TitleMenu.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleMenuNrvDecideEnd.hpp"
#include "Library/Nerve/TitleMenuNrvStart.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

void TitleMenu::setType(s32 type)
{
    unk2D = type;
    if (type != 0) {
        if (type != 1) return;
        rp::invalidateButton(mButtons, 1);
        return;
    }
    al::hidePane(this, "PicBG");
    rp::invalidateButton(mButtons, 0);
    rp::validateButton(mButtons, 1, false);
    al::hidePane(this, "TxtHomeButton");
    al::hidePane(this, "TxtStartA");
    al::startPaneGroupAnim(this, "ButtonStart", "Hide", 0);
}

bool TitleMenu::isStarted()
{
    if (al::isNerve((al::LiveActor*)this, &sTitleMenuNrvStart) || (al::isNerve((al::LiveActor*)this, &sTitleMenuNrvDecideEnd) && mDecidedId == 1)) return true;
    return false;
}

bool TitleMenu::isDecidedStreetPassConfig()
{
    s32 v2;
    if (mDecidedId == 0 && al::isNerve((al::LiveActor*)this, &sTitleMenuNrvDecideEnd)) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

bool TitleMenu::isDecidedStartBack()
{
    s32 decidedId;
    if (al::isNerve((al::LiveActor*)this, &sTitleMenuNrvDecideEnd)) {
        decidedId = mDecidedId;
        if (decidedId == 1) return decidedId;
    }
    decidedId = 0;
    return decidedId;
}
