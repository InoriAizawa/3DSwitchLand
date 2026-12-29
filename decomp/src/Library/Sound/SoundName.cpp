#include "Library/Sound/SoundName.hpp"

#include "Layout/FileInfo.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/PaneMessage.hpp"
#include "Library/Math/RumbleCalculator.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/ApplicationIcon.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/TaskThread.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Rail/RailRiderNearest.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Scene/SceneTypes.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Library/Sound/S_003F39E0.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Sound/SoundArchiveAccessor.hpp"
#include "Library/Sound/StageSe.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerVelocityGet.hpp"
#include "Raw.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/ProductSequence.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include <stdarg.h>

extern s32 sTaskThreadGuard;
extern nn::cfg::ApplicationIcon sApplicationIcon;
extern nw::snd::internal::TaskThread sTaskThread;

s32 al::getSoundId(const sead::SafeString& name)
{
    al::SoundArchiveAccessor* sSoundArchiveAccessor2 = sSoundArchiveAccessor;
    return sSoundArchiveAccessor2->getSoundId(name);
}

const char* al::getSoundName(s32 soundId)
{
    al::SoundArchiveAccessor* sSoundArchiveAccessor2 = sSoundArchiveAccessor;
    return sSoundArchiveAccessor2->getSoundName(soundId);
}

bool rp::setStageSeType(s32 type)
{
    s32 isSet;
    if (al::getSceneObjHolder() && al::isExistSceneAudio()) {
        al::SceneAudio* sceneAudio = al::getSceneAudio();
        al::StageSe* stageSe = sceneAudio->mStageSe;
        if (stageSe) {
            stageSe->mType = type;
            isSet = 1;
            return isSet;
        }
    }
    isSet = 0;
    return isSet;
}

bool MasterVolume::isSilent(s32 index)
{
    return mFaders.unsafeAt(index)->mVolume == 0.0f ? 1 : 0;
}

nw::snd::internal::TaskThread* nw::snd::internal::TaskThread::getInstance()
{
    if ((sTaskThreadGuard & 1) == 0 && __cxa_guard_acquire(&sTaskThreadGuard)) {
        sTaskThread.mThread.mHandle = 0;
        sTaskThread.mThread.mCanFinalize = true;
        sTaskThread.mLock.mLock = 0;
        sTaskThread.mLock.mOwner = 0;
        sTaskThread.mLock.mLockCount = -1;
        sTaskThread.mIsFinishing = false;
        sTaskThread.mIsCreated = false;
    }
    return &sTaskThread;
}

bool rp::isExistSoundSystem()
{
    s32 rootTask = (s32)al::getApplication();
    if (rootTask != 0) {
        rootTask = (s32)((Application*)rootTask)->getRootTask();
        if (rootTask != 0) {
            rootTask = field<s32>(rootTask, 0x1AC);
            if (rootTask != 0) rootTask = 1;
        }
    }
    return rootTask;
}

void al::updateCameraVelocityOffset(f32* offset, const sead::Vector3f& dir, f32 maxOffset)
{
    sead::Vector3f playerDir;
    f32 newOffset;
    playerDir = *&sead::Vector3f::ez;
    al::normalizeOrFront(&playerDir, *rp::getPlayerVelocity());
    f32 dot = playerDir.x * dir.x + playerDir.y * dir.y + playerDir.z * dir.z;
    f32 absDot = !(dot > 0.0f) ? -dot : dot;
    if (absDot >= 0.1f) {
        f32 oldOffset = *offset;
        newOffset = 0.0f < dot ? oldOffset + 4.0f : oldOffset - 4.0f;
    } else {
        f32 stoppedOffset = *offset;
        f32 absOffset = stoppedOffset;
        if (!(stoppedOffset > 0.0f)) absOffset = -absOffset;
        if (absOffset < 4.0f) {
            *offset = 0.0f;
            goto L30;
        }
        newOffset = stoppedOffset >= 4.0f ? stoppedOffset - 4.0f : stoppedOffset + 4.0f;
    }
    *offset = newOffset;
L30:;
    f32 clampedOffset = *offset;
    if (clampedOffset < -maxOffset) {
        clampedOffset = -maxOffset;
    } else if (clampedOffset > maxOffset) {
        clampedOffset = maxOffset;
    }
    *offset = clampedOffset;
}

