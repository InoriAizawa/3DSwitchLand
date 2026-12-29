#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Enemy/GessoUpdateVelocity.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/DokanNrvAppear.hpp"
#include "Library/Nerve/DokanNrvDisappear.hpp"
#include "Library/Nerve/DokanNrvOut.hpp"
#include "Library/Nerve/DokanNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/Dokan.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetItemGetInvalidate.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void Dokan::exeMoveToExit()
{
    sead::Quatf exitQuat;
    sead::Vector3f exitTrans;
    bool isFirst = al::isFirstStep(this);
    if (isFirst) {
        Dokan* exitDokan = mExitDokan;
        if (!exitDokan->mIsSide) {
            al::calcTransLocalOffsetY(&exitTrans, exitDokan, 150.0f);
        } else {
            al::calcTransOffsetFront(&exitTrans, exitDokan, 200.0f);
        }
        sead::Quatf* dokanQuat = &al::getQuat(mExitDokan);
        f32 x17 = dokanQuat->x;
        f32 y = dokanQuat->y;
        f32 z = dokanQuat->z;
        exitQuat.w = dokanQuat->w;
        exitQuat.x = x17;
        exitQuat.y = y;
        exitQuat.z = z;
        rp::setPuppetTrans(mPuppet, exitTrans);
        rp::setPuppetQuat(mPuppet, exitQuat);
        rp::invalidatePuppetItemGet(mPuppet);
        rp::startPuppetAction(mPuppet, sead::SafeString(mExitDokan->mIsSide ? "DokanPlayerOutSide" : "DokanPlayerOut"));
        Dokan* exitDokan2 = mExitDokan;
        exitDokan2->mIsPlayerComingOut = true;
        if (exitDokan2->mFlags.mIsDead || al::isNerve(exitDokan2, &sDokanNrvDisappear)) {
            al::setNerve(exitDokan2, &sDokanNrvAppear);
            al::onDrawClipping(exitDokan2);
            exitDokan2->appear();
        }
        al::CameraTicket* exitCamera = mExitDokan->mExitCamera;
        if (!exitCamera) {
            al::requestCameraReset();
        } else {
            al::startCamera(exitCamera);
        }
    }
    Dokan* exitDokan3 = mExitDokan;
    if (exitDokan3->mFlags.mIsDead || !al::isNerve(exitDokan3, &sDokanNrvWait)) return;
    al::setNerve(this, &sDokanNrvOut);
}
