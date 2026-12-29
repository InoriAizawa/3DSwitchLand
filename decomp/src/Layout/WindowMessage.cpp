#include "Layout/WindowMessageParts.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CounterCollectCoin.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Layout/WindowMessage.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Message/MessageProject.hpp"
#include "Library/Message/MessageSystemAccess.hpp"
#include "Library/Nerve/KinopioHousePresentMessageNrvMessage.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WindowMessageNrvAppear.hpp"
#include "Library/Nerve/WindowMessageNrvEnd.hpp"
#include "Library/Nerve/WindowMessageNrvPageIn.hpp"
#include "Library/Nerve/WindowMessageNrvPageOut.hpp"
#include "Library/Nerve/WindowMessageNrvStartPuppet.hpp"
#include "Library/Nerve/WindowMessageNrvWait.hpp"
#include "Library/Rail/RailRiderNearest.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Message/MessageTag.hpp"
#include "Raw.hpp"
#include "Save/GameDataFlag.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void WindowMessage::kill()
{
    al::SimpleLayoutAppearWaitEnd* guideAButton = mGuideAButton;
    guideAButton->kill();
    al::WipeSimple* wipeDark = mWipeDark;
    wipeDark->kill();
    al::LayoutActor::kill();
}

void WindowMessage::startMessage(const char* category, const char* label, bool isWaitPuppet)
{
    appear();
    al::startPaneGroupAnim(this, "Window", "Appear", 0);
    al::startPaneGroupAnim(this, "Mii", "Hide", 0);
    al::MessageHolder* messageHolder = rp::getSystemMessage(category);
    mMessageHolder = messageHolder;
    mLabel = label;
    const char16* text = messageHolder->getText(label);
    mText = text;
    rp::setPaneStringWithTag(this, "TxtMessage", text);
    if (isWaitPuppet) return;
    al::setNerve((al::LiveActor*)this, &sWindowMessageNrvAppear);
}

void WindowMessage::appear()
{
    al::LayoutActor::appear();
    mIsShowMii = false;
    mPuppet = NULL;
    al::SimpleLayoutAppearWaitEnd* guideAButton = mGuideAButton;
    guideAButton->appear();
    mWipeDark->startClose(-1);
    al::setNerve((al::LiveActor*)this, &sWindowMessageNrvStartPuppet);
}

WindowMessage::WindowMessage(const char* name, al::LayoutInitInfo* info)
    : al::LayoutActor(name)
{
    mGuideAButton = NULL;
    mWipeDark = NULL;
    mPuppet = NULL;
    mMessageHolder = NULL;
    mLabel = NULL;
    mText = NULL;
    mIsShowMii = false;
    initNerve(&sWindowMessageNrvStartPuppet, 0);
    al::initLayoutActor(this, *info, "WindowMessage", NULL);
    mGuideAButton = new al::SimpleLayoutAppearWaitEnd("A\203\173\203\136\203\223\203\113\203\103\203\150" /* Aボタンガイド */, "GuideAButton", *info, NULL);
    mWipeDark = new al::WipeSimple("\203\217\203\103\203\166\203\137\201\133\203\116" /* ワイプダーク */, "WipeDark", *info, "Message");
    al::createPaneGroup(this, "Mii", 1);
    al::createPaneGroup(this, "Window", 1);
}

u16* al::findNextPage(u16* string)
{
    s32 tag[1];
    u16* cursor = string;
    if (*string != 0) {
        for (;;) {
            u16 character = *cursor;
            cursor = &cursor[1];
            if (character == 0xE || character == 0xF) {
                field<s32>(tag, 0x0) = (s32)cursor;
                cursor = &cursor[((al::MessageTag*)tag)->getSize()];
                u16 groupId = field<u16>(field<s32>(tag, 0x0), 0x0);
                const char* groupName = al::getMessageSystem()->mProject->getTagGroupName(groupId);
                if (groupName && al::isEqualString("System", groupName)) {
                    s32 tagData = field<s32>(tag, 0x0);
                    u16 tagGroupId = field<u16>(tagData, 0x0);
                    u16 tagId = field<u16>(tagData, 0x2);
                    const char* tagLabel = al::getMessageSystem()->mProject->getTagName(tagGroupId, tagId);
                    if (tagLabel && al::isEqualString("PageBreak", tagLabel)) break;
                }
            }
            if (*cursor == 0) return NULL;
        }
        if (*cursor == 0xA) cursor = &cursor[1];
        return cursor;
    }
    return NULL;
}

void WindowMessageNrvEnd::execute(al::NerveKeeper* a1)
{
    WindowMessage* host = (WindowMessage*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "Window", "End", 0);
        if (host->mIsShowMii) al::startPaneGroupAnim(host, "Mii", "End", 0);
        host->mGuideAButton->end();
        host->mWipeDark->startOpen(-1);
    }
    if (!al::isPaneGroupAnimEnd(host, "Window", 0)) return;
    if (host->mPuppet) rp::endPuppet(&host->mPuppet);
    host->kill();
}

void WindowMessageNrvWait::execute(al::NerveKeeper* a1)
{
    WindowMessage* host = (WindowMessage*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "Window", "Wait", 0);
        if (host->mIsShowMii) al::startPaneGroupAnim(host, "Mii", "Wait", 0);
    }
    if (!rp::isPadTriggerDecide(0)) return;
    u16* p = al::findNextPage((u16*)host->mText);
    host->mText = (const char16*)p;
    if (!p) {
        al::setNerve((al::LiveActor*)host, &sWindowMessageNrvEnd);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sWindowMessageNrvPageOut);
}

void WindowMessageNrvAppear::execute(al::NerveKeeper* a1)
{
    WindowMessage* host = (WindowMessage*)a1->mHost;
    if (al::isFirstStep(host) && !host->mIsShowMii) al::startPaneGroupAnim(host, "Mii", "Hide", 0);
    if (!al::isPaneGroupAnimEnd(host, "Window", 0)) return;
    al::setNerve((al::LiveActor*)host, &sWindowMessageNrvWait);
}

void WindowMessageNrvPageIn::execute(al::NerveKeeper* a1)
{
    WindowMessage* host = (WindowMessage*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "Window", "PageIn", 0);
        rp::setPaneStringWithTag(host, "TxtMessage", host->mText);
    }
    if (!al::isPaneGroupAnimEnd(host, "Window", 0)) return;
    al::setNerve((al::LiveActor*)host, &sWindowMessageNrvWait);
}

void WindowMessageNrvPageOut::execute(al::NerveKeeper* a1)
{
    WindowMessage* host = (WindowMessage*)a1->mHost;
    if (al::isFirstStep(host)) al::startPaneGroupAnim(host, "Window", "PageOut", 0);
    if (!al::isPaneGroupAnimEnd(host, "Window", 0)) return;
    al::setNerve((al::LiveActor*)host, &sWindowMessageNrvPageIn);
}

void WindowMessageNrvStartPuppet::execute(al::NerveKeeper* a1)
{
    WindowMessage* host = (WindowMessage*)a1->mHost;
    if (!rp::tryStartPuppet(&host->mPuppet)) return;
    al::setNerve((al::LiveActor*)host, &sWindowMessageNrvAppear);
}
