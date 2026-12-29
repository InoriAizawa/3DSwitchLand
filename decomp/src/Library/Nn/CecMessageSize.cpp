#include "Library/Nn/CecMessageSize.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Nn/CecMessage.hpp"
#include "Library/Nn/List.hpp"
#include "Library/Nn/MessageBoxMessages.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// The innermost heap that an address lies in.
nn::fnd::ExpHeapHead* nn::fnd::findContainHeap(nn::fnd::List* heaps, void* address)
{
    void* foundHeap;
    void* heap = NULL;
    for (;;) {
        foundHeap = heaps->getNext(heap);
        heap = foundHeap;
        if (heap) {
            if ((u32)field<s32>(heap, 0x18) > (u32)(s32)address || (u32)(s32)address >= (u32)field<s32>(heap, 0x1C)) continue;
            break;
        }
        return (nn::fnd::ExpHeapHead*)foundHeap;
    }
    foundHeap = (void*)nn::fnd::findContainHeap((nn::fnd::List*)((u8*)heap + 0xC), address);
    if (foundHeap) return (nn::fnd::ExpHeapHead*)foundHeap;
    foundHeap = heap;
    return (nn::fnd::ExpHeapHead*)foundHeap;
}

// The first one for NULL.
void* nn::fnd::List::getNext(void* object)
{
    return object ? (void*)field<s32>(object, mNodeOffset + 0x4) : (void*)mHead;
}

// Works out the sizes of the headers and of the whole message, with everything on a multiple of 4 bytes.
s32 nn::cec::Message::updateSize()
{
    mHeader.mHeaderSize = 0x70;
    s8 exHeaderNum = mExHeaderNum;
    if (exHeaderNum > 0) {
        s32 i = exHeaderNum & 1;
        if (i == 1) {
            s32 size = mExHeaders[0].mSize;
            mHeader.mHeaderSize = size + (4 - size & 3) + 0x78;
        }
        while (exHeaderNum > i) {
            s32 wordOffset = i * 3;
            i += 2;
            s32 exHeaderPair = (s32)((u8*)this + wordOffset * 4);
            s32 headerSize = mHeader.mHeaderSize + 8;
            mHeader.mHeaderSize = headerSize;
            s32 firstSize = field<s32>(exHeaderPair, 0x74);
            s32 headerSize2 = headerSize + firstSize + (4 - firstSize & 3) + 8;
            mHeader.mHeaderSize = headerSize2;
            s32 secondSize = field<s32>(exHeaderPair, 0x80);
            mHeader.mHeaderSize = headerSize2 + secondSize + (4 - secondSize & 3);
        }
    }
    s32 messageSize = mHeader.mHeaderSize + mBodySize + 32;
    mHeader.mMessageSize = messageSize;
    return messageSize;
}

void nn::cec::getMessageId(nn::cec::MessageId* out, nn::cec::Message* message, nn::cec::MessageId* out2)
{
    if (out2) new (out2) nn::cec::MessageId(message->mHeader.mMessageId);
    new (out) nn::cec::MessageId(message->mHeader.mMessageId);
}

nn::cec::MessageId::MessageId(const nn::cec::MessageId& other)
{
    if ((s32)&other != 0) copy8Bytes(this, (void*)&other);
}

void nn::fnd::List::append(void* object)
{
    s32 v = (s32)((u8*)object + mNodeOffset);
    if (!mHead) {
        field<s32>(v, 0x4) = 0;
        field<s32>(v, 0x0) = 0;
        mHead = object;
        mTail = object;
        mCount++;
        return;
    }
    void* tail = mTail;
    field<s32>(v, 0x4) = 0;
    field<s32>(v, 0x0) = (s32)tail;
    field<s32>(mTail, mNodeOffset + 0x4) = (s32)object;
    mTail = object;
    mCount++;
}

void nn::fnd::List::remove(void* object)
{
    u16 nodeOffset = mNodeOffset;
    s32 v = field<s32>(object, nodeOffset);
    s32 v2 = field<s32>(object, nodeOffset + 0x4);
    if (v != 0) {
        field<s32>(nodeOffset, v + 0x4) = v2;
    } else {
        mHead = (void*)v2;
    }
    s32 v3 = field<s32>(object, nodeOffset + 0x4);
    if (v3 != 0) {
        field<s32>(v3, mNodeOffset) = field<s32>(object, nodeOffset);
    } else {
        mTail = (void*)field<s32>(object, nodeOffset);
    }
    field<s32>(object, nodeOffset) = 0;
    field<s32>(object, nodeOffset + 0x4) = 0;
    mCount--;
}
