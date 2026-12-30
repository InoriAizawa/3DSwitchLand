#include "Library/Nerve/NerveRate.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaStateJumpSuper.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/KillerGenerator.hpp"
#include "Enemy/PooSpanner.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/PhotoDatabase.hpp"
#include "Types.hpp"

f32 al::calcNerveRate(al::IUseNerve* user, s32 startStep, s32 endStep)
{
    al::NerveKeeper* nerveKeeper = user->getNerveKeeper();
    f32 rate = al::normalize((f32)nerveKeeper->mStep, (f32)startStep, (f32)endStep);
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    return rate;
}

f32 al::calcNerveValue(al::IUseNerve* user, s32 stepNum, f32 start, f32 end)
{
    return al::lerpValue(al::calcNerveRate(user, stepNum), start, end);
}

bool al::isStep(al::IUseNerve* user, s32 step)
{
    al::NerveKeeper* nerveKeeper = user->getNerveKeeper();
    return nerveKeeper->mStep == step ? 1 : 0;
}

void al::resetSeEmitterPosition(al::IUseAudioKeeper* user)
{
    user->getAudioKeeper()->resetEmitterPosition();
}

bool KillerGenerator::tryAppearCountUpCoin(al::LiveActor* killer)
{
    s32 isAppeared;
    if (mAppearedCoinNum >= mMaxCoinNum) {
        isAppeared = 0;
    } else {
        rp::appearCountUpCoinAbove(this, al::getTrans(killer));
        mAppearedCoinNum++;
        isAppeared = 1;
    }
    return isAppeared;
}

bool KillerGenerator::tryAppearSuperLeaf(al::LiveActor* killer)
{
    s32 superLeafInterval = mSuperLeafInterval;
    if (superLeafInterval != 0) {
        s32 superLeafCount = mSuperLeafCount;
        if (superLeafInterval - 1 <= superLeafCount) {
            mSuperLeafCount = 0;
            if (mAppearedSuperLeafNum < mMaxSuperLeafNum) {
                sead::Quatf* quatf = &al::getQuat(killer);
                rp::appearItemSuperLeaf(this, al::getTrans(killer), *quatf);
                al::startHitReaction(killer, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
                mAppearedSuperLeafNum++;
                return true;
            }
            superLeafInterval = 0;
        } else {
            mSuperLeafCount = superLeafCount + 1;
            superLeafInterval = 0;
        }
    }
    return superLeafInterval;
}
