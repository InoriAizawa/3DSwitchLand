#include "Boss/KoopaSequence.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaCameras.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaParts2.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Joint/JointLookAtAppend.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KoopaSwitchNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "MapObj/KoopaSwitchParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"

void KoopaSequence::kill()
{
    mIsDead = true;
}

KoopaSequence::KoopaSequence(const char* name, Koopa* koopa)
{
    mKoopa = koopa;
}

void Koopa::updateBattleCamera()
{
    bool v = rp::isPlayerInAreaGroup(mAreaGroup);
    al::CameraTicket* battleCamera = mCameras->mBattleCamera;
    if (!v) {
        if (battleCamera && al::isActiveCamera(battleCamera)) al::endCamera(battleCamera);
    } else if (battleCamera && !al::isActiveCamera(battleCamera)) {
        al::startCamera(battleCamera);
    }
}

bool Koopa::endBattleCamera()
{
    al::CameraTicket* battleCamera = mCameras->mBattleCamera;
    if (!battleCamera || !al::isActiveCamera(battleCamera)) return false;
    al::endCamera(battleCamera);
    return true;
}

bool Koopa::isSwitchPressed()
{
    return mParts->mSwitch->isPressed();
}

void Koopa::setLookAtPlayer(bool isLookAt)
{
    sead::Vector3f lookAtPos;
    if (!isLookAt) {
        mParts->mEyeController->mIsValid = false;
        return;
    }
    lookAtPos = *&sead::Vector3f::zero;
    rp::getPlayerLookAtPos(&lookAtPos);
    mParts->mEyeController->setTargetPos(lookAtPos);
}

bool Koopa::canLookAtPlayer()
{
    sead::Vector3f frontDir;
    al::calcFrontDir(&frontDir, this);
    bool canLook = al::isFaceToTargetDegreeH(this, rp::getPlayerPos(), frontDir, 90.0f);
    if (canLook) {
        if (!al::isActionPlaying(this, "LandSlowly") && !al::isActionPlaying(this, "Land")) {
            canLook = true;
        } else {
            canLook = false;
        }
    }
    return canLook;
}

void KoopaSequence::appear()
{
    mIsDead = false;
}

bool KoopaSwitch::isPressed()
{
    return al::isNerve(this, &sKoopaSwitchNrvWait) ^ 1;
}
