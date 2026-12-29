#include "Boss/PunpunStateShellAttackFall.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Boss/PunpunStateShellAttackParam.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Effect/EffectKeeperEmit.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvBrake.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvLand.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Types.hpp"

void PunpunStateShellAttack::exeFall()
{
    sead::Vector3f fallVelocity;
    sead::Vector3f vector;
    if (al::isFirstStep((al::IUseNerve*)this)) {
        sead::Vector3f* gravity = &al::getGravity(mPunpun);
        vector.setMul(*gravity, *mParam->mFallSpeed);
        fallVelocity = vector;
        al::setVelocity(mPunpun, fallVelocity);
        al::IUseEffectKeeper* shell = (al::IUseEffectKeeper*)(void*)mShell;
        if (shell) shell = (al::IUseEffectKeeper*)((u8*)shell + 0x4);
        al::emitEffect(shell, "Fall", NULL);
    }
    al::addVelocityToGravity(mPunpun, *mParam->mFallGravity);
    al::scaleVelocity(mPunpun, *mParam->mFallAirResistance);
    updateSpin();
    if (!al::isCollidedGround(mPunpun)) return;
    al::startHitReaction(mPunpun, "\203\130\203\112\203\103\203\101\203\136\203\142\203\116[\222\205\222\156]" /* スカイアタック[着地] */);
    al::setVelocityZero(mPunpun);
    al::tryStartAction(mShell, "Land");
    al::IUseEffectKeeper* shell2 = (al::IUseEffectKeeper*)(void*)mShell;
    if (shell2) shell2 = (al::IUseEffectKeeper*)((u8*)shell2 + 0x4);
    al::deleteEffect(shell2, "Fall");
    if (mAttackNum >= *mParam->mAttackNum) {
        al::setNerve((al::LiveActor*)this, &sPunpunStateShellAttackNrvBrake);
        return;
    }
    al::setNerve((al::LiveActor*)this, &sPunpunStateShellAttackNrvLand);
}
