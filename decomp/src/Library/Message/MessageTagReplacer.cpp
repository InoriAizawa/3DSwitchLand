#include "Library/Message/MessageTagReplacer.hpp"

#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Action/ActionAnimCtrlPlayingAction.hpp"
#include "Library/Action/ActionAnimType.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/Crt/WideString.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Message/MessageProject.hpp"
#include "Library/Message/MessageSystemAccess.hpp"
#include "Library/Message/MessageTagProcessor.hpp"
#include "Library/Model/AnimPlayerMat.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Model/ModelKeeperJointMtx.hpp"
#include "Library/Nn/CecMessage.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/MessageBoxMessages.hpp"
#include "Library/Nn/MetaInfo.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nw/CharStrmReaderInitialize.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/TransformAnimEvaluator.hpp"
#include "Library/Nw/WideTextWriter.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Library/Sound/SoundHandle.hpp"
#include "Message/MessageTag.hpp"
#include "Message/MessageTagReplacer.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include <stdarg.h>

f32 al::AnimPlayerSkl::getFrameMax(s32 index)
{
    nw::gfx::TransformAnimEvaluator* animObj = getAnimObj(index);
    return animObj->mAnimFrameController.mEndFrame;
}

f32 al::getActionFrameRate(al::LiveActor* actor)
{
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) {
        al::ActionAnimCtrl* animCtrl = actorActionKeeper->mAnimCtrl;
        if (animCtrl) return animCtrl->getActionFrameRate();
    }
    return al::getAnimFrameRate(actor, cActionAnimType_None);
}

f32 al::getAnimFrameRate(al::LiveActor* actor, ActionAnimType animType)
{
    if (animType == cActionAnimType_None) {
        al::ModelCtr* modelCtr = actor->mModelKeeper->mModelCtr;
        al::AnimPlayerSkl* sklAnim = modelCtr->mSklAnim;
        if (sklAnim) return sklAnim->getAnimFrameRate(0);
        al::AnimPlayerSimple* mclAnim = modelCtr->mMclAnim;
        if (!mclAnim) {
            mclAnim = modelCtr->mMtpAnim;
            if (!mclAnim) {
                mclAnim = modelCtr->mMtsAnim;
                if (!mclAnim) {
                    al::AnimPlayerMat* matAnim = modelCtr->mMatAnim;
                    if (matAnim) return matAnim->getAnimFrameRate(0);
                    mclAnim = modelCtr->mVisAnim;
                    if (!mclAnim) return 1.0f;
                }
            }
        }
        return mclAnim->getFrameRate();
    }
    if (animType == cActionAnimType_Skl) return actor->mModelKeeper->mModelCtr->mSklAnim->getAnimFrameRate(0);
    if (animType == cActionAnimType_Mcl) return actor->mModelKeeper->mModelCtr->mMclAnim->getFrameRate();
    if (animType == cActionAnimType_Mtp) return actor->mModelKeeper->mModelCtr->mMtpAnim->getFrameRate();
    if (animType == cActionAnimType_Mts) return actor->mModelKeeper->mModelCtr->mMtsAnim->getFrameRate();
    if (animType == cActionAnimType_Mat) return actor->mModelKeeper->mModelCtr->mMatAnim->getAnimFrameRate(0);
    if (animType == cActionAnimType_Vis) return actor->mModelKeeper->mModelCtr->mVisAnim->getFrameRate();
    return 1.0f;
}

void nw::font::WideTextWriter::updateVertexColor()
{
    field<s32>(this, 0xC) = field<s32>(this, 0x18);
    s32 gradationMode = mGradationMode;
    field<s32>(this, 0x8) = field<s32>(this, (gradationMode != 1 ? 0 : 1) * 4 + 0x18);
    s32 colorSource = (s32)((u8*)this + (gradationMode != 2 ? 0 : 1) * 4);
    if (gradationMode != 0) gradationMode = 1;
    field<s32>(this, 0x10) = field<s32>(colorSource, 0x18);
    field<s32>(this, 0x14) = field<s32>(this, gradationMode * 4 + 0x18);
}

s32 swprintf(const char16* buffer, s32 size, const char16* format, ...)
{
    WidePrintBuffer output;
    output.mPosition = buffer;
    output.mEnd = size != 0 ? buffer + size - 1 : buffer;
    va_list args;
    va_start(args, format);
    s32 length = vwprintfToBuffer(format, &output, args, (void*)&putWideLetter);
    va_end(args);
    if (size != 0) {
        ++output.mEnd;
        putWideLetter(0, &output);
    }
    return (u32)length < (u32)size ? length : -1;
}

f32 nw::font::WideTextWriter::getFontHeight()
{
    nw::font::Font* font = mFont;
    s32 fontHeight = vcall<s32>(font, 0xC);
    return (f32)fontHeight * mScaleY;
}

