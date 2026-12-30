#include "Layout/StaffRollLayoutHolder.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CounterCollectCoin.hpp"
#include "Layout/StaffRollFin.hpp"
#include "Layout/StaffRollJob.hpp"
#include "Layout/StaffRollLine.hpp"
#include "Layout/StaffRollLineKind.hpp"
#include "Layout/StaffRollName.hpp"
#include "Layout/StaffRollNintendo.hpp"
#include "Library/Clipping/ViewFrustum.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/PaneTextBuffer.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Message/MessageSystemAccess.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/StaffRollLayoutHolderNrvDelay.hpp"
#include "Library/Nerve/StaffRollLayoutHolderNrvEnd.hpp"
#include "Library/Nerve/StaffRollLayoutHolderNrvFin.hpp"
#include "Library/Nerve/StaffRollLayoutHolderNrvScroll.hpp"
#include "Library/Nerve/StaffRollLayoutHolderNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Nw/Layout.hpp"
#include "Library/Nw/Pane.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);

void rp::setStaffRollJobText(al::LayoutActor* job, const char16* text)
{
    sead::FormatFixedSafeString<256> string("TxtJob");
    al::getPaneStringBuffer(job, string.mStringTop);
    rp::setPaneStringWithTag(job, "TxtJob", text);
}

void rp::setStaffRollNameText(al::LayoutActor* name, const char16* text)
{
    sead::FormatFixedSafeString<256> string("TxtName");
    al::getPaneStringBuffer(name, string.mStringTop);
    rp::setPaneStringWithTag(name, "TxtName", text);
}

