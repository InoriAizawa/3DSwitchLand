#include "Item/CoinGenerator.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/CoinRailGenerator.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/CoinGeneratorNrvGenerate.hpp"
#include "Library/Nerve/CoinGeneratorNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CoinGenerator::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::initNerve(this, &sCoinGeneratorNrvWait, 0);
    al::tryGetArg0(&mCoinNum, info);
    al::trySyncStageSwitchAppear(this);
    rp::initItemPopCoin(this, info, mCoinNum);
}

void CoinGenerator::appear()
{
    sead::Vector3f upDir;
    al::LiveActor::appear();
    sead::Vector3f* vector3f = &al::getGravity(this);
    f32 x9 = -vector3f->y;
    f32 x10 = -vector3f->z;
    upDir.x = -vector3f->x;
    upDir.y = x9;
    upDir.z = x10;
    sead::Vector3f* trans = &al::getTrans(this);
    rp::appearPopCoinsRandom(this, *trans, upDir, mCoinNum, 0.2f, false);
    al::setNerve(this, &sCoinGeneratorNrvGenerate);
}

CoinGenerator::CoinGenerator(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mCoinNum = 0;
}

void CoinRailGenerator::generateByStageSwitch()
{
    al::invalidateClipping(this);
    al::moveTransLocalAxis(this, 1, 70.0f);
    al::emitEffect(&((al::IUseEffectKeeper&)*this), "CoinRailGenerator", NULL);
    makeActorAppeared();
}

void CoinGeneratorNrvGenerate::execute(al::NerveKeeper* a1)
{
    CoinGenerator* host = (CoinGenerator*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    host->kill();
}

void CoinGeneratorNrvWait::execute(al::NerveKeeper* a1)
{

}
