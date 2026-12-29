#include "Library/Nerve/PoleGoalNrvTurn.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/TurnQuatDirectionH.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PoleGoalNrvJump.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/PoleGoal.hpp"
#include "MapObj/PoleGoalType.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Types.hpp"

void PoleGoalNrvTurn::execute(al::NerveKeeper* a1)
{
    sead::Vector3f turnDir;
    sead::Vector3f dirWork;
    sead::Vector3f frontHalf;
    sead::Vector3f sideDir;
    sead::Vector3f puppetDir;
    sead::Vector3f frontDir;
    sead::Vector3f frontWork;
    PoleGoal* host = (PoleGoal*)a1->mHost;
    al::calcSideDir(&sideDir, host);
    al::calcFrontDir(&frontDir, host);
    frontWork.setMul(frontDir, 0.5f);
    frontHalf = frontWork;
    dirWork.setAdd(sideDir, frontHalf);
    turnDir = dirWork;
    al::normalizeOrDirZ(&turnDir);
    f32 dirZ = -turnDir.z;
    f32 dirY = -turnDir.y;
    puppetDir.x = -turnDir.x;
    puppetDir.y = dirY;
    puppetDir.z = dirZ;
    al::turnQuatToDirectionH(&host->mPlayerQuat, puppetDir, 20.0f);
    rp::setPuppetQuat(host->mPlayerPuppet, host->mPlayerQuat);
    if (!host->mIsBgmSMB) {
        PoleGoalType goalType = host->mType;
        if (goalType == cPoleGoalType_Super) {
            if (al::isStep(host, 3)) startBgm("\203\116\203\212\203\101\201\133\221\345" /* クリアー大 */);
        } else if (goalType != cPoleGoalType_Last && al::isStep(host, 3)) {
            startBgm("\203\116\203\212\203\101\201\133" /* クリアー */);
        }
    }
    if (al::isGreaterStep(host, 0xD)) al::setNerve(host, &sPoleGoalNrvJump);
}
