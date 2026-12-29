#include "Enemy/HoppunDie.hpp"

#include "Enemy/EnemyCounter.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/Hoppun.hpp"
#include "Enemy/HoppunItemType.hpp"
#include "Enemy/PooSpanner.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Item/KickKouraParts.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "System/PhotoDatabase.hpp"

void Hoppun::exeDie()
{
    sead::Vector3f coinPos;
    sead::Vector3f vector;
    sead::Quatf* quatf2;
    sead::Quatf* quatf3;
    sead::Quatf* quatf4;
    sead::Quatf* quatf5;
    sead::Quatf* quatf6;
    if (al::isFirstStep(this)) {
        al::tryStartAction(this, "Die");
        al::setVelocityZero(this);
    }
    if (!al::isGreaterEqualStep(this, 0)) return;
    EnemyCounter* enemyCounter = mEnemyCounter;
    if (!enemyCounter || !enemyCounter->mIsItemMemberNext) {
        switch (mItemType) {
        case cHoppunItemType_Coin:
            if (!rp::isMsgPlayerHipDropAll(mStateBlowDown->mMsg) && !rp::isMsgHipDrop5Or8(mStateBlowDown->mMsg)) {
                if (!al::isMsg3(mStateBlowDown->mMsg) && !al::isMsgUpperPunch(mStateBlowDown->mMsg) && !rp::isMsgRollingAttack15(mStateBlowDown->mMsg) && !al::isMsgPlayerRollingAttack(mStateBlowDown->mMsg)) {
                    rp::appearCoinByBlowDown(this, mStateBlowDown);
                } else {
                    vector.setAdd(al::getTrans(this), sHoppunCoinOffset);
                    coinPos = vector;
                    rp::appearCountUpCoin(this, coinPos);
                }
            } else {
                rp::appearCountUpCoinAbove(this);
            }
            break;
        case cHoppunItemType_KinokoSuper:
            quatf2 = &al::getQuat(this);
            rp::appearItemKinokoSuper(this, al::getTrans(this), *quatf2);
            break;
        case cHoppunItemType_FireFlower:
            quatf3 = &al::getQuat(this);
            rp::appearItemFireFlower(this, al::getTrans(this), *quatf3);
            break;
        case cHoppunItemType_SuperLeaf:
            quatf4 = &al::getQuat(this);
            rp::appearItemSuperLeaf(this, al::getTrans(this), *quatf4);
            break;
        case cHoppunItemType_OneUp:
            quatf5 = &al::getQuat(this);
            rp::appearOneUpPopUp(this, al::getTrans(this), *quatf5);
            break;
        case cHoppunItemType_Poison:
            quatf6 = &al::getQuat(this);
            rp::appearItemPoison(this, al::getTrans(this), *quatf6);
            break;
        default:
            break;
        }
    } else {
        sead::Quatf* quatf = &al::getQuat(this);
        rp::appearItemSuperLeaf(this, al::getTrans(this), *quatf);
        al::startHitReaction(this, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
    }
    al::BreakModel* breakModel = mBreakModel;
    breakModel->appear();
    al::startHitReactionBreak(this);
    kill();
}
