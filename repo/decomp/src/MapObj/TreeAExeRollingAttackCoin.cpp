#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TreeANrvWait.hpp"
#include "Library/Shadow/ShadowVolumeDraw.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/TreeA.hpp"
#include "MapObj/TreeAParts.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void TreeA::exeRollingAttackCoin()
{
    sead::Vector3f coinPos;
    f32 degree;
    if (al::isFirstStep(this)) al::tryStartAction(this, "RollingAttack");
    if (al::isStep(this, 5)) {
        s32 appearedCoinNum = mAppearedCoinNum;
        while (mCoinNum > appearedCoinNum) {
            if (appearedCoinNum >= 3) {
                degree = al::getRandomDegree();
            } else {
                s32 degreeStep = (s32)(((s64)0x55555556 * (appearedCoinNum * 0x168)) >> 32);
                degree = (f32)(degreeStep - (degreeStep >> 0x1F));
            }
            f32 radian = degree * 0.017453292f;
            f32 offsetX = cosF(radian) * 150.0f;
            f32 offsetY = al::getRandom(155.0f, 230.0f);
            f32 offsetZ = sinF(radian) * 150.0f;
            coinPos.x = offsetX;
            coinPos.y = offsetY;
            coinPos.z = offsetZ;
            coinPos.setAdd(coinPos, al::getTrans(this));
            rp::appearPopCoin(this, coinPos, sead::Vector3f::zero, false);
            appearedCoinNum++;
            mAppearedCoinNum++;
        }
    }
    if (!al::isGreaterStep(this, 5) || !al::isActionEnd(this)) return;
    al::setNerve(this, &sTreeANrvWait);
}
