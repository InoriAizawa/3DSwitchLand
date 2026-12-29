#include "Library/Nerve/CourseSelectMarioNrvRunIn.hpp"

#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectMario.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/PaneLocalTrans.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectMarioNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void CourseSelectMarioNrvRunIn::execute(al::NerveKeeper* a1)
{
    sead::Vector3f trans;
    bool v;
    F3 q1;
    CourseSelectMario* host = (CourseSelectMario*)a1->mHost;
    al::isFirstStep(host);
    s32 step = al::getNerveStep(host);
    if (step != 0x11) {
        if ((u32)(step - 0x11) < 0x1C) {
            host->setCoursePos((f32)(step - 0x11) * 0.035714287f - 1.0f);
            return;
        }
        if (step < 0x2D) return;
        al::startPaneGroupAnim(host, "Icon", "Wait", 0);
        al::setNerve((al::LiveActor*)host, &sCourseSelectMarioNrvWait);
        return;
    }
    q1 = al::getPaneLocalTrans(host, "Mario");
    f32 x9 = q1.v[0];
    f32 x10 = q1.v[1];
    f32 x11 = q1.v[2];
    trans.x = x9;
    trans.y = x10;
    trans.z = x11;
    if (x10 > 900.0f) {
        trans.y = x10 - 1000.0f;
        al::setPaneLocalTrans(host, sead::SafeString("Mario"), trans);
    }
    al::startPaneGroupAnim(host, "Icon", "Forward", 0);
    host->setCoursePos(-1.0f);
}
