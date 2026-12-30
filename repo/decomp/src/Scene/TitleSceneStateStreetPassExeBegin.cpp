#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WindowConfirmSingle.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvBegin00.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvBegin01.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvBegin02.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvSetting.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

// The three windows that explain StreetPass, one after another, then the question whether to use it.
void TitleSceneStateStreetPass::exeBegin()
{
    TitleSceneStateStreetPassNrvSetting* nextNerve;
    WindowConfirmSingle* window;
    if (!al::isNerve((al::LiveActor*)this, &sTitleSceneStateStreetPassNrvBegin00)) {
        if (!al::isNerve((al::LiveActor*)this, &sTitleSceneStateStreetPassNrvBegin01)) {
            if (!al::isNerve((al::LiveActor*)this, &sTitleSceneStateStreetPassNrvBegin02)) return;
            nextNerve = &sTitleSceneStateStreetPassNrvSetting;
            window = mWindowBegin02;
            if (al::isFirstStep((al::IUseNerve*)this)) window->appear();
            if (window->mIsAlive) return;
        } else {
            nextNerve = (TitleSceneStateStreetPassNrvSetting*)&sTitleSceneStateStreetPassNrvBegin02;
            window = mWindowBegin01;
            if (al::isFirstStep((al::IUseNerve*)this)) window->appear();
            if (window->mIsAlive) return;
        }
    } else {
        nextNerve = (TitleSceneStateStreetPassNrvSetting*)&sTitleSceneStateStreetPassNrvBegin01;
        window = mWindowBegin00;
        if (al::isFirstStep((al::IUseNerve*)this)) window->appear();
        if (window->mIsAlive) return;
    }
    mPrevWindow = window;
    al::setNerve((al::LiveActor*)this, nextNerve);
    return;
}
