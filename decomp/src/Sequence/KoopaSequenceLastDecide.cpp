#include "Boss/Koopa.hpp"
#include "Boss/KoopaBattleVibration.hpp"
#include "Boss/KoopaSequenceLast.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvDash.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvDashAttack.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvFireLong.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvFirePlayer.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvJumpHorizontal.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvJumpSuper.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvJumpVertical.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvPunch.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvThrow.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvThrowBarrel.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvTurn.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

// Picks the next move by the place where Bowser stands and by where the player is.
void KoopaSequenceLast::exeDecide()
{
    if (al::isGreaterEqualStep((al::IUseNerve*)this, 0)) {
        s32 prevPointIndex = mKoopa->getMovePointIndex();
        if (mKoopa->isPlayerInArea() && !mKoopa->isSwitchPressed()) {
            if (!mIsUseBattleCamera) {
                mKoopa->selectMovePointNearPlayer();
                al::setNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvJumpSuper);
            } else {
                al::setNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvJumpHorizontal);
            }
            mIsUseBattleCamera = true;
        } else {
            bool isPointSelected = mKoopa->selectMovePointInRange();
            Koopa* koopa = mKoopa;
            if (!isPointSelected) {
                bool v13 = koopa->isDashPoint();
                Koopa* koopa2 = mKoopa;
                if (!v13) {
                    if (koopa2->isPlayerInFront()) {
                        if (mKoopa->isThrowPoint()) {
                            al::setNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvThrow);
                            return;
                        }
                        if (mKoopa->isThrowBarrelPoint()) {
                            al::setNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvThrowBarrel);
                            return;
                        }
                        if (mIsBlown) goto L8A;
                        al::setNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvFirePlayer);
                        return;
                    }
                } else {
                    koopa2->resetFireRate();
                    if (mKoopa->isPlayerInFront()) {
                        if (!mKoopa->isPlayerInDashWidth() || !mKoopa->isPlayerOnDashPath()) goto L8A;
                        if (!mKoopa->isPlayerInDashAttackRange()) {
                            al::setNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvDash);
                            return;
                        }
                        al::setNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvDashAttack);
                        return;
                    }
                }
                al::setNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvTurn);
                return;
            L8A:;
                al::setNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvFireLong);
                return;
            }
            if (!koopa->isPunchPoint()) {
                if (!mKoopa->isDashPoint()) {
                    al::setNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvJumpVertical);
                } else {
                    al::setNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvJumpSuper);
                }
            } else {
                al::setNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvPunch);
            }
        }
        if (!al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvJumpHorizontal)) mKoopa->invalidateMovePoint(prevPointIndex);
    }
}
