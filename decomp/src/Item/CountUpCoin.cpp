#include "Item/CountUpCoinParts.hpp"

#include "Item/CountUpCoin.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/CountUpCoinNrvAppear.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CountUpCoin::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "Coin", "CountUp");
    al::hideShadow(this);
    al::initNerve(this, &sCountUpCoinNrvAppear, 0);
    makeActorDead();
}

void CountUpCoin::kill()
{
    field<u8>(this, 0x5E) = 0;
    al::startHitReactionGet(this);
    al::LiveActor::kill();
}

void CountUpCoinNrvAppear::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    CountUpCoin* host = (CountUpCoin*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setScaleAll(host, 1.0f);
        vector.x = 0.0f;
        vector.y = 20.0f;
        vector.z = 0.0f;
        al::setVelocity(host, vector);
        if (field<u8>(host, 0x5E) == 0 && field<u8>(host, 0x5D) != 0) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyCoin");
    }
    f32* velocityY = &al::getVelocityPtr(host)->y;
    *velocityY -= 1.5f;
    al::addRotateY(host, 15.0f);
    if (field<u8>(host, 0x5E) != 0 && al::isStep(host, 3) && field<u8>(host, 0x5D) != 0) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyCoin");
    if (!al::isStep(host, 0xF)) return;
    host->kill();
}

void CountUpCoin::appear()
{
    al::LiveActor::appear();
    al::setRotate(this, sead::Vector3f::zero);
    rp::addCoin();
    field<u8>(this, 0x5D) = 1;
    al::setNerve(this, &sCountUpCoinNrvAppear);
}

CountUpCoin::CountUpCoin(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    field<u8>(this, 0x5D) = 0;
    field<u8>(this, 0x5E) = 0;
    mAppearDelay = 0;
}
