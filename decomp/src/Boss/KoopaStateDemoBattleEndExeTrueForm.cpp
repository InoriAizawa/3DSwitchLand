#include "Boss/KoopaStateDemoBattleEndExeTrueForm.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Boss/Koopa.hpp"
#include "Boss/KoopaStateDemoBattleEnd.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStateDemoBattleEndNrvEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/EntranceCameraObj.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void KoopaStateDemoBattleEnd::exeTrueForm()
{
    sead::Vector3f leafTrans;
    sead::Vector3f newLeafTrans;
    sead::Vector3f modelTrans;
    sead::Vector3f newModelTrans;
    sead::Vector3f cameraDiff;
    sead::Vector3f cameraDir;
    sead::Vector3f upDir;
    sead::Quatf quatf;
    f32 y;
    f32 z;
    al::LiveActor* trueFormModel = mKoopa->getTrueFormModel();
    al::LiveActor* leafModel = mKoopa->getTrueFormLeafModel();
    if (al::isFirstStep((al::IUseNerve*)this)) {
        al::hideModel(mKoopa);
        sead::Vector3f* cameraPos = al::getSceneCameraPos();
        cameraDiff.setSub(*cameraPos, al::getTrans(mKoopa));
        cameraDir = cameraDiff;
        sead::Vector3f* gravity = &al::getGravity(trueFormModel);
        f32 x17 = -gravity->y;
        f32 x18 = -gravity->z;
        upDir.x = -gravity->x;
        upDir.y = x17;
        upDir.z = x18;
        al::makeQuatUpFront(&quatf, upDir, cameraDir);
        modelTrans.setAdd(al::getTrans(mKoopa), sKoopaTrueFormOffset);
        y = modelTrans.y;
        z = modelTrans.z;
        newModelTrans.x = modelTrans.x;
        newModelTrans.y = y;
        newModelTrans.z = z;
        al::setTrans(trueFormModel, newModelTrans);
        al::updatePoseQuat(trueFormModel, quatf);
        al::tryStartAction(trueFormModel, "FallDown");
        trueFormModel->appear();
        leafTrans.setAdd(al::getTrans(mKoopa), sKoopaTrueFormOffset);
        f32 y2 = leafTrans.y;
        f32 z2 = leafTrans.z;
        newLeafTrans.x = leafTrans.x;
        newLeafTrans.y = y2;
        newLeafTrans.z = z2;
        al::setTrans(leafModel, newLeafTrans);
        al::updatePoseQuat(leafModel, quatf);
        al::tryStartAction(leafModel, "FallDown");
        leafModel->appear();
    }
    if (al::isAlive(trueFormModel) != 0 && al::isActionEnd(trueFormModel)) trueFormModel->kill();
    if (al::isAlive(leafModel) != 0 && al::isActionEnd(leafModel)) leafModel->kill();
    if (!trueFormModel->mFlags.mIsDead || !leafModel->mFlags.mIsDead) return;
    al::setNerve((al::LiveActor*)this, &sKoopaStateDemoBattleEndNrvEnd);
}
