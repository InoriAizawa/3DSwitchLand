#include "Item/ItemAppearCountUpCoinThree.hpp"

#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void rp::appearCountUpCoinThreeByBlowDown(al::LiveActor* actor, EnemyStateBlowDown* state)
{
    sead::Vector3f* actorTrans = &al::getTrans(actor);
    rp::appearCountUpCoinThreeByMsg(actor, *actorTrans, state->mMsg);
}

void rp::appearCountUpCoinThreeByMsg(al::LiveActor* actor, const sead::Vector3f& trans, u32 msg)
{
    sead::Vector3f coinPos;
    sead::Vector3f coinPosWork;
    if (!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsgPlayerTailAttack(msg) && !al::isMsg61(msg)) {
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpCoin(actor);
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpCoin(actor);
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpCoin(actor);
        sead::Vector3f* gravity = &al::getGravity(actor);
        rp::appearPopCoins(actor, al::getTrans(actor), *gravity, trans, 1.0f, 3, NULL);
        return;
    }
    al::ISceneObj* itemDirector = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(itemDirector, 0x50) != 0 && ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->isRemainCountUpCoin(actor)) {
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPopCoin(actor);
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPopCoin(actor);
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPopCoin(actor);
        coinPosWork.setAdd(trans, sCountUpCoinAppearOffset);
        coinPos = coinPosWork;
        rp::appearCountUpCoinThree(actor, coinPos);
    }
}
