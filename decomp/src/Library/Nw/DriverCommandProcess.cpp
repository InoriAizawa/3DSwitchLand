#include "Library/Nw/DriverCommandProcess.hpp"

#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/DspAdpcmParam.hpp"
#include "Library/Nn/SndSoftwareReverb.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/DisposeCallback.hpp"
#include "Library/Nw/DriverCommand/DriverCommandId.hpp"
#include "Library/Nw/HardwareManager.hpp"
#include "Library/Nw/HardwareManagerEffect.hpp"
#include "Library/Nw/MmlSequenceTrackAllocator.hpp"
#include "Library/Nw/MultiVoiceManagerDestroy.hpp"
#include "Library/Nw/PlayerHeapDataManager.hpp"
#include "Library/Nw/SequenceMute.hpp"
#include "Library/Nw/SequenceNoteOnCallback.hpp"
#include "Library/Nw/SequenceSoundPlayerControl.hpp"
#include "Library/Nw/SequenceTrack.hpp"
#include "Library/Nw/SoundArchiveLoaderItem.hpp"
#include "Library/Nw/StreamHeaderLoadTask.hpp"
#include "Library/Nw/StreamSoundPlayer.hpp"
#include "Library/Nw/StreamSoundPlayerPrepare.hpp"
#include "Library/Nw/TaskManagerExecute.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Nw/WaveSoundCallback.hpp"
#include "Library/Nw/WaveSoundPlayer.hpp"
#include "Library/Sead/AudioInitializer.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sound/AudioEffect.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void nw::snd::internal::TaskManager::waitForTask()
{
    mIsWaitCanceled = false;
    do {
        nw::snd::internal::Task* nextTask = getNextTask(2, false);
        if (!nextTask) {
            nextTask = getNextTask(1, false);
            if (!nextTask) {
                nextTask = getNextTask(0, false);
                if (!nextTask) goto L21;
            }
        }
        if (nextTask) break;
    L21:;
    } while (!mIsWaitCanceled && mQueue.dequeue() != 0);
}

nw::snd::internal::TaskManager::~TaskManager()
{
    mQueue.finalize();
    mQueue.~BlockingQueue();
}

void nw::snd::internal::ThreadStack::clear()
{
    mAddress = 0;
    mSize = 0;
}

nw::snd::internal::ThreadStack::~ThreadStack()
{
    clear();
}

nw::snd::internal::LoadItemInfo::LoadItemInfo()
{
    mItemId = -1;
    mAddress = NULL;
}

