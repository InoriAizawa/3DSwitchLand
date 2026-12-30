#include "Library/Camera/CameraTicketInit.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/StageClearInfo.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageClearInfoNrvCountEnd.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::CameraTicket* al::initCameraTicket(const char* name, s32 placementCameraId, s32 kind, sead::Vector3f* trans)
{
    s32 ticketId[4];
    new (ticketId) al::CameraTicketId(name, placementCameraId, kind, trans);
    return ((al::CameraDirector*)al::getSceneObj(cSceneObjId_CameraDirector))->createTicket(*(al::CameraTicketId*)ticketId);
}

bool rp::isCourseLuigiAppear(s32 serialIndex)
{
    s32 isAppear;
    if (getGameDataHolder()->getCurrentFile()->calcLuigiAppearCourseIndex() == serialIndex) {
        isAppear = 1;
    } else {
        isAppear = 0;
    }
    return isAppear;
}

sead::Heap* al::getCourseSelectHeap()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    return systemKit->mMemorySystem->mCourseSelectHeap;
}

bool StageClearInfo::isCountEnd()
{
    s32 isEnd;
    if (al::isNerve((al::LiveActor*)this, &sStageClearInfoNrvCountEnd) && al::isGreaterStep((al::IUseNerve*)this, 0x1E)) {
        isEnd = 1;
    } else {
        isEnd = 0;
    }
    return isEnd;
}
