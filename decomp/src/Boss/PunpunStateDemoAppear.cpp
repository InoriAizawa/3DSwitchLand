#include "Boss/PunpunStateDemoAppear.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/PunpunStateDemoAppearNrvDemo.hpp"
#include "Library/Nerve/PunpunStateDemoAppearNrvWaitPuppet.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

bool PunpunStateDemoAppear::tryPutPlayerOnGround()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f upOffset;
    sead::Vector3f downDir;
    sead::Vector3f arrowStart;
    sead::Vector3f arrow;
    sead::Vector3f hitPos;
    sead::Vector3f vector;
    bool isPutPlayerOnGround = mIsPutPlayerOnGround;
    if (isPutPlayerOnGround) {
        if (rp::isPlayerOnGround()) {
            isPutPlayerOnGround = false;
        } else {
            sead::Vector3f* playerPos = &rp::getPlayerTrans();
            vector.setMul(sead::Vector3f::ey, 100.0f);
            upOffset = vector;
            vector2.setAdd(*playerPos, upOffset);
            arrowStart = vector2;
            f32 downZ = -data_004305DC;
            f32 downY = -flt((s32)data_004305D8);
            downDir.x = -sead::Vector3f::ey.x;
            downDir.y = downY;
            downDir.z = downZ;
            vector3.setMul(downDir, 500.0f);
            arrow = vector3;
            isPutPlayerOnGround = al::getFirstPolyOnArrow(&hitPos, NULL, arrowStart, arrow, NULL, NULL);
            if (isPutPlayerOnGround) {
                rp::setPuppetTrans(mPlayerPuppet, hitPos);
                isPutPlayerOnGround = true;
            }
        }
    }
    return isPutPlayerOnGround;
}

void PunpunStateDemoAppear::appear()
{
    mIsDead = false;
    al::hideModel(mPunpun);
    al::setNerve((al::LiveActor*)this, &sPunpunStateDemoAppearNrvWaitPuppet);
}

void PunpunStateDemoAppearNrvDemo::execute(al::NerveKeeper* a1)
{
    PunpunStateDemoAppear* host = (PunpunStateDemoAppear*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::CameraTicket* camera = host->mCamera;
        if (camera) al::startCamera(camera);
        al::showModel(host->mPunpun);
        al::invalidateShadow(host->mPunpun, "Body");
        al::validateShadow(host->mPunpun, "DemoBody");
        al::LiveActor* boomerang = host->mBoomerang;
        boomerang->appear();
        al::tryStartAction(host->mPunpun, "DemoAppear");
        al::tryStartAction(host->mBoomerang, "DemoAppear");
        al::tryStartAction(al::getShadow(host->mBoomerang, "Body"), "DemoAppear");
    }
    if (!al::isActionEnd(host->mPunpun)) return;
    al::IUseStageSwitch* punpun = (al::IUseStageSwitch*)(void*)host->mPunpun;
    if (punpun) punpun = (al::IUseStageSwitch*)((u8*)punpun + 0xC);
    if (al::isValidStageSwitchA(punpun)) {
        al::IUseStageSwitch* punpun2 = (al::IUseStageSwitch*)(void*)host->mPunpun;
        if (punpun2) punpun2 = (al::IUseStageSwitch*)((u8*)punpun2 + 0xC);
        al::onStageSwitchA(punpun2);
    }
    rp::endPuppet(&host->mPlayerPuppet);
    al::validateShadow(host->mPunpun, "Body");
    host->kill();
}

PunpunStateDemoAppear::PunpunStateDemoAppear(Punpun* punpun, al::ActorInitInfo* info, al::CameraTicket* camera, al::LiveActor* boomerang, bool isPutPlayerOnGround)
{
    mPunpun = punpun;
    mPlayerPuppet = NULL;
    mCamera = camera;
    mBoomerang = boomerang;
    mIsPutPlayerOnGround = isPutPlayerOnGround;
    initNerve(&sPunpunStateDemoAppearNrvDemo, 0);
}

void PunpunStateDemoAppearNrvWaitPuppet::execute(al::NerveKeeper* a1)
{
    PunpunStateDemoAppear* host = (PunpunStateDemoAppear*)a1->mHost;
    if (!rp::tryStartPuppet(&host->mPlayerPuppet)) return;
    host->tryPutPlayerOnGround();
    rp::startPuppetAction(host->mPlayerPuppet, "WaitBattle");
    al::setNerve((al::LiveActor*)host, &sPunpunStateDemoAppearNrvDemo);
}
