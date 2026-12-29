#include "Boss/KoopaMovePointSearch.hpp"
#include "Item/ItemKillByDeathArea.hpp"
#include "Item/SuperStar.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Collision/VelocityRebound.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Movement/LimitVelocityDirVH.hpp"
#include "Library/Movement/ReboundVelocity.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Types.hpp"

void SuperStar::exeBound()
{
    sead::Vector3f boundDir;
    al::addVelocityToGravity(this, 2.0f);
    al::limitVelocityDirVH(this, al::getGravity(this), 28.0f, 6.0f);
    if (al::isOnGround(this, 0)) {
        if (rp::killItemByDeathArea(this)) return;
        sead::Vector3f* velocity = &al::getVelocity(this);
        f32 boundRate = velocity->y * -0.042857148f;
        f32 volume = 1.0f;
        if (!(boundRate < 0.0f)) {
            if (!(boundRate > volume)) {
                volume = boundRate;
                if (volume <= 0.2f) goto L32;
            }
            al::startSeByNameWithVolume(&((al::IUseAudioKeeper&)*this), "SeOjSuperStarBound", volume);
        }
    L32:;
        sead::Vector3f* curVelocity = &al::getVelocity(this);
        f32 velocityX = curVelocity->x;
        f32 velocityY = curVelocity->y;
        boundDir.z = curVelocity->z;
        boundDir.x = velocityX;
        boundDir.y = velocityY;
        if (al::normalizeOrZero(&boundDir)) al::calcFrontDir(&boundDir, this);
        al::setVelocityBlowDir(this, boundDir, 6.0f, 28.0f);
        al::startHitReaction(this, "\222\205\222\156" /* 着地 */);
    }
    al::reboundVelocityFromCollision(this, 1.0f, 0.0f, 1.0f);
}