al::LayoutActor* StaffRollLayoutHolder::tryShowLine(s32 line)
{
    StaffRollLayoutHolder* self = this;
    s32 text[64];
    StaffRollShownLineBuffer* shownLines2;
    s32 capacity3;
    s32 bufferIndex;
    StaffRollShownLine* newLine;
    StaffRollName** p3;
    StaffRollJob* layout;
    StaffRollShownLine* shownLine;
    StaffRollName** p4;
    StaffRollJob** p;
    StaffRollLayoutHolder* staffRollLayoutHolder = self;
    if (line >= 0) self = (StaffRollLayoutHolder*)staffRollLayoutHolder->mLineNum;
    if (line >= 0 && (s32)self > line) {
        f32 lineY = staffRollLayoutHolder->calcLineY(line);
        if (lineY <= 129.0f && lineY >= -129.0f) {
            StaffRollShownLineBuffer* shownLines = staffRollLayoutHolder->mShownLines;
            s32 i = 0;
            s32 num = shownLines->mNum;
            if (num > 0) {
                StaffRollShownLine* buffer = shownLines->mBuffer;
                do {
                    if ((u32)num <= (u32)i) {
                        shownLine = buffer;
                    } else {
                        s32 capacity = shownLines->mCapacity;
                        s32 v3 = shownLines->mHead + i;
                        if (capacity <= v3) v3 -= capacity;
                        shownLine = &buffer[v3];
                    }
                    if (shownLine->mLine == line) return NULL;
                    i++;
                } while (num > i);
            }
            rp::copyTextLine((const char16*)text, 128, rp::getSystemMessageText("StaffRoll", "StaffRollString"), line);
            u16 firstChar = field<u16>(text, 0x0);
            if (firstChar == 64) {
                StaffRollJobBuffer* jobs = staffRollLayoutHolder->mJobs;
                s32 j = 0;
                s32 num2 = jobs->mNum;
                if (num2 <= 0) return NULL;
                StaffRollJob** buffer2 = jobs->mBuffer;
                for (;;) {
                    if ((u32)num2 <= (u32)j) {
                        p = buffer2;
                    } else {
                        s32 capacity2 = jobs->mCapacity;
                        s32 v8 = jobs->mHead + j;
                        if (capacity2 <= v8) v8 -= capacity2;
                        p = &buffer2[v8];
                    }
                    layout = *p;
                    if (!layout->mIsAlive) break;
                    j++;
                    if (num2 <= j) return NULL;
                }
                if (!layout) return NULL;
                rp::setStaffRollJobText(layout, (const char16*)((s32)text + 2));
                shownLines2 = staffRollLayoutHolder->mShownLines;
                s32 num3 = shownLines2->mNum;
                capacity3 = shownLines2->mCapacity;
                if (capacity3 <= num3) goto LB2;
                shownLines2->mNum = num3 + 1;
                bufferIndex = num3 + shownLines2->mHead;
                if (capacity3 > bufferIndex) goto L75;
            } else {
                StaffRollNameBuffer* names = staffRollLayoutHolder->mNames;
                s32 v12 = firstChar;
                s32 v13 = 0xA;
                if (v12 != v13) {
                    v12 = firstChar;
                    v13 = 0;
                    if (v12 != v13) {
                        v12 = firstChar;
                        v13 = 32;
                    }
                }
                s32 num4 = names->mNum;
                s32 k = 0;
                if (v12 == v13) {
                    if (num4 <= 0) return NULL;
                    StaffRollName** buffer3 = names->mBuffer;
                    for (;;) {
                        if ((u32)num4 <= (u32)k) {
                            p3 = buffer3;
                        } else {
                            s32 capacity4 = names->mCapacity;
                            s32 v14 = names->mHead + k;
                            if (capacity4 <= v14) v14 -= capacity4;
                            p3 = &buffer3[v14];
                        }
                        layout = (StaffRollJob*)*p3;
                        if (!layout->mIsAlive) break;
                        k++;
                        if (num4 <= k) return NULL;
                    }
                    if (!layout) return NULL;
                    rp::setStaffRollNameText(layout, L" ");
                    shownLines2 = staffRollLayoutHolder->mShownLines;
                    s32 num5 = shownLines2->mNum;
                    capacity3 = shownLines2->mCapacity;
                    if (capacity3 <= num5) goto LB2;
                    shownLines2->mNum = num5 + 1;
                    bufferIndex = num5 + shownLines2->mHead;
                    if (capacity3 > bufferIndex) goto L75;
                } else {
                    if (num4 <= 0) return NULL;
                    StaffRollName** buffer4 = names->mBuffer;
                    for (;;) {
                        if ((u32)num4 <= (u32)k) {
                            p4 = buffer4;
                        } else {
                            s32 capacity5 = names->mCapacity;
                            s32 v17 = names->mHead + k;
                            if (capacity5 <= v17) v17 -= capacity5;
                            p4 = &buffer4[v17];
                        }
                        layout = (StaffRollJob*)*p4;
                        if (!layout->mIsAlive) break;
                        k++;
                        if (num4 <= k) return NULL;
                    }
                    if (!layout) return NULL;
                    rp::setStaffRollNameText(layout, (const char16*)text);
                    shownLines2 = staffRollLayoutHolder->mShownLines;
                    s32 num6 = shownLines2->mNum;
                    capacity3 = shownLines2->mCapacity;
                    if (capacity3 <= num6) goto LB2;
                    shownLines2->mNum = num6 + 1;
                    bufferIndex = num6 + shownLines2->mHead;
                    if (capacity3 > bufferIndex) goto L75;
                }
            }
            bufferIndex -= capacity3;
        L75:;
            newLine = &shownLines2->mBuffer[bufferIndex];
            newLine->mLine = line;
            newLine->mLayout = layout;
        LB2:;
            layout->appear();
            return layout;
        }
    }
    return NULL;
}

void StaffRollLayoutHolder::updateLinePositions()
{
    sead::Vector2f trans;
    StaffRollShownLine* buffer;
    StaffRollShownLine* buffer2;
    for (s32 i = 0; mShownLines->mNum > i; i++) {
        StaffRollShownLineBuffer* shownLines = mShownLines;
        s32 num = shownLines->mNum;
        if ((u32)num <= (u32)i) {
            buffer = shownLines->mBuffer;
        } else {
            s32 capacity = shownLines->mCapacity;
            s32 v = shownLines->mHead + i;
            if (capacity <= v) v -= capacity;
            buffer = &shownLines->mBuffer[v];
        }
        al::LayoutActor* layout = buffer->mLayout;
        if ((u32)num <= (u32)i) {
            buffer2 = shownLines->mBuffer;
        } else {
            s32 capacity2 = shownLines->mCapacity;
            StaffRollShownLine* buffer3 = shownLines->mBuffer;
            s32 v2 = shownLines->mHead + i;
            if (capacity2 <= v2) v2 -= capacity2;
            buffer2 = &buffer3[v2];
        }
        f32 lineY = calcLineY(buffer2->mLine);
        trans.x = 0.0f;
        trans.y = lineY;
        al::setLocalTransAndCalcAnim(layout, trans);
    }
}

