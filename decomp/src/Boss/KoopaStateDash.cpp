#include "Boss/KoopaStateDash.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KoopaStateDashNrvDash.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void KoopaStateDash::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sKoopaStateDashNrvDash);
}

void KoopaStateDashNrvDash::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f koopaTrans;
    sead::Vector3f dashDir;
    sead::Vector3f dashPathPos;
    KoopaStateDash* host = (KoopaStateDash*)a1->mHost;
    bool v = al::isFirstStep((al::IUseNerve*)host);
    if (v) al::tryStartAction(host->mKoopa, "Dash");
    bool v5 = host->mKoopa->isPlayerInFront();
    if (!v5 || !host->mKoopa->isPlayerInDashWidth() || !host->mKoopa->isPlayerOnDashPath() || host->mKoopa->isPlayerInDashAttackRange()) {
        host->kill();
        return;
    }
    sead::Vector3f* vector3f = &al::getTrans(host->mKoopa);
    f32 x13 = vector3f->x;
    f32 y = vector3f->y;
    koopaTrans.z = vector3f->z;
    koopaTrans.x = x13;
    koopaTrans.y = y;
    sead::Vector3f* vector3f2 = &rp::getPlayerPos();
    f32 x14 = koopaTrans.x - vector3f2->x;
    f32 x15 = koopaTrans.y - vector3f2->y;
    f32 x16 = koopaTrans.z - vector3f2->z;
    sead::Vector3f* vector3f3 = &rp::getPlayerPos();
    rp::calcDashPathPos(&dashPathPos, host->mKoopa, *vector3f3);
    vector.setSub(dashPathPos, koopaTrans);
    vector2 = vector;
    bool v9 = al::tryNormalize(&dashDir, vector2);
    if (!v9) {
        rp::turnToDirDegree(host->mKoopa, dashDir, 6.0f);
        al::moveTransLocalAxis(host->mKoopa, 2, __builtin_sqrtf(x14 * x14 + x15 * x15 + x16 * x16) < 1000.0f ? 20.0f : 25.0f);
    }
}

KoopaStateDash::KoopaStateDash(Koopa* koopa)
{
    mKoopa = koopa;
    initNerve(&sKoopaStateDashNrvDash, 0);
}
