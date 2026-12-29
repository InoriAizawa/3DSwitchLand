#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/MessageBoxMessages.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nn::cec::MessageHeader* nn::cec::MessageBox::getMessageHeader(s32 boxType, s32 index)
{
    s32 messageId[2];
    nn::cec::MessageHeader* header;
    s32 headerSlot = (s32)((u8*)this + index * 4);
    if (boxType != 0) {
        s32 messageNum = mOutboxInfo.mMessageNum;
        if ((u32)messageNum > (u32)index) {
            if (mOutboxIndex.mMessageNum != messageNum) return (nn::cec::MessageHeader*)field<s32>(headerSlot, 0x3CC);
            nn::cec::copyMessageId(((nn::cec::MessageId*)messageId), &mOutboxIndex.mMessageIds[index]);
            s32 i = 0;
            if (mOutboxInfo.mMessageNum != 0) {
                while (!((nn::cec::MessageId*)messageId)->equals(&mOutboxHeaders[i]->mMessageId)) {
                    i++;
                    if ((u32)mOutboxInfo.mMessageNum <= (u32)i) return NULL;
                }
                header = mOutboxHeaders[i];
                return header;
            }
        }
    } else if ((u32)mInboxInfo.mMessageNum > (u32)index) {
        header = (nn::cec::MessageHeader*)field<s32>(headerSlot, 0x21C);
        return header;
    }
    return NULL;
}
