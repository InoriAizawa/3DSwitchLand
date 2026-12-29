#include "Item/ItemStockDirectorStock.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/TeresaParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Item/StockItem.hpp"
#include "Layout/ButtonItemStock.hpp"
#include "Layout/SpotlightParts.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/PaneLocalTrans.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ItemStockDirectorNrvStock.hpp"
#include "Library/Nerve/ItemStockDirectorNrvStockIntroduce.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nw/Pane.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerBoomerangCheck.hpp"
#include "Player/PlayerFireCheck.hpp"
#include "Player/PlayerProperty.hpp"
#include "Raw.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/GetPlayerActor.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void sead::assignString(sead::FixedSafeString<64>* string, const char* text)
{
    string->copy(text);
}

void WipeHolder::tryCloseFadeWhite(s32 step)
{
    if (mFadeSoftReset->isActive() || isAnyActive()) return;
    mFadeWhite->tryStartClose(step);
}

f32 al::calcNerveEaseInRate(al::IUseNerve* user, s32 stepNum)
{
    return al::easeIn(al::calcNerveRate(user, stepNum));
}

f32 al::easeIn(f32 rate)
{
    return (1.5f + rate * -0.5f) * rate * rate;
}

sead::Vector3f* rp::getPlayerUp()
{
    return &((PlayerActor*)getPlayerActor())->getProperty()->mUpVec;
}

bool rp::isPlayerBoomerang()
{
    s32 isBoomerang;
    if (rp::getPlayerFigure() == 4) {
        isBoomerang = 1;
    } else {
        isBoomerang = 0;
    }
    return isBoomerang;
}

bool rp::isPlayerFire()
{
    s32 isFire;
    if (rp::getPlayerFigure() == 2) {
        isFire = 1;
    } else {
        isFire = 0;
    }
    return isFire;
}

void ItemStockDirector::startStock(s32 item, const sead::Vector3f& trans, bool isPopUp)
{
    sead::Vector2f zero2;
    al::IUseAudioKeeper* audioUser = (al::IUseAudioKeeper*)(void*)mButton;
    if (audioUser) audioUser = (al::IUseAudioKeeper*)((u8*)audioUser + 0x4);
    al::startSeByName(audioUser, "SeSyItemStockGot");
    rp::setPlaySessionStockItem((StockItem)item);
    mButton->startGetWait();
    zero2 = *&sead::Vector2f::zero;
    al::calcLayoutPosFromWorldPos(&zero2, trans);
    copy<2>(&mStockTrans, &zero2);
    mStockTrans.z = 0.0f;
    al::IUseEffectKeeper* effectUser = (al::IUseEffectKeeper*)(void*)mButton;
    if (effectUser) effectUser = (al::IUseEffectKeeper*)((u8*)effectUser + 0x8);
    al::emitEffect(effectUser, "Blur", NULL);
    if (!isPopUp) {
        al::setNerve((al::LiveActor*)this, &sItemStockDirectorNrvStock);
        return;
    }
    al::setNerve((al::LiveActor*)this, &sItemStockDirectorNrvStockIntroduce);
}

void al::setPaneLocalTrans(al::LayoutActor* actor, const sead::SafeString& paneName, const sead::Vector2f& trans)
{
    nw::lyt::Pane* pane = al::getPane(actor, paneName);
    f32 y = trans.y;
    pane->mTranslate.x = trans.x;
    pane->mTranslate.y = y;
    pane->mTranslate.z = 0.0f;
    pane->mFlags &= 0xCF;
}
