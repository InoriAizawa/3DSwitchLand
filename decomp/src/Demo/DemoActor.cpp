#include "Demo/DemoActor.hpp"

#include "Demo/DemoSceneObj.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Nerve/DemoActorNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementStringArg.hpp"
#include "Library/Resource/FileLoaderIsExist.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void DemoActor::init(const al::ActorInitInfo& info)
{
    const char* modelName;
    const char* suffixName;
    s32 colorFrame;
    s32 patternFrame;
    modelName = NULL;
    if (al::tryGetStringArg(&modelName, info, "ModelName")) {
        sead::FormatFixedSafeString<64> archivePath("ObjectData/%s.szs", modelName);
        if ((al::isExistFile(archivePath.cstr()) ^ 1) == 0) {
            suffixName = NULL;
            al::tryGetStringArg(&suffixName, info, "SuffixName");
            al::initActorWithArchiveName(this, info, modelName, suffixName);
            al::updatePoseMtx(this, &this->DemoSceneObj::mBaseMtx);
            al::invalidateClipping(this);
            al::initNerve(this, &sDemoActorNrvWait, 0);
            colorFrame = -1;
            if (al::tryGetArg0(&colorFrame, info) && al::tryStartMclAnimIfExist(this, "Color")) al::setMclAnimFrameAndStop(this, (f32)colorFrame);
            patternFrame = -1;
            if (!al::tryGetArg1(&patternFrame, info) || !al::tryStartMtpAnimIfExist(this, "Pattern")) goto L5C;
            al::setMtpAnimFrameAndStop(this, (f32)patternFrame);
            goto L5C;
        }
    }
    al::initActorPoseTRSV(this);
L5C:;
    makeActorDead();
}

DemoActor::DemoActor(const sead::SafeString& name)
    : al::MapObjActor(name)
{

}

void al::setMtpAnimFrameAndStop(al::LiveActor* actor, f32 frame)
{
    actor->mModelKeeper->mModelCtr->mMtpAnim->setFrame(frame);
    actor->mModelKeeper->mModelCtr->mMtpAnim->setFrameRate(0.0f);
}

void DemoActorNrvWait::execute(al::NerveKeeper* a1)
{

}
