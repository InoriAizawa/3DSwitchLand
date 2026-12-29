#include "Scene/CourseSelectSceneUtil.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Save/CourseCollectCoinNumGet.hpp"
#include "Save/CourseState.hpp"
#include "Save/CourseStateCalc.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool isExistCourseLock(s32 serialIndex)
{
    s32 courseId[2];
    s32 collectCoinNum = getCourseCollectCoinNum(serialIndex);
    if (collectCoinNum != 0) {
        new (courseId) CourseId(serialIndex);
        if (((CourseId*)courseId)->isSpecialWorld() || (!((CourseId*)courseId)->isKoopaCastle() && !((CourseId*)courseId)->isKoopaFortress())) return true;
        collectCoinNum = 0;
    }
    return collectCoinNum;
}

bool isKoopaMiniature(const char* miniatureName)
{
    bool isKoopa;
    if (!al::isEqualString(miniatureName, "MiniatureBattleship") && !al::isEqualString(miniatureName, "MiniatureKoopaCastle") && !al::isEqualString(miniatureName, "MiniatureKoopaCastleBig")) {
        isKoopa = al::isEqualString(miniatureName, "MiniatureKoopaFortress");
        if (!isKoopa) return isKoopa;
    }
    isKoopa = true;
    return isKoopa;
}

bool rp::isNeedStretchPath(ProductStageStartParam* startParam, s32 serialIndex)
{
    s32 courseId[2];
    bool isNeedStretch;
    new (courseId) CourseId(serialIndex);
    if (!isNextRoadOpen(serialIndex)) {
        if (!((CourseId*)courseId)->isKinopioHouse()) {
            isNeedStretch = isCourseClosed(serialIndex);
            if (!isNeedStretch) return isNeedStretch;
            if (((CourseId*)courseId)->isSpecialWorld() || ((CourseId*)courseId)->isKoopaCastle() || ((CourseId*)courseId)->isKoopaFortress()) goto L1D;
        }
        return true;
    }
L1D:;
    isNeedStretch = false;
    return isNeedStretch;
}
