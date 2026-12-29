#include "Library/Nerve/KinokoPoisonNrvMove.hpp"

#include "Item/ItemKillByDeathArea.hpp"
#include "Item/KinokoPoison.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Types.hpp"

void KinokoPoison::turnToPlayer(f32 degree)
{
    sead::Vector3f vector;
    sead::Quatf turnQuat;
    sead::Vector3f toPlayerH;
    sead::Vector3f toPlayer;
    sead::Vector3f velocityH;
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    vector.setSub(*vector3f, al::getTrans(this));
    toPlayer = vector;
    al::verticalizeVec(&toPlayerH, al::getGravity(this), toPlayer);
    f32 x13 = toPlayerH.x;
    f32 y = toPlayerH.y;
    f32 z = toPlayerH.z;
    if (x13 * x13 + y * y + z * z >= 40000.0f) {
        sead::Vector3f* vector3f2 = &al::getVelocity(this);
        al::verticalizeVec(&velocityH, al::getGravity(this), *vector3f2);
        turnQuat = *&sead::Quatf::unit;
        al::turnQuatVecToVec(&turnQuat, turnQuat, velocityH, toPlayerH, degree * 0.017453292f);
        sead::Vector3f* vector3f3 = al::getVelocityPtr(this);
        f32 z2 = vector3f3->z;
        f32 y2 = turnQuat.y;
        f32 x34 = vector3f3->x;
        f32 x35 = turnQuat.x;
        f32 y3 = vector3f3->y;
        f32 z3 = turnQuat.z;
        f32 w = turnQuat.w;
        f32 x36 = y2 * z2 - z3 * y3 + w * x34;
        f32 x37 = x35 * y3 - y2 * x34 + w * z2;
        f32 x38 = -(x35 * x34) - y2 * y3 - z3 * z2;
        f32 x39 = z3 * x34 - x35 * z2 + w * y3;
        vector3f3->x = x36 * w - x39 * z3 + x37 * y2 - x38 * x35;
        vector3f3->y = x39 * turnQuat.w + x36 * turnQuat.z - x37 * turnQuat.x - x38 * turnQuat.y;
        vector3f3->z = x39 * turnQuat.x - x36 * turnQuat.y + x37 * turnQuat.w - x38 * turnQuat.z;
    }
}

void KinokoPoisonNrvMove::execute(al::NerveKeeper* a1)
{
    KinokoPoison* host = (KinokoPoison*)a1->mHost;
    if (!rp::killItemByDeathArea(host)) {
        al::updateNerveState(host);
        if (al::isOnGround(host, 0)) {
            host->turnToPlayer(4.0f);
            al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeOjLvKinokoPoisonRunning", 2);
        }
    }
}
