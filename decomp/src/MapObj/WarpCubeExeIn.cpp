#include "MapObj/WarpCubeExeIn.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/WarpCubeNrvWait.hpp"
#include "Library/Nerve/WarpCubeNrvWarp.hpp"
#include "Library/Sead/ProjectionScreenPos.hpp"
#include "MapObj/WarpCube.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetDamageFloor.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void WarpCube::exeIn()
{
    sead::Quatf bindQuat;
    sead::Vector3f bindTrans;
    if (!mPuppet) {
        if (!mIsOpen) {
            al::tryStartAction(this, "CloseWait");
            al::hideModel(this);
        }
        al::setNerve(this, &sWarpCubeNrvWait);
    } else {
        if (al::isFirstStep(this)) {
            rp::stopTimeLimitCounter();
            rp::breakPlayerBoomerang();
            rp::hidePuppetModel(mPuppet);
            rp::setPuppetVelocity(mPuppet, sead::Vector3f::zero);
            sead::Vector3f* puppetTrans = &rp::getPuppetTrans(mPuppet);
            mPuppetTrans.x = puppetTrans->x;
            mPuppetTrans.y = puppetTrans->y;
            mPuppetTrans.z = puppetTrans->z;
            rp::calcPuppetQuat(&mPuppetQuat, mPuppet);
            al::tryStartAction(this, "In");
            WarpCube* destCube = mDestCube;
            if (!destCube->mIsOpen) {
                al::tryStartAction(destCube, "Appear");
                al::showModel(mDestCube);
            } else {
                al::tryStartAction(destCube, "OpenPreOut");
            }
            rp::startPuppetAction(mPuppet, sead::SafeString("Wait"));
            if (mIsOnce) mIsOpen = false;
        }
        f32 moveRate = al::calcNerveRate(this, 0xF);
        f32 rotateRate = al::calcNerveRate(this, 0xF);
        al::lerpVec(&bindTrans, mPuppetTrans, al::getTrans(this), moveRate);
        al::rotateQuatYDirDegree(&bindQuat, mPuppetQuat, rotateRate * 720.0f);
        rp::setPuppetTrans(mPuppet, bindTrans);
        rp::setPuppetQuat(mPuppet, bindQuat);
        if (al::isActionEnd(this)) {
            al::CameraTicket* camera = mDestCube->mCamera;
            if (!camera || al::getCameraInterpoleFrame(camera) <= 0) al::stopScene(3);
            al::setNerve(this, &sWarpCubeNrvWarp);
        }
    }
}