bool rp::isEulaAgreed()
{
    s32 agreedVersion[1];
    s32 r5;
    s32 v7;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 result = nn::cfg::ipcGetConfigInfoBlk2(agreedVersion, 4, 0xD0000);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    s32 v5 = 1;
    if (tls() != sApplicationIconLock.mOwner) {
        do {
            s32 v6 = ldrex((s32)&sApplicationIconLock);
            if (v6 <= 0) {
                clrex();
                v5 = 0;
                break;
            }
            v7 = strex(-v6, (s32)&sApplicationIconLock);
        } while (v7 != 0);
        if (v5 != 0) {
            sApplicationIconLock.mOwner = tls();
        } else {
            sApplicationIconLock.enterImplWithoutBarrier();
        }
    }
    data_003F39E0 = (S_003F39E0*)((u8*)data_003F39E0 + 0x1);
    if ((nn::cfg::readApplicationIcon(&sApplicationIcon) & (s32)0x80000000) >= 0) {
        u8 eulaVersionLow = sApplicationIcon.mEulaVersionLow;
        u8 eulaVersionHigh = sApplicationIcon.mEulaVersionHigh;
        s32 v11 = (s32)((u8*)data_003F39E0 + -0x1);
        data_003F39E0 = (S_003F39E0*)v11;
        if (v11 == 0) {
            sApplicationIconLock.mOwner = 0;
            do {
                v12 = ldrex((s32)&sApplicationIconLock);
                v13 = strex(-v12, (s32)&sApplicationIconLock);
            } while (v13 != 0);
            if (-v12 > 1) v14 = svc<0x22, 0x3f>(v15, sAddressArbiter, (s32)&sApplicationIconLock, 0, 1, (s32)&sApplicationIconLock, eulaVersionLow);
        }
        if (field<u16>(agreedVersion, 0x0) >= (u32)(eulaVersionLow | eulaVersionHigh << 8)) return true;
    } else {
        s32 v16 = (s32)((u8*)data_003F39E0 + -0x1);
        data_003F39E0 = (S_003F39E0*)v16;
        if (v16 == 0) {
            sApplicationIconLock.mOwner = 0;
            do {
                v17 = ldrex((s32)&sApplicationIconLock);
                v18 = strex(-v17, (s32)&sApplicationIconLock);
            } while (v18 != 0);
            if (-v17 > 1) v19 = svc<0x22, 0x3f>(v20, sAddressArbiter, (s32)&sApplicationIconLock, 0, 1, (s32)&sApplicationIconLock, r5);
        }
    }
    return false;
}

bool rp::isEulaDisagreed()
{
    return getGameDataHolder()->mCommonData->isFlagOn("EULA\224\361\223\257\210\323" /* EULA非同意 */);
}

bool rp::isStreetPassRestrictedByParentalControl()
{
    s32 parentalControl[48];
    s32 result = nn::cfg::ipcGetConfigInfoBlk2(parentalControl, 0xC0, 0xC0000);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    return (u32)(field<s32>(parentalControl, 0x0) & 32) >> 5;
}

void setExistStreetPassBox(bool isExist)
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    gameDataHolder->mCommonData->setFlag("\202\267\202\352\202\277\202\252\202\242BOX\221\266\215\335" /* すれちがいBOX存在 */, isExist);
}

bool rp::isEmptyAllFiles()
{
    bool isEmptyFile;
    s32 fileIndex = 0;
    for (;;) {
        isEmptyFile = getGameDataHolder()->getFile(fileIndex)->isEmpty();
        if (!isEmptyFile) break;
        fileIndex++;
        if (fileIndex >= 3) {
            isEmptyFile = true;
            break;
        }
    }
    return isEmptyFile;
}

bool rp::isSaveDataAccessSuccess()
{
    return (u32)alProjectInterface::getSystemKit()->mSaveDataDirector->getLastResult() >> 0x1F ^ 1;
}

void rp::setGuideLineMessage(al::LayoutActor* layout, const char* paneName, const char* messageLabel)
{
    al::MessageHolder* messageHolder = rp::getSystemMessage("GuideLine");
    rp::setPaneMessageRecursive(al::getPane(layout, paneName), messageHolder, messageLabel);
}

s32 sead::appendWithFormat(sead::WBufferedSafeString* string, const char16* format, ...)
{
    const char16* stringTop = string->mStringTop;
    s32 length = string->calcLength();
    const char16* writeTop = &stringTop[length];
    s32 remainSize = string->mBufferSize - length;
    va_list args;
    va_start(args, format);
    s32 writtenLength = vswprintf(writeTop, remainSize, format, args);
    va_end(args);
    if (writtenLength < 0 || writtenLength >= remainSize) {
        writtenLength = remainSize - 1;
        ((char16*)writeTop)[remainSize - 1] = 0;
    }
    return writtenLength + length;
}

s32 sead::WBufferedSafeString::formatV(const char16* format, va_list args)
{
    const char16* stringTop = mStringTop;
    s32 bufferSize = mBufferSize;
    s32 length = vswprintf(stringTop, bufferSize, format, args);
    if (length < 0 || length >= bufferSize) {
        length = bufferSize - 1;
        ((char16*)stringTop)[bufferSize - 1] = 0;
    }
    return length;
}

void rp::requestCaptureByScene(ProductSequence* productSequence, al::Scene* scene)
{
    al::ScreenCaptureExecutor* softResetCounter = (al::ScreenCaptureExecutor*)productSequence->mSoftResetCounter;
    if ((s32)softResetCounter <= 0) {
        bool isFirstStepStop = scene->isFirstStepStop();
        if (isFirstStepStop) {
            productSequence->mScreenCaptureExecutor->requestCaptureUpper(true);
            return;
        }
        bool isStop = scene->isStop();
        softResetCounter = productSequence->mScreenCaptureExecutor;
        s32 isDraw = isStop ? 1 : 0;
        softResetCounter->mIsDrawUpperMain = isDraw;
        softResetCounter->mIsDrawUpperSub = isDraw;
    }
}
