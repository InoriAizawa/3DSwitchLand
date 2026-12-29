#include "Layout/CounterWorld.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nerve/CounterWorldNrvAppear.hpp"
#include "Library/Nerve/CounterWorldNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/TextBox.hpp"
#include "Message/WorldCourseText.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CounterWorld::appear()
{
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sCounterWorldNrvAppear);
}

CounterWorld::CounterWorld(const al::LayoutInitInfo& info, const CourseId& courseId)
    : al::LayoutActor("\203\217\201\133\203\213\203\150\225\134\216\246" /* ワールド表示 */)
{
    initNerve(&sCounterWorldNrvAppear, 0);
    al::initLayoutActor(this, info, "CounterWorld", NULL);
    rp::setWorldCourseText(this, "TxtWorld", courseId);
}

// A pane with children is taken as a group of text boxes: all of them get the text.
void al::setPaneString(al::LayoutActor* actor, const sead::SafeString& paneName, const char16* string, u16 start, u16 length)
{
    nw::ut::internal::LinkListNode* next2;
    nw::lyt::Pane* pane = al::getPane(actor, paneName);
    if ((s32)pane->mChildren.mCount != 0) {
        nw::ut::internal::LinkListNode* next = pane->mChildren.mNode.mNext;
        nw::lyt::TextBox* textBox = (nw::lyt::TextBox*)((u8*)next + -0x4);
        if ((u32)(s32)next != (u32)4) {
            do {
                textBox->allocStringBuffer((u16)(length + 1));
                al::setTextBoxString(textBox, string, start, length);
                next2 = (!textBox ? &pane->mChildren.mNode : &textBox->mLink)->mNext;
                if (next2 == &pane->mChildren.mNode) break;
                textBox = (nw::lyt::TextBox*)((u8*)next2 + -0x4);
            } while ((u32)(s32)next2 != (u32)4);
            return;
        }
    }
    vcall<void>(pane, 0x70, (u16)(length + 1));
    al::setTextBoxString((nw::lyt::TextBox*)pane, string, start, length);
}

void al::setTextBoxString(nw::lyt::TextBox* textBox, const char16* string, u16 start, u16 length)
{
    textBox->setString(string, start, length);
}

void rp::setWorldCourseText(al::LayoutActor* actor, const char* paneName, const CourseId& courseId)
{
    const char16* p = rp::makeWorldCourseText(courseId, false, false);
    al::setPaneString(actor, sead::SafeString(paneName), p, 0, (u16)al::getStringLength(p));
}

void CounterWorldNrvWait::execute(al::NerveKeeper* a1)
{
    CounterWorld* host = (CounterWorld*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Wait");
}

void CounterWorldNrvAppear::execute(al::NerveKeeper* a1)
{
    CounterWorld* host = (CounterWorld*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Appear");
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sCounterWorldNrvWait);
}