void StaffRollLayoutHolder::init(const al::ActorInitInfo& info)
{
    s32 text[64];
    StaffRollJob* job;
    StaffRollName* name;
    StaffRollShownLine* buffer4;
    al::initExecutor(this, info, "\203\146\203\202[Movement]" /* デモ[Movement] */);
    al::initNerve(this, &sStaffRollLayoutHolderNrvWait, 1);
    mLineNum = rp::countTextLines(rp::getSystemMessageText("StaffRoll", "StaffRollString"));
    void* p = operator new(16);
    if (p) {
        field<s32>(p, 0x0) = 0;
        field<s32>(p, 0x4) = 0;
        field<s32>(p, 0x8) = 0;
        field<s32>(p, 0xC) = 0;
    } else {
        p = NULL;
    }
    mLineInfos = (StaffRollLineInfoBuffer*)p;
    s32 lineNum = mLineNum;
    void* lineInfoRing = p;
    if (lineNum > 0) {
        void* lineInfoBuffer = allocFromHeap(lineNum << 4, NULL, 4);
        if (lineInfoBuffer) constructArray(lineInfoBuffer, (void*)&construct<StaffRollLineInfo>, 16, lineNum);
        if (lineInfoBuffer) {
            field<s32>(lineInfoRing, 0xC) = 0;
            field<s32>(lineInfoRing, 0x0) = (s32)lineInfoBuffer;
            field<s32>(lineInfoRing, 0x4) = lineNum;
            field<s32>(lineInfoRing, 0x8) = 0;
        }
    }
    void* shownLineRing = operator new(16);
    if (shownLineRing) {
        field<s32>(shownLineRing, 0x0) = 0;
        field<s32>(shownLineRing, 0x4) = 0;
        field<s32>(shownLineRing, 0x8) = 0;
        field<s32>(shownLineRing, 0xC) = 0;
    }
    mShownLines = (StaffRollShownLineBuffer*)shownLineRing;
    void* shownLineBuffer = allocFromHeap(0xF0, NULL, 4);
    if (shownLineBuffer) {
        constructArray(shownLineBuffer, (void*)&construct<StaffRollShownLine>, 8, 0x1E);
        if (shownLineBuffer) {
            field<s32>(shownLineRing, 0xC) = 0;
            field<s32>(shownLineRing, 0x0) = (s32)shownLineBuffer;
            field<s32>(shownLineRing, 0x4) = 0x1E;
            field<s32>(shownLineRing, 0x8) = 0;
        }
    }
    void* nameRing = operator new(16);
    if (nameRing) {
        field<s32>(nameRing, 0x0) = 0;
        field<s32>(nameRing, 0x4) = 0;
        field<s32>(nameRing, 0x8) = 0;
        field<s32>(nameRing, 0xC) = 0;
    }
    mNames = (StaffRollNameBuffer*)nameRing;
    void* nameBuffer = allocFromHeap(0x50, NULL, 4);
    if (nameBuffer) {
        field<s32>(nameRing, 0xC) = 0;
        field<s32>(nameRing, 0x0) = (s32)nameBuffer;
        field<s32>(nameRing, 0x4) = 0x14;
        field<s32>(nameRing, 0x8) = 0;
    }
    void* jobRing = operator new(16);
    if (jobRing) {
        field<s32>(jobRing, 0x0) = 0;
        field<s32>(jobRing, 0x4) = 0;
        field<s32>(jobRing, 0x8) = 0;
        field<s32>(jobRing, 0xC) = 0;
    }
    mJobs = (StaffRollJobBuffer*)jobRing;
    void* jobBuffer = allocFromHeap(0x28, NULL, 4);
    if (jobBuffer) {
        field<s32>(jobRing, 0xC) = 0;
        field<s32>(jobRing, 0x0) = (s32)jobBuffer;
        field<s32>(jobRing, 0x4) = 0xA;
        field<s32>(jobRing, 0x8) = 0;
    }
    for (s32 i = 0; mLineNum > i; i++) {
        rp::copyTextLine((const char16*)text, 128, rp::getSystemMessageText("StaffRoll", "StaffRollString"), i);
        u16 firstChar = field<u16>(text, 0x0);
        s32 kind = firstChar == 64 ? 1 : (firstChar != 0xA && firstChar != 0 && firstChar != 32 ? 2 : 3);
        StaffRollLineInfoBuffer* lineInfos = mLineInfos;
        s32 nameNum = mNameNum;
        f32 jobNum = flt(mJobNum);
        f32 blankNum = flt(mBlankNum);
        s32 num = lineInfos->mNum;
        if (num < lineInfos->mCapacity) {
            lineInfos->mNum = num + 1;
            s32 capacity = lineInfos->mCapacity;
            s32 v22 = num + lineInfos->mHead;
            StaffRollLineInfo* buffer = lineInfos->mBuffer;
            if (v22 >= capacity) v22 -= capacity;
            StaffRollLineInfo* staffRollLineInfo = &buffer[v22];
            staffRollLineInfo->mKind = (StaffRollLineKind)kind;
            (f32&)staffRollLineInfo->mPrevJobNum = jobNum;
            staffRollLineInfo->mPrevNameNum = nameNum;
            (f32&)staffRollLineInfo->mPrevBlankNum = blankNum;
        }
        if (kind == 1) {
            mJobNum++;
        } else if (kind == 2) {
            mNameNum++;
        } else if (kind == 3) {
            mBlankNum++;
        }
    }
    for (s32 j = 0; j < 0xA; j++) {
        job = new StaffRollJob(*info.mLayoutInitInfo);
        StaffRollJobBuffer* jobs = mJobs;
        s32 num2 = jobs->mNum;
        if (num2 < jobs->mCapacity) {
            jobs->mNum = num2 + 1;
            StaffRollJob** buffer2 = jobs->mBuffer;
            s32 capacity2 = jobs->mCapacity;
            s32 v24 = num2 + jobs->mHead;
            if (v24 >= capacity2) v24 -= capacity2;
            buffer2[v24] = job;
        }
    }
    for (s32 k = 0; k < 0x14; k++) {
        name = new StaffRollName(*info.mLayoutInitInfo);
        StaffRollNameBuffer* names = mNames;
        s32 num3 = names->mNum;
        if (num3 < names->mCapacity) {
            names->mNum = num3 + 1;
            s32 capacity3 = names->mCapacity;
            StaffRollName** buffer3 = names->mBuffer;
            s32 v26 = names->mHead + num3;
            if (v26 >= capacity3) v26 -= capacity3;
            buffer3[v26] = name;
        }
    }
    mFin = new StaffRollFin(*info.mLayoutInitInfo);
    unk74 = new StaffRollNintendo(*info.mLayoutInitInfo);
    for (s32 m = 0; mShownLines->mNum > m; m++) {
        StaffRollShownLineBuffer* shownLines = mShownLines;
        if ((u32)shownLines->mNum <= (u32)m) {
            buffer4 = shownLines->mBuffer;
        } else {
            s32 capacity4 = shownLines->mCapacity;
            StaffRollShownLine* buffer5 = shownLines->mBuffer;
            s32 v29 = shownLines->mHead + m;
            if (capacity4 <= v29) v29 -= capacity4;
            buffer4 = &buffer5[v29];
        }
        al::LayoutActor* layout = buffer4->mLayout;
        layout->kill();
    }
    makeActorAppeared();
}

