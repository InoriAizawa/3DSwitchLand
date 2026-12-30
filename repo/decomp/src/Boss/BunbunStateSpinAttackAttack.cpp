#include "Boss/BunbunStateSpinAttackAttack.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunDamageTrack.hpp"
#include "Boss/BunbunHitReaction.hpp"
#include "Boss/BunbunParam.hpp"
#include "Boss/BunbunSpinAttackParam.hpp"
#include "Boss/BunbunStateBattle.hpp"
#include "Boss/BunbunStateSpinAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Movement/TurnMoveToPlayer.hpp"
#include "Library/Nerve/BunbunStateSpinAttackNrvAttackEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Types.hpp"
#include "Util/PlayerSightUtil.hpp"

void BunbunStateSpinAttack::exeAttack()
{
    sead::Matrix34f matrix;
    if (al::isFirstStep((al::IUseNerve*)this)) {
        al::tryStartAction(mBunbun, "Attack");
        al::tryStartAction(mSpin, "Spin");
    }
    bool isPlayerNear = rp::isPlayerInSightCone(mBunbun, 500.0f, 30.0f);
    BunbunSpinAttackParam* param = mParam;
    if (!isPlayerNear) {
        al::ActorParamMove* farMove = param->mFarMove;
        rp::walkAndTurnToPlayer(mBunbun, false, farMove->mMoveAccel, farMove->mGravity, farMove->mMoveFriction, farMove->mTurnSpeedDegree);
    } else {
        al::ActorParamMove* nearMove = param->mNearMove;
        rp::walkAndTurnToPlayer(mBunbun, false, nearMove->mMoveAccel, nearMove->mGravity, nearMove->mMoveFriction, nearMove->mTurnSpeedDegree);
    }
    if (al::isCollidedWall(mBunbun)) rp::startWallHitReaction(mBunbun, mWallHitMtx, mSideWallHitMtx);
    if (mDamageTracks && al::isLessStep((al::IUseNerve*)this, *mParam->mAttackTime - 0xF)) {
        s32 step = al::getNerveStep((al::IUseNerve*)this);
        s32 v17 = (s32)((join(0, step) + (s64)(s32)(s32)0x92492493 * step) >> 32);
        s32 trackNum = (v17 >> 2) - (v17 >> 0x1F);
        if (step + (trackNum - (trackNum << 3)) == 0) {
            al::LiveActor* deadActor = mDamageTracks->getDeadActor();
            if (deadActor) {
                nn::math::MTX34Copy(&matrix, &sIdentityMatrix34);
                al::makeMtxSRT(&matrix, mBunbun);
                ((BunbunDamageTrack*)deadActor)->appearAt(matrix);
            }
        }
    }
    if (!al::isStep((al::IUseNerve*)this, *mParam->mAttackTime)) return;
    al::setNerve((al::LiveActor*)this, &sBunbunStateSpinAttackNrvAttackEnd);
}
