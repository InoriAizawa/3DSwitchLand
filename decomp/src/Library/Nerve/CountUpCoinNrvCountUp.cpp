#include "Library/Nerve/CountUpCoinNrvCountUp.hpp"

#include "Item/CountUpCoin.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void CountUpCoinNrvCountUp::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    CountUpCoin* host = (CountUpCoin*)a1->mHost;
    if (al::isFirstStep(host)) {
        vector.x = 0.0f;
        vector.y = 30.0f;
        vector.z = 0.0f;
        al::setVelocity(host, vector);
        if (field<u8>(host, 0x5E) == 0 && field<u8>(host, 0x5D) != 0) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyCoin");
    }
    f32* velocityY = &al::getVelocityPtr(host)->y;
    *velocityY -= 3.5f;
    al::addRotateY(host, 15.0f);
    if (field<u8>(host, 0x5E) != 0 && al::isStep(host, 3) && field<u8>(host, 0x5D) != 0) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyCoin");
    if (!al::isStep(host, 0xA)) return;
    host->kill();
}
