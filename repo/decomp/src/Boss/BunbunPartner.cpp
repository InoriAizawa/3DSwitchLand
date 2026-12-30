#include "Boss/BunbunPartner.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunParts.hpp"
#include "Boss/BunbunStateBattleBase.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Nerve/BunbunNrvBattle1st.hpp"
#include "Library/Nerve/BunbunNrvBattle2nd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Player/PuppetMoveInAir.hpp"

void Bunbun::notifyPartnerDead()
{
    al::CameraTicket* defaultCamera;
    if (!al::isNerve(this, &sBunbunNrvBattle1st)) {
        if (!al::isNerve(this, &sBunbunNrvBattle2nd)) return;
        BunbunStateBattleBase* stateBattle2nd = mStateBattle2nd;
        if (stateBattle2nd->isKouraAttack()) goto LD;
    } else {
        BunbunStateBattleBase* stateBattle1st = mStateBattle1st;
        if (stateBattle1st->isKouraAttack()) goto LD;
    }
    defaultCamera = mDefaultCamera;
    goto L10;
LD:;
    defaultCamera = mShellAttackCamera;
L10:;
    al::startCamera(defaultCamera);
    mIsPartnerDead = true;
}
