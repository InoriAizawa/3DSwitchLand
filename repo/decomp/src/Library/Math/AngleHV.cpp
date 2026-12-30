#include "Library/Math/AngleHV.hpp"

#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObjFind.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool al::isInAngleHV(const sead::Vector3f& vec, const sead::Vector3f& front, const sead::Vector3f& up, f32 radianH, f32 radianV)
{
    sead::Vector3f horizontalDir;
    sead::Vector3f upDir;
    sead::Vector3f dir;
    sead::Vector3f frontDir;
    s32 isInAngle;
    f32 limitedRadianV = radianV;
    f32 x2 = vec.x;
    if (limitedRadianV > 1.5707964f) limitedRadianV = 1.5707964f;
    dir.x = x2;
    dir.y = vec.y;
    dir.z = vec.z;
    if (!al::normalizeOrZero(&dir)) {
        frontDir.x = front.x;
        frontDir.y = front.y;
        frontDir.z = front.z;
        if (!al::normalizeOrZero(&frontDir)) {
            upDir.x = up.x;
            upDir.y = up.y;
            upDir.z = up.z;
            if (!al::normalizeOrZero(&upDir)) {
                horizontalDir.setMulAdd(-(up.z * vec.z + (up.x * vec.x + up.y * vec.y)), up, vec);
                al::normalizeOrZero(&horizontalDir);
                f32 dotH = horizontalDir.x * frontDir.x + horizontalDir.y * frontDir.y + horizontalDir.z * frontDir.z;
                if (!(dotH < cosF(radianH))) {
                    f32 dotUp = dir.x * upDir.x + dir.y * upDir.y + dir.z * upDir.z;
                    f32 sinV = sinF(limitedRadianV);
                    f32 x31 = sinV;
                    if (!(dotUp > 0.0f)) dotUp = -dotUp;
                    if (!(x31 > 0.0f)) sinV = -sinV;
                    if (!(dotUp > sinV)) {
                        isInAngle = 1;
                        return isInAngle;
                    }
                }
            }
        }
    }
    isInAngle = 0;
    return isInAngle;
}

bool al::isPadTriggerAnyABXY(s32 port)
{
    bool isTriggered;
    if (!al::isPadTrigger(port, 1) && !al::isPadTrigger(port, 2) && !al::isPadTrigger(port, 8)) {
        isTriggered = al::isPadTrigger(port, 16);
        if (!isTriggered) return isTriggered;
    }
    isTriggered = true;
    return isTriggered;
}
