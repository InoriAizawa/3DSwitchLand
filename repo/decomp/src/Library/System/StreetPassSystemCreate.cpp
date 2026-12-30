#include "Library/System/StreetPassSystemCreate.hpp"

#include "Library/Cfl/CflHiddenDatabaseWrite.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Raw.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Types.hpp"

extern const char* data_003E2648;

// Opens the game's StreetPass box, or creates it with one message that says who wrote it; 0 if there is one now, 1 and 2 if there is no room, 5 after another error.
static const u8 cFirstMessage[8] = {0, 1, 2, 3, 4, 5, 6, 7};

s32 al::StreetPassSystem::createMessageBox()
{
    s32 firstMessage[3];
    s32 writeResult;
    s32 openResult = mMessageBox->openMessageBox(mTitleId, (s32)(s32)0xA082C175);
    s32 errorCode = 0;
    if ((openResult & (s32)0x80000000) < 0) {
        if (openResult == (s32)(s32)0xC8A10BF0) {
            writeResult = 1;
            return writeResult;
        }
        errorCode = 5;
        s32 titleLength = al::getStringLength(mBoxTitle);
        s32 maxMessageSize = mMaxMessageSize;
        s32 maxOutBoxMessageNum = mMaxOutBoxMessageNum;
        s32 maxInBoxMessageNum = mMaxInBoxMessageNum;
        s32 createResult = mMessageBox->createMessageBox(mTitleId, (s32)(s32)0xA082C175, data_003E2648, mLargeIcon, 0x1200, mBoxTitle, (titleLength + 1) * 2, maxMessageSize * maxInBoxMessageNum, maxMessageSize * maxOutBoxMessageNum, maxInBoxMessageNum, maxOutBoxMessageNum, maxMessageSize);
        if ((createResult & (s32)0x80000000) >= 0) {
            copy<2>(firstMessage, cFirstMessage);
            writeResult = writeMessage(firstMessage, 8, 1);
            if (writeResult != 0) return writeResult;
            mMessageBox->deleteAllMessages(1);
            mMessageBox->closeMessageBox();
            return 0;
        }
        if (createResult == (s32)(s32)0xC8E10867) {
            errorCode = 2;
        } else if (createResult == (s32)(s32)0xC8A10BF0) {
            errorCode = 1;
        }
    } else {
        mMessageBox->closeMessageBox();
    }
    writeResult = errorCode;
    return writeResult;
}

bool al::activateStreetPassMessageBox()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    al::StreetPassSystem* streetPassSystem = systemKit->mStreetPassSystem;
    s32 isOpenedHere = 0;
    if (!streetPassSystem->mMessageBox->isOpened()) {
        if ((streetPassSystem->mMessageBox->openMessageBox(streetPassSystem->mTitleId, (s32)(s32)0xA082C175) & (s32)0x80000000) < 0) return false;
        isOpenedHere = 1;
    }
    streetPassSystem->mMessageBox->deleteAllMessages(1);
    if (isOpenedHere != 0) streetPassSystem->mMessageBox->closeMessageBox();
    return true;
}
