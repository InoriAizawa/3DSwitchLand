#include "Item/CoinRedStarterGetCoin.hpp"

#include "Enemy/GamaguchiKun.hpp"
#include "Item/CoinRed.hpp"
#include "Item/CoinRedStarter.hpp"
#include "Item/CoinRedStarterItemKind.hpp"
#include "Item/IUseItemPose.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUp.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/CoinRedStarterNrvFail.hpp"
#include "Library/Nerve/CoinRedStarterNrvSuccess.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeStop.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFigureSuperOrMini.hpp"
#include "Player/PlayerPowerUpCheck.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void CoinRedStarter::appearItem(IUseItemPose* coin)
{
    if (!rp::isPlayerFigureSuperOrMini()) {
        if (rp::isPlayerPowerUp()) {
            sead::Quatf* quatf = &coin->getItemQuat();
            rp::appearOneUpPopUpForward(this, coin->getItemTrans(), *quatf);
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyItemAppearLight");
        }
    } else {
        CoinRedStarterItemKind itemKind = mItemKind;
        if (itemKind == cCoinRedStarterItemKind_SuperLeaf) {
            sead::Quatf* quatf2 = &coin->getItemQuat();
            rp::appearItemSuperLeafPopUp(this, coin->getItemTrans(), *quatf2);
        } else if (itemKind == cCoinRedStarterItemKind_FireFlower) {
            sead::Quatf* quatf3 = &coin->getItemQuat();
            rp::appearItemFireFlowerPopUp(this, coin->getItemTrans(), *quatf3);
        } else if (itemKind == cCoinRedStarterItemKind_BoomerangFlower) {
            sead::Quatf* quatf4 = &coin->getItemQuat();
            rp::appearItemBoomerangFlowerPopUp(this, coin->getItemTrans(), *quatf4);
        }
        al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyItemAppearLight");
    }
}

void CoinRedStarter::onCoinGot(IUseItemPose* coin)
{
    CoinRed** coinCursor = mCoins.ptrs();
    for (;;) {
        if (coinCursor == &mCoins.ptrs()[mCoins.mPtrNum]) {
            appearItem(coin);
            al::setNerve(this, &sCoinRedStarterNrvSuccess);
            al::startHitReaction(this, "\220\254\214\367" /* 成功 */);
            al::Se* completeSe = al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyRedCoinStarterComplete");
            al::setSeParam(completeSe, 0, (s16)mGotCoinNum);
            return;
        }
        CoinRed* coin_ = *coinCursor;
        if (!coin_->isGot()) break;
        coinCursor = &coinCursor[1];
    }
    al::stopSeByName(&((al::IUseAudioKeeper&)*this), "SeSyRedCoin", 0);
    al::Se* coinSe = al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyRedCoin");
    al::setSeParam(coinSe, 0, (s16)mGotCoinNum);
    mGotCoinNum++;
}

void CoinRedStarter::onCoinTimeUp()
{
    CoinRed** p = mCoins.ptrs();
    for (;;) {
        if (p == &mCoins.ptrs()[mCoins.mPtrNum]) return;
        CoinRed* p2 = *p;
        if (p2->isTimeUp()) break;
        p = &p[1];
    }
    al::setNerve(this, &sCoinRedStarterNrvFail);
    al::startHitReaction(this, "\216\270\224\163" /* 失敗 */);
}
