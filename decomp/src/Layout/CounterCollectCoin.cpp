#include "Layout/CounterCollectCoin.hpp"

#include "Item/ItemAppear.hpp"
#include "Item/ItemDirectorGet.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterCollectCoinNrvAppear.hpp"
#include "Library/Nerve/CounterCollectCoinNrvStandBy.hpp"
#include "Library/Nerve/CounterCollectCoinNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/GraphicsResource.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Message/MessageTagReplacer.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Raw.hpp"
#include "Save/CollectCoinNum.hpp"
#include "Save/GameDataFileCollectCoin.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CounterCollectCoin::appear()
{
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sCounterCollectCoinNrvAppear);
}

CounterCollectCoin::CounterCollectCoin(const al::LayoutInitInfo& info)
    : al::LayoutActor("\203\122\203\214\203\116\203\147\203\122\203\103\203\223\203\112\203\105\203\223\203\136" /* コレクトコインカウンタ */)
{
    mIsGot = NULL;
    mIsGot = (bool*)operator new[](3);
    s32 v4 = rp::getCollectCoinNum();
    for (s32 i = 0; i < 3; i++) {
        if (i >= v4) {
            mIsGot[i] = false;
        } else {
            mIsGot[i] = rp::isGotCollectCoin(i);
        }
    }
    initNerve(&sCounterCollectCoinNrvStandBy, 0);
    al::initLayoutActor(this, info, "CounterCollectCoinD", NULL);
    updatePane("TxtCoin");
}

void rp::setTextBoxStringRecursive(nw::lyt::Pane* pane, const char16* text, MessageTagReplacer* replacer)
{
    s32 b418[256];
    if (pane) {
        nw::ut::internal::RuntimeTypeInfo* parent = pane->getRuntimeTypeInfo();
        while (parent != &sTextBoxTypeInfo) {
            parent = parent->mParent;
            if (!parent) goto L1F;
        }
        if (pane) {
            replacer->replace((const char16*)b418, text);
            s32 v3 = rp::getStringLengthWithTag((const char16*)b418);
            vcall<void>(pane, 0x7C, (s32)b418, 0, (u16)v3);
        }
    }
L1F:;
    nw::ut::internal::LinkListNode* next = pane->mChildren.mNode.mNext;
    while (next != &pane->mChildren.mNode) {
        rp::setTextBoxStringRecursive((nw::lyt::Pane*)((u8*)next + -0x4), text, replacer);
        next = next->mNext;
    }
}

s32 rp::getStringLengthWithTag(const char16* text)
{
    const char16* p = text;
    for (;;) {
        char16 text2 = *text;
        if (text2 == 0) break;
        text = text2 == 0xE ? (const char16*)((u8*)text + text[3] + 0x8) : text2 != 0xF ? &text[1] : &text[3];
    }
    return (u32)(s32)((u8*)text + -(s32)p) >> 1;
}

void rp::setPaneStringWithTagProcessor(al::LayoutActor* layout, const char* paneName, const char16* text, MessageTagReplacer* replacer)
{
    rp::setTextBoxStringRecursive(al::getPane(layout, paneName), text, replacer);
}

void rp::setPaneStringWithTag(al::LayoutActor* layout, const char* paneName, const char16* text)
{
    MessageTagReplacer messageTagReplacer;
    field<s32>(&messageTagReplacer, 0x0) = (s32)data_003D1184;
    rp::setPaneStringWithTagProcessor(layout, paneName, text, &messageTagReplacer);
}

void CounterCollectCoin::updatePane(const char* paneName)
{
    sead::WFormatFixedSafeString<4> wFormatFixedSafeString2(L"");
    s32 v2 = rp::getCollectCoinNum();
    for (s32 i = 0; v2 > i; i++) {
        sead::WFormatFixedSafeString<2> wFormatFixedSafeString(L"%c", rp::getCollectCoinIconChar(rp::isGotCollectCoin(i)));
        copyStringAt(&wFormatFixedSafeString2, i, wFormatFixedSafeString, -1);
    }
    rp::setPaneStringWithTag(this, paneName, wFormatFixedSafeString2.cstr());
}

void CounterCollectCoinNrvAppear::execute(al::NerveKeeper* a1)
{
    CounterCollectCoin* host = (CounterCollectCoin*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Appear");
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sCounterCollectCoinNrvWait);
}
