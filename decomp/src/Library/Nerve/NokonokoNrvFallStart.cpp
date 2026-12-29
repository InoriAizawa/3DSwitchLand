#include "Library/Nerve/NokonokoNrvFallStart.hpp"

#include "Enemy/Nokonoko.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/NokonokoNrvFall.hpp"
#include "Library/Nerve/NokonokoNrvWalk.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"

void NokonokoNrvFallStart::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    Nokonoko* host = (Nokonoko*)a1->mHost;
    sead::Vector3f* vector3f = al::getVelocityPtr(host);
    vector.setMul(al::getGravity(host), 3.0f);
    vector2 = vector;
    vector3f->setAdd(*vector3f, vector2);
    sead::Vector3f* vector3f2 = al::getVelocityPtr(host);
    vector3f2->setMul(*vector3f2, 0.95f);
    if (!al::isOnGround(host, 0)) {
        if (al::isStep(host, 0xA)) al::setNerve(host, &sNokonokoNrvFall);
    } else {
        al::setNerve(host, &sNokonokoNrvWalk);
    }
}
