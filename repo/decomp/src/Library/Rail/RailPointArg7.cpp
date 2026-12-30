#include "Library/Rail/RailPointArg7.hpp"

#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Rail/Rail.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

s32 al::getRailPointArg7(al::LiveActor* actor, s32 pointNo)
{
    s32 arg7;
    s32 arg72 = -1;
    al::ByamlIter* pointIters = actor->mRailKeeper->mRail->mPointIters[pointNo];
    if (pointIters) {
        arg7 = arg72;
        pointIters->tryGetIntByKey(&arg7, "Arg7");
        arg72 = arg7;
    }
    return arg72;
}

// Whether a polygon with that normal faces down, by up to 70 degrees off.
bool al::isCeilingPolygon(const sead::Vector3f& normal, const sead::Vector3f& gravity)
{
    if (!al::isNearZero(normal, 0.001f)) {
        f32 normalDotGravity = normal.x * gravity.x + normal.y * gravity.y + normal.z * gravity.z;
        f32 absDot = normalDotGravity;
        if (!(normalDotGravity > 0.0f)) absDot = -absDot;
        if (absDot >= 0.34202015f) {
            f32 x7 = normalDotGravity;
            if (!(0.0f < normalDotGravity)) x7 = -x7;
            if (x7 < 0.34202015f || !(normalDotGravity < 0.0f)) return true;
        }
    }
    return false;
}
