#include "Enemy/DossunTail.hpp"
#include "Enemy/DossunTailParts.hpp"
#include "Enemy/Kameck.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Movement/TurnFrontToDirH.hpp"
#include "Library/Nerve/DossunTailNrvJumpSign.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void DossunTail::exeTurn()
{
    sead::Vector3f targetDir;
    f32 targetX;
    f32 targetZ;
    if (al::isFirstStep(this)) {
        copyMatrix(&mCollisionMtx, getBaseMtx());
        al::setCollisionSyncMtx(this, &mCollisionMtx);
    }
    if (!al::isLoopRail(this)) {
        sead::Vector3f* vector3f = &al::getRailDir(this);
        targetX = -vector3f->x;
        targetZ = -vector3f->z;
    } else {
        sead::Vector3f* vector3f2 = &al::getRailDir(this);
        targetX = vector3f2->x;
        targetZ = vector3f2->z;
    }
    targetDir.x = targetX;
    targetDir.y = 0.0f;
    targetDir.z = targetZ;
    al::normalizeOrZero(&targetDir);
    sead::Vector3f* front = &al::getFront(this);
    f32 frontDot = front->x * targetDir.x + front->y * targetDir.y + front->z * targetDir.z;
    if (!(frontDot > cosF(0.17453292f))) {
        al::turnFrontToDirDegreeH(this, al::getFrontPtr(this), targetDir, 5.0f);
        if (al::isFirstStep(this)) al::tryStartAction(this, "Turn");
    } else {
        al::faceToDirection(this, targetDir);
        al::setCollisionSyncMtx(this, al::getJointMtxPtr(this, "Dossun"));
        al::resetPosition(this);
        al::setNerve(this, &sDossunTailNrvJumpSign);
    }
}