void nw::font::WideTextWriter::calcStringRect(nw::ut::Rect* rect, u16* string, s32 length)
{
    nw::ut::Rect lineRect;
    u16* currentString;
    s32 writer[25];
    memcpy(((nw::font::WideTextWriter*)writer), this, 0x64);
    currentString = string;
    rect->mLeft = 0.0f;
    rect->mRight = 0.0f;
    rect->mTop = 0.0f;
    rect->mBottom = 0.0f;
    ((nw::font::WideTextWriter*)writer)->mCursorX = 0.0f;
    s32 restLength = length;
    ((nw::font::WideTextWriter*)writer)->mCursorY = 0.0f;
    do {
        lineRect.mLeft = 0.0f;
        lineRect.mTop = 0.0f;
        lineRect.mRight = 0.0f;
        lineRect.mBottom = 0.0f;
        ((nw::font::WideTextWriter*)writer)->calcLineRect(&lineRect, &currentString, restLength);
        f32 left = rect->mLeft;
        f32 left2 = lineRect.mLeft;
        restLength = (s32)((u8*)string + length * 2 - (s32)currentString) >> 1;
        if (!(left <= left2)) left = left2;
        rect->mLeft = left;
        f32 top = rect->mTop;
        f32 top2 = lineRect.mTop;
        if (!(top <= top2)) top = top2;
        rect->mTop = top;
        f32 right = rect->mRight;
        f32 right2 = lineRect.mRight;
        if (!(right >= right2)) right = right2;
        rect->mRight = right;
        f32 bottom = rect->mBottom;
        f32 bottom2 = lineRect.mBottom;
        if (!(bottom >= bottom2)) bottom = bottom2;
        rect->mBottom = bottom;
    } while (restLength > 0);
}

bool al::isPageBreakTag(u16* string)
{
    s32 messageTag[1];
    if (!string) return (s32)string;
    u16 letter = *string;
    if (letter != 0xE && letter != 0xF) return false;
    field<s32>(messageTag, 0x0) = (s32)string;
    return ((al::MessageTag*)messageTag)->isPageBreak();
}

bool al::isMessageTagMark(u16 letter)
{
    return letter == 0xE || letter == 0xF ? 1 : 0;
}

s32 MessageTagReplacer::replace(const char16* out, const char16* text)
{
    s32 messageTag[1];
    const char16* input = text;
    const char16* output = out;
    char16 letter = *text;
    if (letter != 0) {
        while (!al::isPageBreakTag((u16*)input)) {
            if (!al::isMessageTagMark(*input)) {
                char16 plainLetter = *input;
                input = &input[1];
                *((char16*)output) = plainLetter;
                output = &output[1];
            } else {
                field<s32>(messageTag, 0x0) = (s32)&input[1];
                const char* groupName = al::getMessageTagGroupName(field<u16>(field<s32>(messageTag, 0x0), 0x0));
                s32 tagData = field<s32>(messageTag, 0x0);
                const char* tagName = al::getMessageTagName(field<u16>(tagData, 0x0), field<u16>(tagData, 0x2));
                if (!al::isEqualString(groupName, "Replace")) {
                    if (!al::isEqualString(groupName, "ReplaceTagLabel")) {
                        memcpy((void*)output, (void*)input, (((al::MessageTag*)messageTag)->getSize() + 1) * 2);
                        output = &output[((al::MessageTag*)messageTag)->getSize() + 1];
                    } else {
                        output = &output[replaceTagLabel(output, (al::MessageTag*)messageTag)];
                    }
                } else if (al::isEqualString(tagName, "PlayerIcon")) {
                    output = &output[replacePlayerIcon(output, (al::MessageTag*)messageTag, NULL)];
                }
                input = &input[((al::MessageTag*)messageTag)->getSize() + 1];
            }
            letter = *input;
            if (letter == 0) goto L5B;
        }
        *((char16*)output) = 0;
        return (s32)((u8*)output + -(s32)out) >> 1;
    }
L5B:;
    *((char16*)output) = letter;
    return (s32)((u8*)output + -(s32)out) >> 1;
}

s32 al::StreetPassSystem::writeMessage(void* message, s32 size, s32 isReplace)
{
    nn::cec::Message cecMessage;
    cecMessage.create(mTitleId, 0, 3, 3, 0xFF, 1);
    cecMessage.setBody(message, size);
    cecMessage.mHeader.mTag = mVersion;
    cecMessage.setExHeader(2, 0xC80, mSmallIcon);
    const char16* messageInfo = mMessageInfo;
    cecMessage.setExHeader(4, (al::getStringLength(messageInfo) + 1) * 2, (void*)messageInfo);
    nn::cec::MessageId messageId;
    s32 result = mMessageBox->writeMessage(&cecMessage, isReplace, &messageId);
    if ((result & (s32)0x80000000) >= 0) return 0;
    if (result == (s32)(s32)0xE0A1086C) return 3;
    if (result == (s32)(s32)0xE0A1086D) return 4;
    if (result != (s32)(s32)0xC8A10BF0) return 5;
    return 1;
}