void StaffRollLayoutHolder::appear()
{
    al::LiveActor::appear();
    for (;;) {
        StaffRollShownLineBuffer* shownLines = mShownLines;
        if (shownLines->mNum <= 0) break;
        s32 head = shownLines->mHead;
        s32 capacity = shownLines->mCapacity;
        StaffRollShownLine* buffer = shownLines->mBuffer;
        if (capacity <= head) head -= capacity;
        al::LayoutActor* layout = buffer[head].mLayout;
        layout->kill();
        StaffRollShownLineBuffer* shownLines2 = mShownLines;
        if (shownLines2->mNum > 0) {
            s32 nextHead = shownLines2->mHead + 1;
            s32 v14 = shownLines2->mCapacity;
            shownLines2->mHead = nextHead;
            if (nextHead >= v14) shownLines2->mHead = 0;
            shownLines2->mNum--;
        }
    }
    StaffRollFin* fin = mFin;
    fin->kill();
    StaffRollNintendo* staffRollNintendo = unk74;
    staffRollNintendo->kill();
    updateLinePositions();
    al::setNerve(this, &sStaffRollLayoutHolderNrvDelay);
}

void StaffRollLayoutHolderNrvScroll::execute(al::NerveKeeper* a1)
{
    StaffRollShownLine* buffer;
    StaffRollShownLine* buffer2;
    StaffRollLayoutHolder* host = (StaffRollLayoutHolder*)a1->mHost;
    for (s32 i = 0; host->mLineNum > i; i++) {
        al::LayoutActor* layoutActor = host->tryShowLine(i);
        if (layoutActor) layoutActor->appear();
    }
    host->updateLinePositions();
    if (al::isGreaterStep(host, 0x767)) {
        al::setNerve(host, &sStaffRollLayoutHolderNrvEnd);
        return;
    }
    s32 j = 0;
    if (host->mShownLines->mNum > 0) {
        for (;;) {
            StaffRollShownLineBuffer* shownLines = host->mShownLines;
            s32 num = shownLines->mNum;
            s32 v7 = j;
            if (num > v7) {
                if ((u32)num <= (u32)v7) {
                    buffer = shownLines->mBuffer;
                } else {
                    s32 capacity = shownLines->mCapacity;
                    s32 v8 = shownLines->mHead + j;
                    if (capacity <= v8) v8 -= capacity;
                    buffer = &shownLines->mBuffer[v8];
                }
                al::LayoutActor* layout = buffer->mLayout;
                if ((u32)num <= (u32)j) {
                    buffer2 = shownLines->mBuffer;
                } else {
                    s32 capacity2 = shownLines->mCapacity;
                    StaffRollShownLine* buffer3 = shownLines->mBuffer;
                    s32 v9 = shownLines->mHead + j;
                    if (capacity2 <= v9) v9 -= capacity2;
                    buffer2 = &buffer3[v9];
                }
                f32 lineY = host->calcLineY(buffer2->mLine);
                if (lineY > 129.0f || lineY < -129.0f || !layout->mIsAlive) {
                    layout->kill();
                    StaffRollShownLineBuffer* shownLines2 = host->mShownLines;
                    s32 v14 = j;
                    s32 num2 = shownLines2->mNum;
                    if (num2 > 0 && v14 >= 0 && num2 > v14) {
                        if (num2 - 1 > v14) {
                            do {
                                s32 head = shownLines2->mHead;
                                s32 capacity3 = shownLines2->mCapacity;
                                s32 v15 = v14 + 1;
                                s32 v16 = head + v14;
                                if (capacity3 <= v16) v16 -= capacity3;
                                s32 v17 = head + v15;
                                if (capacity3 <= v17) v17 -= capacity3;
                                StaffRollShownLine* buffer4 = shownLines2->mBuffer;
                                v14++;
                                buffer4[v16] = buffer4[v17];
                            } while (shownLines2->mNum - 1 > v14);
                        }
                        shownLines2->mNum--;
                    }
                }
            }
            s32 num3 = host->mShownLines->mNum;
            do {
                j++;
                if (num3 <= j) return;
            } while (j < 0);
        }
    }
}

