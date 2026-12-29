#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Boss/PunpunStateShellAttackRecoverShell.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvBrake.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvRecoverShell.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvRecoverShellStart.hpp"
#include "Types.hpp"

bool PunpunStateShellAttack::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v7;
    if (!al::isNerve((al::LiveActor*)this, &sPunpunStateShellAttackNrvRecoverShellStart) && !al::isNerve((al::LiveActor*)this, &sPunpunStateShellAttackNrvRecoverShell)) {
        if ((al::isMsgPlayerTrample(msg) || al::isMsgPlayerTailAttack(msg)) && mTrampleInvalidTimer == 0) {
            mTrampleInvalidTimer = 5;
            rp::startHitReactionAttackerByMsg(msg, self, other);
            al::startHitReaction(mPunpun, "\203\122\203\105\203\211\216\236\202\314\223\245\202\335\226\263\214\370" /* コウラ時の踏み無効 */);
            return true;
        }
        if (!rp::isMsgTrample7Or10(msg)) {
            if (!al::isMsgPlayerFireBallAttack(msg)) {
                v7 = al::isMsgPlayerBoomerangReflect(msg);
                if (!v7) return v7;
            }
            rp::startHitReactionAttackerByMsg(msg, self, other);
        } else {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            al::startHitReaction(mPunpun, "\203\122\203\105\203\211\216\236\202\314\223\245\202\335\226\263\214\370" /* コウラ時の踏み無効 */);
        }
        return true;
    }
    v7 = false;
    return v7;
}
