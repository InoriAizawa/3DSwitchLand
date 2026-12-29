#include "Item/ItemStockDirectorStock.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/CameraVerticalAbsorber.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/QuatAxes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__CameraVerticalAbsorberNrvFollow.hpp"
#include "Library/Nerve/al__CameraVerticalAbsorberNrvFollowGround.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetActive.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerVelocityGet.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

void al::CameraVerticalAbsorber::updateAbsorbHeight(const sead::Vector3f& lookAt)
{
    sead::Vector3f diffDir;
    sead::Vector3f diffV;
    sead::Vector3f vector;
    sead::Vector3f* vector3f2;
    f32 absorbHeight;
    vector.setSub(lookAt, mPrevLookAt);
    diffV = vector;
    al::parallelizeVec(&diffV, sead::Vector3f::ey, diffV);
    f32 diffX = diffV.x;
    f32 y = diffV.y;
    f32 diffZ = diffV.z;
    mAbsorbHeight = __builtin_sqrtf(diffX * diffX + y * y + diffZ * diffZ);
    if (al::isNerve((al::LiveActor*)this, &sCameraVerticalAbsorberNrvFollow) || al::isNerve((al::LiveActor*)this, &sCameraVerticalAbsorberNrvFollowGround)) {
        f32 followSpeed = 0.0f;
        diffDir = diffV;
        al::normalizeOrZero(&diffDir);
        if (!rp::isPlayerOnGround() && !rp::isPlayerBindAction() && !rp::isPlayerPuppetActive()) {
            if (diffDir.y > 0.0f) {
                sead::Vector3f* vector3f = rp::getPlayerVelocity();
                if (vector3f->y <= 0.0f) goto L49;
            }
            if (!(diffDir.y < 0.0f)) goto L4F;
            vector3f2 = rp::getPlayerVelocity();
            if (!(vector3f2->y > 0.0f)) goto L4F;
        L49:;
            if (!al::isNerve((al::LiveActor*)this, &sCameraVerticalAbsorberNrvFollowGround)) goto L80;
        }
    L4F:;
        absorbHeight = mAbsorbHeight;
        if (absorbHeight < 0.0f) {
            absorbHeight = 0.0f;
        } else if (absorbHeight > 500.0f) {
            absorbHeight = 500.0f;
        }
        followSpeed = 10.0f + absorbHeight * 0.002f * 40.0f;
        if (!rp::isPlayerOnGround()) {
            sead::Vector3f* playerVelocity = rp::getPlayerVelocity();
            if (playerVelocity->y < 0.0f && al::isNerve((al::LiveActor*)this, &sCameraVerticalAbsorberNrvFollow)) {
                sead::Vector3f* fallVelocity = rp::getPlayerVelocity();
                f32 fallRate = fallVelocity->y * -0.022727273f;
                if (0.0f > fallRate) {
                    fallRate = 0.0f;
                } else if (fallRate > 1.0f) {
                    fallRate = 1.0f;
                }
                followSpeed = (1.0f + al::easeIn(fallRate) * 2.0f) * followSpeed;
            }
        }
    L80:;
        f32 absorbHeight2 = mAbsorbHeight;
        if (!(absorbHeight2 < followSpeed)) {
            mAbsorbHeight = absorbHeight2 - followSpeed;
        } else {
            mAbsorbHeight = 0.0f;
        }
    }
}
