#include "Item/ItemAppearCoinByBlowDown.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "MapObj/WaterFlowChecker.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

void rp::appearCoinByBlowDown(al::LiveActor* actor, const sead::Vector3f& trans, EnemyStateBlowDown* state)
{
    rp::appearCoinByMsg(actor, trans, state->mMsg);
}

void rp::calcWaterFlow(sead::Vector3f* outFlow, WaterFlowChecker* flowChecker, const sead::Vector3f& position)
{
    sead::Vector3f areaFlow;
    sead::Vector3f flowDir;
    sead::Vector3f flowWork;
    flowChecker->calcWaterFlow(outFlow, position);
    al::AreaObj* areaObj = al::findAreaObj("WaterFlowArea", position);
    al::AreaObj* flowArea = areaObj;
    if (flowArea) {
        s32 flowPower = al::getAreaObjArg0(areaObj);
        if (flowPower < 0) flowPower = 0x64;
        flowDir.x = flowArea->mBaseMtx.m[0][1];
        flowDir.y = flowArea->mBaseMtx.m[1][1];
        flowDir.z = flowArea->mBaseMtx.m[2][1];
        al::normalizeOrZero(&flowDir);
        flowWork.setMul(flowDir, (f32)flowPower * 0.1f);
        areaFlow = flowWork;
        areaObj = (al::AreaObj*)outFlow;
        ((sead::Vector3f*)areaObj)->setAdd(*outFlow, areaFlow);
    }
}
