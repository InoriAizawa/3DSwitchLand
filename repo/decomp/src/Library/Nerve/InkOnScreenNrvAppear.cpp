#include "Library/Nerve/InkOnScreenNrvAppear.hpp"

#include "Camera/CameraShaker.hpp"
#include "Layout/InkOnScreen.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Scene/SceneUpdate.hpp"

void rp::startCameraShakeWeak()
{
    rp::getCameraShaker()->startWeak();
}

const char* InkOnScreenNrvAppear::vf08()
{
    return "Appear";
}

void InkOnScreenNrvAppear::execute(al::NerveKeeper* a1)
{
    InkOnScreen* host = (InkOnScreen*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyInkAttached");
        rp::startCameraShakeWeak();
    }
    if (!al::isGreaterStep(host, 0)) return;
    al::startNerveAction(host, "Wait");
}
