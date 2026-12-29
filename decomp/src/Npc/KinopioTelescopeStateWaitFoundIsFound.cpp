#include "Npc/KinopioTelescopeStateWaitFoundIsFound.hpp"

#include "Camera/ScreenRadius.hpp"
#include "Layout/WindowConfirmSingle.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WindowConfirmSingleNrvEnd.hpp"
#include "Math/Vector.hpp"
#include "Npc/KinopioTelescope.hpp"
#include "Npc/KinopioTelescopeStateWaitFound.hpp"
#include "Types.hpp"

bool KinopioTelescopeStateWaitFound::isFound()
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    f32 screenRadius;
    sead::Vector3f judgePos;
    sead::Vector3f vector;
    screenRadius = 0.0f;
    sead::Vector3f* kinopioTrans = &al::getTrans(mKinopio);
    vector.setMul(sead::Vector3f::ey, 100.0f);
    vector2 = vector;
    vector4.setDiv(vector2, 2.0f);
    vector3 = vector4;
    vector5.setAdd(*kinopioTrans, vector3);
    judgePos = vector5;
    rp::tryCalcScreenRadius(&screenRadius, judgePos, 100.0f);
    return mJudgeRadius < screenRadius ? 1 : 0;
}

bool WindowConfirmSingle::isEnd()
{
    return al::isNerve((al::LiveActor*)this, &sWindowConfirmSingleNrvEnd);
}
