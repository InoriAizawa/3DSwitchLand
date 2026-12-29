#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/MessageBoxMessages.hpp"
#include "Types.hpp"

s32 nn::cec::MessageBox::findMessage(s32 boxType, nn::cec::MessageId* messageId)
{
    s32 messageId2[2];
    s32 messageNum = boxType != 0 ? mOutboxInfo.mMessageNum : mInboxInfo.mMessageNum;
    s32 i = 0;
    if (messageNum != 0) {
        for (;;) {
            nn::cec::MessageHeader* messageHeader = getMessageHeader(boxType, i);
            if (messageHeader && (s32)messageHeader != -0x20) {
                nn::cec::copyMessageId(((nn::cec::MessageId*)messageId2), &messageHeader->mMessageId);
            } else {
                nn::cec::copyMessageId(((nn::cec::MessageId*)messageId2), (nn::cec::MessageId*)"ERROR   ");
            }
            s32 difference = memcmp(messageId, ((nn::cec::MessageId*)messageId2), 8);
            if (difference == 0) break;
            i++;
            if ((u32)i >= (u32)messageNum) return -1;
        }
        return i;
    }
    return -1;
}