s32 nn::cec::MessageBox::openMessageBox(s32 titleId, s32 privateId)
{
    nn::cec::MetaInfo metaInfo;
    s32 scopedLock[1];
    nn::fnd::DateTime dateTime;
    new (scopedLock) nn::os::ScopedLock(&sCecBoxLock);
    nn::cec::suspendDaemon();
    sIsCecDaemonStopped = true;
    mTitleId = titleId;
    s32 metaResult = readMetaInfo(&metaInfo, titleId);
    if ((metaResult & (s32)0x80000000) < 0) {
        mTitleId = 0;
        close(true);
        if (sIsCecDaemonStopped) nn::cec::startDaemon(false);
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)scopedLock))->~ScopedLock();
        return metaResult;
    }
    if (metaInfo.mPrivateId != privateId) {
        mTitleId = 0;
        close(true);
        if (sIsCecDaemonStopped) nn::cec::startDaemon(false);
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)scopedLock))->~ScopedLock();
        return (s32)(s32)0xC8810BEA;
    }
    mIsInboxInfoCached = false;
    mIsOutboxInfoCached = false;
    memcpy(&mMetaInfo, &metaInfo, 0x60);
    s32 inboxResult = readBoxInfo(&mInboxInfo, &mInboxHeaders[0], mInboxBuffer, 0);
    s32 result = inboxResult;
    if ((inboxResult & (s32)0x80000000) >= 0) {
        s32 outboxResult = readBoxInfo(&mOutboxInfo, &mOutboxHeaders[0], mOutboxBuffer, 1);
        result = outboxResult;
        if ((outboxResult & (s32)0x80000000) >= 0) {
            readOutboxIndex();
            field<u8>(this, 0x1DC) = 0;
            field<u8>(this, 0x1DD) = 0;
            nn::fnd::DateTime::getNow(&dateTime);
            nn::fnd::DateTime::getParameters(&mMetaInfo.mLastAccessTime, &dateTime);
            sIsCecBoxDataChanged = true;
            (((nn::os::ScopedLock*)(nn::os::ScopedLock*)scopedLock))->~ScopedLock();
            return 0;
        }
        mTitleId = 0;
        close(true);
        if (!sIsCecDaemonStopped) goto L60;
    } else {
        mTitleId = 0;
        close(true);
        if (!sIsCecDaemonStopped) goto L60;
    }
    nn::cec::startDaemon(false);
L60:;
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)scopedLock))->~ScopedLock();
    return result;
}

s32 al::getStringLength(const char16* string)
{
    s32 i = 0;
    while (*string != 0) {
        i++;
        string = &string[1];
    }
    return i;
}

void al::StreetPassSystem::unlock()
{
    mMessageBox->closeMessageBox();
}

void nn::cec::MessageBox::closeMessageBox()
{
    close(false);
}

nn::cec::MessageId::MessageId()
{
    clear();
}

nn::cec::MessageId nn::cec::MessageBox::getMessageId(s32 boxType, s32 index)
{
    nn::cec::MessageId result;
    nn::cec::MessageHeader* messageHeader = getMessageHeader(boxType, index);
    if (messageHeader && (s32)messageHeader != -0x20) {
        nn::cec::copyMessageId(&result, &messageHeader->mMessageId);
        return result;
    }
    nn::cec::copyMessageId(&result, (nn::cec::MessageId*)"ERROR   ");
    return result;
}

sead::AudioPlayer* al::getAudioPlayer()
{
    al::SeadAudioPlayer* seadAudioPlayer = al::getSeadAudioPlayer();
    return seadAudioPlayer->mAudioPlayer;
}

void al::Se::stop(s32 fadeFrames)
{
    sead::SoundHandle* soundHandle = mSoundHandle;
    soundHandle->stop(fadeFrames);
    mHoldFrames = -1;
}

void** sead::StrTreeMap::find_0024492C(const sead::SafeString& key)
{
    s32 keyLetter;
    void** foundValue;
    sead::StrTreeMapNode* node = mRoot;
    if (node) {
    L6:;
        for (;;) {
            vcall<void>(&key, 0x8);
            const char* keyString = key.cstr();
            const char* nodeKey = node->mKey.cstr();
            if (keyString == nodeKey) break;
            const char* keyLetters = key.mStringTop;
            s32 i = 0;
            for (;;) {
                keyLetter = (s8)keyLetters[i];
                if (keyLetter == 0 && nodeKey[i] == 0) goto L29;
                if (keyLetter != 0) {
                    s32 nodeLetter = (s8)nodeKey[i];
                    if (nodeLetter == 0) break;
                    if (keyLetter >= nodeLetter) {
                        if (keyLetter > nodeLetter) break;
                        i++;
                        if (0xFFFF > i) continue;
                        goto L29;
                    }
                }
                node = node->mLeft;
            L30:;
                if (node) goto L6;
                goto L32;
            }
            node = node->mRight;
            goto L30;
        }
    L29:;
        if (node) {
            foundValue = &node->mValue;
            return foundValue;
        }
    }
L32:;
    foundValue = NULL;
    return foundValue;
}

const char* al::getMessageTagGroupName(s32 group)
{
    return al::getMessageSystem()->mProject->getTagGroupName(group);
}