// Carries out a list of commands on the sound thread; what mArgs holds depends on the command.
void nw::snd::internal::processDriverCommands(nw::snd::internal::DriverCommand* command)
{
    s32 i;
    nw::snd::internal::driver::SequenceTrack* track;
    nw::snd::internal::driver::DisposeCallbackManager* instance;
    nw::snd::internal::driver::DisposeCallbackManager* instance3;
    nw::snd::internal::driver::DisposeCallbackManager* instance5;
    nw::snd::internal::driver::MultiVoiceManager* instance7;
    nw::snd::internal::TaskManager* instance9;
    nw::snd::internal::driver::BasicSoundPlayer* player;
    s32 v;
    nw::snd::internal::driver::BasicSoundPlayer* player2;
    nw::snd::internal::driver::BasicSoundPlayer* player3;
    s32 v4;
    nw::snd::internal::driver::BasicSoundPlayer* player4;
    nw::snd::internal::driver::BasicSoundPlayer* player5;
    nw::snd::internal::DriverCommand* current = command;
    if (current) {
        do {
            switch (current->mId) {
            case cDriverCommandId_Reply:
                player = current->mPlayer;
                v = 1;
                break;
            case cDriverCommandId_PlayerInitialize:
                player2 = current->mPlayer;
                player2->initialize();
                player = (nw::snd::internal::driver::BasicSoundPlayer*)current->mArgs[0];
                v = 1;
                break;
            case cDriverCommandId_PlayerFinalize:
                player3 = current->mPlayer;
                v4 = field<s32>(field<s32>(player3, 0x0), 0xC);
                goto L55;
            case cDriverCommandId_PlayerStart:
                player3 = current->mPlayer;
                v4 = field<s32>(field<s32>(player3, 0x0), 0x10);
                goto L55;
            case cDriverCommandId_PlayerStop:
                if (field<u8>(current, 0x14) != 0) current->mPlayer->mVolume = 0.0f;
                player4 = current->mPlayer;
                player4->stop();
                goto L222;
            case cDriverCommandId_PlayerPause:
                player5 = current->mPlayer;
                player5->pause(field<s8>(current, 0x14));
                goto L222;
            case cDriverCommandId_PlayerParam:
                current->mPlayer->mVolume = flt(current->mArgs[0]);
                current->mPlayer->mPitch = flt(current->mArgs[1]);
                current->mPlayer->mPan = flt(current->mArgs[2]);
                current->mPlayer->mSurroundPan = flt(current->mArgs[3]);
                current->mPlayer->mLpfFreq = flt(current->mArgs[4]);
                current->mPlayer->setBiquadFilter(current->mArgs[5], flt(current->mArgs[6]));
                i = 0;
                current->mPlayer->mMainSend = flt(current->mArgs[7]);
                for (;;) {
                    current->mPlayer->setFxSend((u8)i, flt(current->mArgs[i + 8]));
                    i++;
                    if (i >= 2) goto L222;
                }
            case cDriverCommandId_PlayerPanMode:
                current->mPlayer->mPanMode = field<u8>(current, 0x14);
                goto L222;
            case cDriverCommandId_PlayerPanCurve:
                current->mPlayer->mPanCurve = field<u8>(current, 0x15);
                goto L222;
            case cDriverCommandId_PlayerFrontBypass:
                current->mPlayer->mIsFrontBypass = field<u8>(current, 0x14);
                goto L222;
            case cDriverCommandId_SequenceSetup:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setup((nw::snd::internal::driver::MmlSequenceTrackAllocator*)current->mArgs[0], current->mArgs[1], (nw::snd::internal::SequenceNoteOnCallback*)current->mArgs[2]);
                goto L222;
            case cDriverCommandId_SequencePrepare:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->prepare((void*)current->mArgs[0], current->mArgs[1], (void**)&current->mArgs[2], 4, field<s8>(current, 0x2C));
                goto L222;
            case cDriverCommandId_SequenceSkip:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->skip((u8)current->mArgs[0], current->mArgs[1]);
                goto L222;
            case cDriverCommandId_SequenceTempoRatio:
                field<f32>(current->mPlayer, 0x60) = flt(current->mArgs[0]);
                goto L222;
            case cDriverCommandId_SequenceChannelPriority:
                field<u8>(current->mPlayer, 0x71) = current->mArgs[0];
                goto L222;
            case cDriverCommandId_SequenceReleasePriorityFix:
                field<u8>(current->mPlayer, 0x58) = field<s8>(current, 0x14);
                goto L222;
            case cDriverCommandId_SequenceUserProc:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setUserProcCallback((void*)current->mArgs[0], current->mArgs[1]);
                goto L222;
            case cDriverCommandId_SequenceVariable:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setLocalVariable(current->mArgs[1], (s16)current->mArgs[2]);
                goto L222;
            case cDriverCommandId_SequenceGlobalVariable:
                nw::snd::internal::driver::SequenceSoundPlayer::setGlobalVariable(current->mArgs[1], (s16)current->mArgs[2]);
                goto L222;
            case cDriverCommandId_SequenceTrackVariable:
                track = ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->getTrack(current->mArgs[0]);
                if (!track) goto L222;
                track->setVariable(current->mArgs[1], (s16)current->mArgs[2]);
                goto L222;
            case cDriverCommandId_SequenceTrackMute:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setTrackMute(current->mArgs[0], (SequenceMute)(u8)current->mArgs[1]);
                goto L222;
            case cDriverCommandId_SequenceTrackSilence:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setTrackSilence(current->mArgs[0], field<s8>(current, 0x18), current->mArgs[2]);
                goto L222;
            case cDriverCommandId_SequenceTrackVolume:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setTrackVolume(current->mArgs[0], flt(current->mArgs[1]));
                goto L222;
            case cDriverCommandId_SequenceTrackPitch:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setTrackPitch(current->mArgs[0], flt(current->mArgs[1]));
                goto L222;
            case cDriverCommandId_SequenceTrackPan:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setTrackPan(current->mArgs[0], flt(current->mArgs[1]));
                goto L222;
            case cDriverCommandId_SequenceTrackSurroundPan:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setTrackSurroundPan(current->mArgs[0], flt(current->mArgs[1]));
                goto L222;
            case cDriverCommandId_SequenceTrackLpfFreq:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setTrackLpfFreq(current->mArgs[0], flt(current->mArgs[1]));
                goto L222;
            case cDriverCommandId_SequenceTrackPanRange:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setTrackPanRange(current->mArgs[0], flt(current->mArgs[1]));
                goto L222;
            case cDriverCommandId_SequenceTrackModDepth:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setTrackModDepth(current->mArgs[0], flt(current->mArgs[1]));
                goto L222;
            case cDriverCommandId_SequenceTrackModSpeed:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setTrackModSpeed(current->mArgs[0], flt(current->mArgs[1]));
                goto L222;
            case cDriverCommandId_SequenceTrackBiquadFilter:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setTrackBiquadFilter(current->mArgs[0], current->mArgs[1], flt(current->mArgs[2]));
                goto L222;
            case cDriverCommandId_SequenceTrackBankIndex:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setTrackBankIndex(current->mArgs[0], current->mArgs[1]);
                goto L222;
            case cDriverCommandId_SequenceTrackTranspose:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setTrackTranspose(current->mArgs[0], field<s8>(current, 0x18));
                goto L222;
            case cDriverCommandId_SequenceTrackVelocityRange:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setTrackVelocityRange(current->mArgs[0], flt(current->mArgs[1]));
                goto L222;
            case cDriverCommandId_WavePrepare:
                ((nw::snd::internal::driver::WaveSoundPlayer*)current->mPlayer)->prepare((void*)current->mArgs[0], current->mArgs[1], (u8)current->mArgs[2], current->mArgs[3], (nw::snd::internal::WaveSoundCallback*)current->mArgs[4], current->mArgs[5], field<s8>(current, 0x2C));
                goto L222;
            case cDriverCommandId_WaveChannelPriority:
                field<u8>(current->mPlayer, 0x5B) = current->mArgs[0];
                goto L222;
            case cDriverCommandId_WaveReleasePriorityFix:
                field<u8>(current->mPlayer, 0x59) = field<s8>(current, 0x14);
                goto L222;
            case cDriverCommandId_StreamSetup:
                ((nw::snd::internal::driver::StreamSoundPlayer*)current->mPlayer)->setup((nw::snd::internal::driver::StreamBufferPool*)current->mArgs[0], current->mArgs[1], field<u16>(current, 0x1C));
                goto L222;
            case cDriverCommandId_StreamPrepare:
                ((nw::snd::internal::driver::StreamSoundPlayer*)current->mPlayer)->prepare((u8)current->mArgs[4], current->mArgs[5], (void*)current->mArgs[0], current->mArgs[1], (nw::snd::SoundArchive*)current->mArgs[2], current->mArgs[3]);
                goto L222;
            case cDriverCommandId_StreamHeaderLoaded:
                ((nw::snd::internal::driver::StreamSoundPlayer*)current->mPlayer)->onHeaderLoaded((nw::snd::internal::StreamDataInfo*)current->mArgs, (nw::snd::internal::driver::StreamTrackInfo*)&current->mArgs[14], (nn::snd::DspAdpcmParam*)&current->mArgs[19], (nn::snd::AdpcmContext*)&current->mArgs[95], current->mArgs[107], current->mArgs[108], current->mArgs[109], field<u16>(current, 0x1CC));
                goto L222;
            case cDriverCommandId_StreamDataLoaded:
                ((nw::snd::internal::driver::StreamSoundPlayer*)current->mPlayer)->onBlockLoaded(current->mArgs[0], current->mArgs[1], current->mArgs[2], field<s8>(current, 0x20), field<s8>(current, 0x21));
                goto L222;
            case cDriverCommandId_StreamTrackVolume:
                ((nw::snd::internal::driver::StreamSoundPlayer*)current->mPlayer)->setTrackVolume(current->mArgs[0], flt(current->mArgs[1]));
                goto L222;
            case cDriverCommandId_StreamTrackPan:
                ((nw::snd::internal::driver::StreamSoundPlayer*)current->mPlayer)->setTrackPan(current->mArgs[0], flt(current->mArgs[1]));
                goto L222;
            case cDriverCommandId_StreamTrackSurroundPan:
                ((nw::snd::internal::driver::StreamSoundPlayer*)current->mPlayer)->setTrackSurroundPan(current->mArgs[0], flt(current->mArgs[1]));
                goto L222;
            case cDriverCommandId_InvalidateData:
                instance = nw::snd::internal::driver::DisposeCallbackManager::getInstance();
                instance->dispose(current->mPlayer, current->mArgs[0]);
                goto L222;
            case cDriverCommandId_RegisterDisposeCallback:
                instance3 = nw::snd::internal::driver::DisposeCallbackManager::getInstance();
                instance3->registerDisposeCallback((nw::snd::internal::driver::DisposeCallback*)current->mPlayer);
                goto L222;
            case cDriverCommandId_UnregisterDisposeCallback:
                instance5 = nw::snd::internal::driver::DisposeCallbackManager::getInstance();
                instance5->unregisterDisposeCallback((nw::snd::internal::driver::DisposeCallback*)current->mPlayer);
                goto L222;
            case cDriverCommandId_AppendEffect:
                if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
                sHardwareManager.appendEffect(field<u8>(current, 0x10), (nw::snd::FxBase*)current->mArgs[0]);
                goto L222;
            case cDriverCommandId_SetDelay:
                if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
                sHardwareManager.setDelay(field<u8>(current, 0x10), (nn::snd::SoftwareDelay*)current->mArgs[0]);
                goto L222;
            case cDriverCommandId_SetReverb:
                if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
                sHardwareManager.setReverb(field<u8>(current, 0x10), (nn::snd::SoftwareReverb*)current->mArgs[0]);
                goto L222;
            case cDriverCommandId_ClearEffects:
                if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
                sHardwareManager.clearEffects(field<u8>(current, 0x10), current->mArgs[1]);
                goto L222;
            case cDriverCommandId_VoiceSync:
                instance7 = nw::snd::internal::driver::MultiVoiceManager::getInstance();
                instance7->requestSync((s32)current->mPlayer);
                goto L222;
            case cDriverCommandId_SequencePlayerHeapDataManager:
                ((nw::snd::internal::driver::SequenceSoundPlayer*)current->mPlayer)->setPlayerHeapDataManager((nw::snd::internal::PlayerHeapDataManager*)current->mArgs[0]);
                goto L222;
            case cDriverCommandId_WavePlayerHeapDataManager:
                ((nw::snd::internal::driver::WaveSoundPlayer*)current->mPlayer)->setPlayerHeapDataManager((nw::snd::internal::PlayerHeapDataManager*)current->mArgs[0]);
                goto L222;
            case cDriverCommandId_AppendSequenceLoadTask: case cDriverCommandId_AppendWaveLoadTask:
                instance9 = nw::snd::internal::TaskManager::getInstance();
                instance9->appendTask((nw::snd::internal::Task*)current->mPlayer, 1);
                goto L222;
            case 0: case 1: case 41: default:
                goto L222;
            }
            field<u8>(player, 0x0) = v;
            goto L222;
        L55:;
            ((void (*)(s32))v4)((s32)player3);
        L222:;
            current = current->mNext;
        } while (current);
    }
}
