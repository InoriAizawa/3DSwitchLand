#include "Layout/CounterHolder.hpp"

#include "Layout/ButtonBack.hpp"
#include "Layout/CameraMenu.hpp"
#include "Layout/CounterCoin.hpp"
#include "Layout/CounterCoinController.hpp"
#include "Layout/CounterCollectCoin.hpp"
#include "Layout/CounterMario.hpp"
#include "Layout/CounterWorld.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

CounterHolder::CounterHolder(al::LayoutInitInfo* info, const CourseId& courseId)
{
    const char* p2;
    mCounterBase = NULL;
    mCounterCoin = NULL;
    mCounterCoinController = NULL;
    mCounterCollectCoin = NULL;
    mCounterMario = NULL;
    mCounterWorld = NULL;
    mCameraMenu = NULL;
    mIsNoCounterCoin = false;
    al::LayoutActor* p = new al::LayoutActor("\203\112\203\105\203\223\203\136\202\314\211\272\222\156" /* カウンタの下地 */);
    mCounterBase = p;
    al::initLayoutActor(p, *info, "CounterBase", NULL);
    s32 v5 = ((CourseId&)courseId).getWorldNumber();
    if (((CourseId&)courseId).isSpecialWorld()) {
        p2 = "S%d";
    } else {
        p2 = "W%d";
    }
    sead::FormatFixedSafeString<32> string(p2, v5);
    const char* p4 = string.cstr();
    al::startLayoutAnim(mCounterBase, p4);
    al::LayoutActor* counterBase = mCounterBase;
    counterBase->appear();
    CounterCoin* p5 = new CounterCoin(info);
    mCounterCoin = p5;
    vcall<void>(p5, 0x4);
    mCounterCoinController = new CounterCoinController(mCounterCoin);
    CounterCollectCoin* p7 = new CounterCollectCoin(*info);
    mCounterCollectCoin = p7;
    vcall<void>(p7, 0x4);
    CounterMario* p8 = new CounterMario(*info);
    mCounterMario = p8;
    vcall<void>(p8, 0x4);
    CounterWorld* p9 = new CounterWorld(*info, courseId);
    mCounterWorld = p9;
    vcall<void>(p9, 0x4);
    mCameraMenu = new CameraMenu(info);
}
