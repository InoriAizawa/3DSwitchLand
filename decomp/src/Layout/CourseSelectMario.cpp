#include "Layout/CourseSelectMarioParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CourseSelectMario.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectMarioNrvAppear.hpp"
#include "Library/Nerve/CourseSelectMarioNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/RestartObj.hpp"
#include "Save/CourseState.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void CourseSelectMario::kill()
{
    al::LayoutActor::kill();
}

void CourseSelectMario::appear()
{
    al::LayoutActor::appear();
    if (rp::isLuigiUnlocked() && rp::isPlayerLuigi()) al::startPaneGroupAnim(this, "Icon", "Luigi", 0);
    al::setNerve((al::LiveActor*)this, &sCourseSelectMarioNrvAppear);
}

CourseSelectMario::CourseSelectMario(const al::LayoutInitInfo& info)
    : al::LayoutActor("\203\122\201\133\203\130\221\111\221\360:\203\175\203\212\203\111\203\112\201\133\203\134\203\213" /* コース選択:マリオカーソル */)
{
    mPointTransX = NULL;
    mDirection = -1;
    initNerve(&sCourseSelectMarioNrvAppear, 0);
    al::initLayoutActor(this, info, "CourseSelectMario", NULL);
    al::createPaneGroup(this, "Icon", 1);
}

void CourseSelectMarioNrvAppear::execute(al::NerveKeeper* a1)
{
    al::setNerve((al::LiveActor*)(CourseSelectMario*)a1->mHost, &sCourseSelectMarioNrvWait);
}