StaffRollLayoutHolder::StaffRollLayoutHolder(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mLineInfos = NULL;
    mLineNum = 0;
    mJobs = NULL;
    mNames = NULL;
    mFin = NULL;
    unk74 = NULL;
    mShownLines = NULL;
    mJobNum = 0;
    mNameNum = 0;
    mBlankNum = 0;
}

void al::setLocalTrans(al::LayoutActor* actor, const sead::Vector2f& trans)
{
    nw::lyt::Pane* rootPane = actor->mLayoutKeeper->mLayout->mRootPane;
    if (*data_003F3620 != 0) {
        const char* rootPaneName = sEmptyString.cstr();
        rootPane = rootPane->findPaneByName(rootPaneName, true);
    }
    f32 y = trans.y;
    rootPane->mTranslate.x = trans.x;
    rootPane->mTranslate.y = y;
    rootPane->mTranslate.z = 0.0f;
    rootPane->mFlags &= 0xCF;
}

s32 rp::countTextLines(const char16* text)
{
    char16 text2;
    s32 i = 1;
    if (*text != 0) {
        do {
            char16 v = *text;
            text2 = text[1];
            text = &text[1];
            if (v == 0xA) i++;
        } while (text2 != 0);
    }
    return i;
}

al::MessageHolder* al::MessageSystem::findSystemMessage(const char* messageName)
{
    void** r0_2 = mSystemMessages.find(messageName);
    if (r0_2) r0_2 = (void**)*r0_2;
    return (al::MessageHolder*)r0_2;
}

