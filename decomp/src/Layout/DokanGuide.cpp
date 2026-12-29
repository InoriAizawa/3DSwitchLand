#include "Layout/DokanGuide.hpp"

#include "Layout/ButtonBack.hpp"
#include "Layout/SpotlightParts.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/DokanGuideNrvAppear.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void DokanGuide::control()
{
    sead::Vector3f worldPos;
    sead::Vector3f layoutPos;
    sead::Vector3f* dokanTrans = mDokanTrans;
    f32 y = dokanTrans->y;
    f32 z = dokanTrans->z;
    worldPos.x = dokanTrans->x;
    worldPos.y = y;
    worldPos.z = z;
    worldPos.y = y + 300.0f;
    al::calcLayoutPosFromWorldPos(&layoutPos, worldPos, 0.0f);
    al::setLayoutTrans(this, layoutPos);
}

DokanGuide::DokanGuide(const al::LayoutInitInfo& info, sead::Vector3f* dokanTrans)
    : al::LayoutActor("\223\171\212\307\203\113\203\103\203\150" /* 土管ガイド */)
{
    mDokanTrans = dokanTrans;
    initNerve(&sDokanGuideNrvAppear, 0);
    al::initLayoutActor(this, info, "GuideCrouch", NULL);
    al::LayoutActor::kill();
}
