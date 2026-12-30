#include "Library/System/StreetPassSystemRead.hpp"

#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/CecMessage.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/MessageBoxMessages.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchListener.hpp"
#include "Types.hpp"

void al::StageSwitchWatcher::init(al::StageSwitchListener* listener, al::StageSwitchAccesser* accesser)
{
    mListener = listener;
    mIsOn = false;
    mAccesser = accesser;
}

s32 al::StreetPassSystem::readMessage(void* buffer, s32 size, s32 index, s32 boxType)
{
    s32 messageIds2[2];
    s32 messageId3[2];
    s32 messageIds[2];
    s32 messageId[2];
    nn::cec::MessageBox* messageBox = mMessageBox;
    s32 messageNum = boxType == 0 ? messageBox->mInboxInfo.mMessageNum : messageBox->mOutboxInfo.mMessageNum;
    if (messageNum > 0) {
        if (messageNum > index) {
            nn::cec::MessageId messageId2;
            mMessageBox->getMessageId(&messageId2, boxType, index);
            nn::cec::Message message;
            s32 messageSize = mMessageBox->getMessageSize(boxType, index);
            if ((u32)messageSize <= (u32)mMaxMessageSize) {
                mMessageBox->readMessage(&message, mMessageBuffer, messageSize, boxType, &messageId2);
                if (mVersion == message.mHeader.mTag && (u32)size >= (u32)message.mHeader.mBodySize) {
                    message.getMessageBody(buffer, size);
                    return 0;
                }
            }
            (*(nn::cec::MessageId*)messageId) = mMessageBox->getMessageId(boxType, index);
            (*(nn::cec::MessageId*)messageIds) = (*(nn::cec::MessageId*)messageId);
            mMessageBox->deleteMessage(boxType, ((nn::cec::MessageId*)messageIds));
            return 5;
        }
        (*(nn::cec::MessageId*)messageIds2) = messageBox->getMessageId(boxType, index);
        (*(nn::cec::MessageId*)messageId3) = (*(nn::cec::MessageId*)messageIds2);
        mMessageBox->deleteMessage(boxType, ((nn::cec::MessageId*)messageId3));
    }
    return 5;
}

s32 al::StreetPassSystem::deleteMessage(s32 index, s32 boxType)
{
    s32 messageId2[2];
    s32 messageId[3];
    s32 v2;
    (*(nn::cec::MessageId*)messageId) = mMessageBox->getMessageId(boxType, index);
    (*(nn::cec::MessageId*)messageId2) = (*(nn::cec::MessageId*)messageId);
    if ((mMessageBox->deleteMessage(boxType, ((nn::cec::MessageId*)messageId2)) & (s32)0x80000000) >= 0) {
        v2 = 0;
    } else {
        v2 = 5;
    }
    return v2;
}