void rp::copyTextLine(const char16* outText, s32 size, const char16* text, s32 line)
{
    s32 i = 0;
    if (*text != 0) {
        while (i != line) {
            char16 v = *text;
            char16 text2 = text[1];
            text = &text[1];
            if (v == 0xA) i++;
            if (text2 == 0) break;
        }
    }
    for (s32 j = 0; (u32)j < (u32)size; j++) {
        char16 text3 = *text;
        if (text3 == 0xA || text3 == 0) break;
        *((char16*)outText) = text3;
        if ((u32)j < (u32)(size - 1)) {
            outText = &outText[1];
            text = &text[1];
        }
    }
    *((char16*)outText) = 0;
}

const char16* rp::getSystemMessageText(const char* messageName, const char* label)
{
    if (!al::getMessageSystem()->findSystemMessage(messageName)) return L"NULL";
    return al::getMessageSystem()->findSystemMessage(messageName)->getText(label);
}

f32 StaffRollLayoutHolder::calcLineY(s32 line)
{
    StaffRollLineInfoBuffer* lineInfos = mLineInfos;
    StaffRollLineInfo* buffer = lineInfos->mBuffer;
    if ((u32)lineInfos->mNum > (u32)line) {
        s32 capacity = lineInfos->mCapacity;
        s32 index = line + lineInfos->mHead;
        if (capacity <= index) index -= capacity;
        buffer = &buffer[index];
    }
    f32 prevJobNum = (f32)buffer->mPrevJobNum;
    f32 prevNameNum = (f32)buffer->mPrevNameNum;
    f32 prevBlankNum = (f32)buffer->mPrevBlankNum;
    StaffRollLineKind kind = buffer->mKind;
    StaffRollLineKind v2 = kind;
    s32 v3 = 1;
    if (v2 != v3) {
        v2 = kind;
        v3 = 2;
    }
    f32 height = prevJobNum * 23.0f + prevNameNum * 23.0f + prevBlankNum * 20.0f;
    if (v2 == v3) height += 6.5f;
    return -height - 120.0f + -3.0f + (f32)al::getNerveStep(this) * 1.745f;
}

void al::setLocalTransAndCalcAnim(al::LayoutActor* actor, const sead::Vector2f& trans)
{
    al::setLocalTrans(actor, trans);
    actor->mLayoutKeeper->calcAnim();
}

s32 al::getNerveStep(al::IUseNerve* user)
{
    al::NerveKeeper* nerveKeeper = user->getNerveKeeper();
    return nerveKeeper->mStep;
}

void StaffRollLayoutHolderNrvEnd::execute(al::NerveKeeper* a1)
{

}

void StaffRollLayoutHolderNrvFin::execute(al::NerveKeeper* a1)
{
    StaffRollLayoutHolder* host = (StaffRollLayoutHolder*)a1->mHost;
    if (al::isStep(host, 0)) {
        StaffRollFin* fin = host->mFin;
        fin->appear();
    }
    if (!al::isGreaterEqualStep(host, 0x5A)) return;
    StaffRollNintendo* staffRollNintendo = host->unk74;
    staffRollNintendo->appear();
    al::setNerve(host, &sStaffRollLayoutHolderNrvEnd);
}

void StaffRollLayoutHolderNrvWait::execute(al::NerveKeeper* a1)
{

}

void StaffRollLayoutHolderNrvDelay::execute(al::NerveKeeper* a1)
{
    StaffRollLayoutHolder* host = (StaffRollLayoutHolder*)a1->mHost;
    if (!al::isGreaterEqualStep(host, 0x1E)) return;
    al::setNerve(host, &sStaffRollLayoutHolderNrvScroll);
}
