#include "Boss/KoopaStateJumpSuper.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Collision/SphereMoveCheck.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KickStoneStateHoleNrvFall.hpp"
#include "Library/Nerve/NerveEaseIn.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveSmoothValue.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/RollingShakeMapPartsNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/RollingShakeMapParts.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void RollingShakeMapParts::exeShake()
{
    sead::Vector3f upDir;
    f32 x17;
    if (al::isFirstStep(this)) {
        al::tryStartActionIfExist(this, "Shake");
        al::tryOnStageSwitchA(&((al::IUseStageSwitch&)*this));
    }
    if (!al::isLessEqualStep(this, 3)) {
        x17 = al::calcNerveSmoothValue(this, 3, 0x28, 0.2f, 0.0f);
    } else {
        x17 = al::calcNerveEaseInValue(this, 3, 0.0f, 0.2f);
    }
    f32 radian = al::modf(al::calcNerveValue(this, 0x28, 0.0f, 1080.0f) + 360.0f, 360.0f) * 0.017453292f;
    f32 x34 = sinF(radian) * x17;
    upDir.z = cosF(radian) * x17;
    upDir.x = x34;
    upDir.y = 1.0f;
    al::normalizeOrZero(&upDir);
    al::turnQuatUpToDir(al::getQuatPtr(this), mInitQuat, upDir, 1.0f);
    if (al::isGreaterEqualStep(this, 0x28)) al::setNerve(this, &sRollingShakeMapPartsNrvWait);
}
