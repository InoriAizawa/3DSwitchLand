#include "Library/Nerve/KinopioHousePresentMessageNrvMessage.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/CounterCollectCoin.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Layout/PaneMiiPicture.hpp"
#include "Layout/WindowMessage.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Nerve/KinopioHousePresentMessageNrvEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WindowMessageNrvAppear.hpp"
#include "Library/Rail/RailRiderNearest.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Save/PlaySessionBonus.hpp"
#include "Scene/KinopioHousePresentMessage.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/SceneUtil.hpp"
#include "Types.hpp"

void WindowMessage::startMessageWithMii(const char* category, const char* label, cfl::StoreData* mii, s32 color, bool isWaitPuppet)
{
    appear();
    mIsShowMii = true;
    rp::setPaneMiiPicture(this, "PicMii", "ShaMii", mii, color);
    al::startPaneGroupAnim(this, "Window", "Appear", 0);
    al::startPaneGroupAnim(this, "Mii", "Appear", 0);
    al::MessageHolder* messageHolder = rp::getSystemMessage(category);
    mMessageHolder = messageHolder;
    mLabel = label;
    const char16* text = messageHolder->getText(label);
    mText = text;
    rp::setPaneStringWithTag(this, "TxtMessage", text);
    if (isWaitPuppet) return;
    al::setNerve((al::LiveActor*)this, &sWindowMessageNrvAppear);
}

void WindowMessage::startTextWithMii(const char16* text, cfl::StoreData* mii, s32 color, bool isWaitPuppet)
{
    appear();
    mIsShowMii = true;
    rp::setPaneMiiPicture(this, "PicMii", "ShaMii", mii, color);
    al::startPaneGroupAnim(this, "Window", "Appear", 0);
    al::startPaneGroupAnim(this, "Mii", "Appear", 0);
    mText = text;
    rp::setPaneStringWithTag(this, "TxtMessage", text);
    if (isWaitPuppet) return;
    al::setNerve((al::LiveActor*)this, &sWindowMessageNrvAppear);
}

void rp::startMessageWindowWithMii(const char* category, const char* label, cfl::StoreData* mii, s32 color, bool isWaitPuppet)
{
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    commonLayoutHolder->mMessageWindow->startMessageWithMii(category, label, mii, color, isWaitPuppet);
}

void rp::startTextWindowWithMii(const char16* text, cfl::StoreData* mii, s32 color, bool isWaitPuppet)
{
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    commonLayoutHolder->mMessageWindow->startTextWithMii(text, mii, color, isWaitPuppet);
}

void KinopioHousePresentMessageNrvMessage::execute(al::NerveKeeper* a1)
{
    KinopioHousePresentMessage* host = (KinopioHousePresentMessage*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        KinopioHousePresentData* kinopioHousePresentData = rp::getKinopioHousePresent();
        cfl::StoreData* storeData = kinopioHousePresentData->mMii;
        const char16* text = host->mText;
        if (!text) {
            rp::startMessageWindowWithMii("KinopioHouse", "KinopioHouse_PresentMax", storeData, (s32)(s32)0xFF00FF00, false);
        } else {
            rp::startTextWindowWithMii(text, storeData, (s32)(s32)0xFF00FF00, false);
        }
        rp::startPuppetAction(host->mPuppet, "Wait");
        rp::invalidateGuideView3D();
    }
    if (rp::isMessageWindowAlive()) return;
    rp::endPuppet(&host->mPuppet);
    rp::validateGuideView3D();
    al::setNerve((al::LiveActor*)host, &sKinopioHousePresentMessageNrvEnd);
}
