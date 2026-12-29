#include "Item/CoinRedStarter.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/CoinRed.hpp"
#include "Item/CoinRedStarterItemKind.hpp"
#include "Item/CoinRedStarter_60.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CourseSelectLayoutUpdate.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/CoinRedStarterNrvFail.hpp"
#include "Library/Nerve/CoinRedStarterNrvGet.hpp"
#include "Library/Nerve/CoinRedStarterNrvSuccess.hpp"
#include "Library/Nerve/CoinRedStarterNrvTimer.hpp"
#include "Library/Nerve/CoinRedStarterNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

extern s32 data_003BD614;
extern s32 data_003BD618;
extern s32 data_003BD61C;

bool CoinRedStarter::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Matrix34f invMtx;
    sead::Vector3f localPos;
    if (al::isSensorPlayer(other) && rp::isMsgItemGet(msg) && al::isNerve(this, &sCoinRedStarterNrvWait)) {
        f32 radius = al::getSensorRadius(this, "Body");
        sead::Vector3f* velocity = &al::getVelocity(other->mParentActor);
        f32 x10 = velocity->x;
        f32 y = velocity->y;
        f32 z = velocity->z;
        if (!(__builtin_sqrtf(x10 * x10 + y * y + z * z) > radius)) {
            invertMatrix(&invMtx, getBaseMtx());
            f32 x15 = other->mPosition.x;
            f32 y2 = other->mPosition.y;
            localPos.z = other->mPosition.z;
            localPos.x = x15;
            localPos.y = y2;
            transformVector(&localPos, &invMtx, &localPos);
            f32 distance = localPos.z;
            if (!(distance > 0.0f)) distance = -distance;
            if (distance >= 20.0f) return false;
        } else if (!rp::isSensorPassThroughRing(this, other)) {
            return false;
        }
        al::startHitReactionGet(this);
        al::setNerve(this, &sCoinRedStarterNrvGet);
        return true;
    }
    return false;
}

void CoinRedStarterNrvGet::execute(al::NerveKeeper* a1)
{
    CoinRedStarter* host = (CoinRedStarter*)a1->mHost;
    bool v = al::isFirstStep(host);
    if (!v) {
        bool v3 = al::isActionEnd(host);
        if (v3) {
            bool v7 = al::isHideShadowKeeper(host);
            if (!v7) al::hideShadowKeeper(host);
            al::setNerve(host, &sCoinRedStarterNrvTimer);
            return;
        }
        if (host->mTimer < 0x5A) {
            al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeSyLvCoinTimerFast", 2);
        } else {
            al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeSyLvCoinTimerNormal", 2);
        }
        host->mTimer--;
        return;
    }
    al::tryStartAction(host, "Disappear");
    host->mGotCoinNum = 0;
    al::invalidateClipping(host);
    al::invalidateHitSensors(host);
    host->mTimer = 0x12C;
    CoinRed** coinCursor = host->mCoins.ptrs();
    CoinRed** coinEnd = &coinCursor[host->mCoins.mPtrNum];
    s32 v18 = data_003BD618;
    s32 v19 = data_003BD61C;
    s32 v20 = data_003BD614;
    while (coinCursor != coinEnd) {
        s32 v21 = (s32)((u8*)*coinCursor + (v19 >> 1));
        ((void (*)(s32, s32))((v19 & 1) == 0 ? v18 : field<s32>(field<s32>(v21, 0x0), v18)))(v21, v20);
        coinCursor = &coinCursor[1];
    }
}

void CoinRedStarter::init(const al::ActorInitInfo& info)
{
    s32 itemArg;
    CoinRed* coin;
    al::initActor(this, info);
    al::initNerve(this, &sCoinRedStarterNrvWait, 0);
    s32 coinNum = al::calcLinkChildNum(info);
    if (coinNum == 5) {
        ((sead::PtrArrayImpl*)&mCoins)->setBuffer(coinNum, operator new[](0x14));
        s32 i = 0;
        do {
            coin = new CoinRed(&((CoinRedStarter_60&)*this));
            al::initLinksActor((al::LiveActor*)coin, info, i);
            mCoins.pushBack(coin);
            i++;
        } while (i < coinNum);
    }
    if (!rp::tryInitRingShadowByArg(this, info, &mShadowMtx, 0)) {
        rp::tryInitShadowLengthByArg(this, info, &mShadowSize, 2);
    } else {
        rp::tryInitShadowLengthRateByArg(this, info, &mShadowSize, 2);
    }
    itemArg = -1;
    al::tryGetArg1(&itemArg, info);
    s32 itemArg2 = itemArg;
    if (itemArg2 == -1) {
        mItemKind = cCoinRedStarterItemKind_SuperLeaf;
    } else if (itemArg2 == 1 || itemArg2 == 2) {
        mItemKind = (CoinRedStarterItemKind)itemArg2;
    }
    rp::initItemKinokoSuper(this, info);
    rp::initItemOneUp(this, info, 1);
    CoinRedStarterItemKind itemKind = mItemKind;
    if (itemKind == cCoinRedStarterItemKind_SuperLeaf) {
        rp::initItemSuperLeaf(this, info);
    } else if (itemKind == cCoinRedStarterItemKind_FireFlower) {
        rp::initItemFireFlower(this, info);
    } else if (itemKind == cCoinRedStarterItemKind_BoomerangFlower) {
        rp::initItemBoomerangFlower(this, info);
    }
    makeActorAppeared();
}

CoinRedStarter::CoinRedStarter(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mCoins.mPtrNum = 0;
    mCoins.mPtrNumMax = 0;
    mCoins.ptrs() = NULL;
    mItemKind = cCoinRedStarterItemKind_SuperLeaf;
    nn::math::MTX34Copy(&mShadowMtx, &sIdentityMatrix34);
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mShadowSize.x = sead::Vector3f::zero.x;
    mShadowSize.y = y;
    mShadowSize.z = z;
    mTimer = 0x12C;
    mGotCoinNum = 0;
}

bool al::isHideShadowKeeper(al::LiveActor* actor)
{
    return actor->mShadowKeeper->mIsHidden;
}

void CoinRedStarterNrvWait::execute(al::NerveKeeper* a1)
{

}

void CoinRedStarterNrvFail::execute(al::NerveKeeper* a1)
{
    CoinRedStarter* host = (CoinRedStarter*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    host->kill();
}

void CoinRedStarterNrvSuccess::execute(al::NerveKeeper* a1)
{
    CoinRedStarter* host = (CoinRedStarter*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    host->kill();
}

void CoinRedStarterNrvTimer::execute(al::NerveKeeper* a1)
{
    CoinRedStarter* host = (CoinRedStarter*)a1->mHost;
    if (al::isFirstStep(host) && !host->mFlags.mIsHideModel) al::hideModel(host);
    if (host->mTimer < 0x5A) {
        al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeSyLvCoinTimerFast", 2);
    } else {
        al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeSyLvCoinTimerNormal", 2);
    }
    host->mTimer--;
}
