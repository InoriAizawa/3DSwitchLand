#include "Library/Nerve/SlideMapPartsNrvMove.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/PaneTextBuffer.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SoundEmitObjNrvWait.hpp"
#include "Library/Nerve/SpikeStickNrvWaitOnSwitchA.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Sound/SeHoldWithParam.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/SlideMapParts.hpp"
#include "MapObj/SoundEmitObj.hpp"
#include "MapObj/SpikeStick.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void SpikeStick::startByStageSwitch()
{
    if (!al::isNerve(this, &sSpikeStickNrvWaitOnSwitchA)) return;
    al::validateHitSensors(this);
    al::startNerveAction(this, "WaitBack");
}

void SoundEmitObj::appearByStageSwitch()
{
    makeActorAppeared();
    if (!mIsPlayOnce) {
        al::startSeByAction(&((al::IUseAudioKeeper&)*this), "Appear");
    } else if (unk91 == 0) {
        al::startSeByAction(&((al::IUseAudioKeeper&)*this), "Appear");
        unk91 = 1;
    }
    al::setNerve(this, &sSoundEmitObjNrvWait);
}

void SlideMapPartsNrvMove::execute(al::NerveKeeper* a1)
{
    SlideMapParts* host = (SlideMapParts*)a1->mHost;
    s32 moveStep = host->unk7C.unk0;
    if (moveStep < 0) {
        f32 speed = host->mSpeed;
        if (speed < 1.0f) {
            moveStep = 0;
        } else {
            f32 x = host->mMoveDistance / speed;
            if (!(0.0f < x)) x = -x;
            moveStep = toInt(x);
        }
    }
    f32 rate = al::calcNerveRate(host, moveStep);
    if (host->unk84 == 0) rate = 1.0f - rate;
    sead::Quatf* quatf = &al::getQuat(host);
    al::setTransOffsetLocalDir(host, *quatf, host->mStartTrans, host->mMoveAxis, host->mMoveDistance * rate);
    s32 moveStep2 = host->unk7C.unk0;
    if (moveStep2 < 0) {
        f32 speed2 = host->mSpeed;
        if (speed2 < 1.0f) {
            moveStep2 = 0;
        } else {
            f32 x14 = host->mMoveDistance / speed2;
            if (!(0.0f < x14)) x14 = -x14;
            moveStep2 = toInt(x14);
        }
    }
    bool v8 = al::isGreaterEqualStep(host, moveStep2);
    if (!v8) return;
    host->unk84 = host->unk84 == 0 ? 1 : 0;
    al::startNerveAction(host, "Wait");
}

void SoundEmitObjNrvWait::execute(al::NerveKeeper* a1)
{
    al::tryHoldSeWithParam(&((al::IUseAudioKeeper&)*((SoundEmitObj*)a1->mHost)), "Wait", 2);
}

const char* SlideMapPartsNrvMove::vf08()
{
    return "Move";
}
