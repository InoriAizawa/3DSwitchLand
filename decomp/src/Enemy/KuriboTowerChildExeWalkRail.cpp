#include "Enemy/KuriboTower.hpp"
#include "Enemy/KuriboTowerChild.hpp"
#include "Enemy/KuriboTowerReflect.hpp"
#include "Enemy/KuriboTowerStack.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Movement/TurnFrontToDirH.hpp"
#include "Library/Nerve/KuriboTowerChildNrvFall.hpp"
#include "Library/Nerve/KuriboTowerChildNrvFindPlayer.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Types.hpp"

void KuriboTowerChild::exeWalkRail()
{
    sead::Vector3f velocity;
    sead::Vector3f dirToRail;
    sead::Vector3f toRailPos;
    sead::Vector3f vector;
    f32 y;
    if (al::isFirstStep(this)) al::tryStartAction(this, "WalkBottom");
    if (!rp::isPlayerStatueOnGround() && ((mTower->isExistArea() && rp::isPlayerInAreaObj((S_0026F5E4*)mTower)) || !mTower->isExistArea()) && rp::isFindPlayer(this, al::getFront(this), &sKuriboTowerChildWalkerStateParam)) {
        sead::Vector3f* playerTrans = &rp::getPlayerPos();
        y = playerTrans->y;
        sead::Vector3f* trans = &al::getTrans(this);
        if (trans->y + 90.0f > y && al::isGreaterStep(this, 0xF)) {
            al::setNerve(this, &sKuriboTowerChildNrvFindPlayer);
            return;
        }
    }
    if (!mTower->tryNextRailPoint(this, 10.0f)) {
        sead::Vector3f* railPos = mTower->getRailPoint();
        toRailPos.setSub(*railPos, al::getTrans(this));
        dirToRail = toRailPos;
        al::verticalizeVec(&dirToRail, al::getGravity(this), dirToRail);
        if (al::normalizeOrZero(&dirToRail)) return;
        sead::Vector3f* front = &al::getFront(this);
        f32 cosAngle = dirToRail.x * front->x + dirToRail.y * front->y + dirToRail.z * front->z;
        if (cosAngle > cosF(0.2617994f)) {
            vector.setMul(dirToRail, 6.0f);
            velocity = vector;
            al::setVelocity(this, velocity);
        }
        al::turnFrontToDirDegreeH(this, al::getFrontPtr(this), dirToRail, 5.0f);
    }
    updateVelocity(&sKuriboTowerChildWalkerStateParam);
    if (!al::isOnGround(this, 2)) al::setNerve(this, &sKuriboTowerChildNrvFall);
}
