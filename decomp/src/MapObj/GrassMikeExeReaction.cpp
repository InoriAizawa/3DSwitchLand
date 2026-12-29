#include "Boss/KoopaFunction.hpp"
#include "Enemy/PooSpanner.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityFast.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatAxes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/GrassMikeNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/GrassMike.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void GrassMike::exeReaction()
{
    if (al::isFirstStep(this)) {
        if (mIsCoin != 0) rp::appearCountUpCoinAbove(this, 150.0f);
        if (mItemIndex != 0) appearItem();
        if (field<u8>(this, 0x5E) == 0) {
            sead::FormatFixedSafeString<64> actionName("Blow%d", mColor);
            al::tryStartAction(this, actionName.cstr());
            field<u8>(this, 0x5E) = 1;
            if (mMicFrames <= 5) {
                al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeOjGrassMikeBlow");
            } else {
                al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeOjGrassMikeMicWind");
            }
        } else {
            al::tryStartAction(this, "ReactionAfter");
        }
    }
    if (field<u8>(this, 0x5D) != 0 && (!al::isNear(this, al::getPlayerActor(), 140.0f) || al::isVelocitySlow(al::getPlayerActor(), 4.0f)) && !rp::isPlayerBindAction()) field<u8>(this, 0x5D) = 0;
    if (!al::isActionEnd(this)) return;
    al::setNerve(this, &sGrassMikeNrvWait);
}
