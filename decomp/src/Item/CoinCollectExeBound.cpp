#include "Item/CoinCollect.hpp"
#include "Item/CoinCollectParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CoinCollectNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPropertyFront.hpp"
#include "Types.hpp"

// The medal of a mystery box or StreetPassObj drops and bounces until it is slow.
void CoinCollect::exeBound()
{
    if (al::isFirstStep(this)) {
        al::tryStartAction(this, "Wait");
        al::setSklAnimFrameRate(this, 0, 0.0f);
        sead::Vector3f* velocity = al::getVelocityPtr(this);
        sead::Vector3f up;
        up.setMul(sead::Vector3f::ey, 5.0f);
        *velocity = up;
    }
    sead::Vector3f* velocity = al::getVelocityPtr(this);
    sead::Vector3f gravity;
    gravity.setMul(sead::Vector3f::ey, -3.5f);
    velocity->setAdd(*velocity, gravity);
    if (al::isOnGround(this, 0)) {
        if (al::getSklAnimFrameRate(this, 0) == 0.0f) al::setSklAnimFrameRate(this, 0, 1.0f);
        sead::Vector3f* boundVelocity = al::getVelocityPtr(this);
        sead::Vector3f bound;
        bound.setMul(al::getVelocity(this), -0.5f);
        *boundVelocity = bound;
        if (al::getVelocity(this).y >= 10.0f) {
            f32 volume = al::getVelocity(this).y * 0.04f;
            if (volume > 0.05f) al::startSeByNameWithVolume(&((al::IUseAudioKeeper&)*this), "SeOjCoinCollectBound", volume);
            al::startHitReaction(this, "\203\157\203\105\203\223\203\150" /* バウンド */);
            return;
        }
        sead::Vector3f* stopVelocity = al::getVelocityPtr(this);
        stopVelocity->x = 0.0f;
        stopVelocity->y = 0.0f;
        stopVelocity->z = 0.0f;
        al::setNerve(this, &sCoinCollectNrvWait);
    }
}
