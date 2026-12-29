#include "Library/Sound/SeadAudioPlayerParts.hpp"

#include "Library/Nw/Sound3DManager.hpp"
#include "Library/Nw/SoundThreadInstance.hpp"
#include "Library/Sead/Audio3DMgr.hpp"
#include "Library/Sead/AudioInitializer/SoundArchiveSource.hpp"
#include "Library/Sead/AudioInitializerBase.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sead/AudioPlayerBase.hpp"
#include "Library/Sead/AudioPlayerCtr.hpp"
#include "Library/Sead/AudioSystemArg.hpp"
#include "Library/Sead/TickTime.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Library/Sound/SeadAudioPlayerLoadSound.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003D64B0[];
extern u8 data_003D70B0[];
extern u8 data_003D7778[];
extern f32 data_003E2AD0;

bool al::SeadAudioPlayer::loadItem(s32 itemId, s32 loadFlag)
{
    return ((s32 (*)(s32, s32, s32))mLoadSoundFunc)((s32)this, itemId, loadFlag);
}

void al::SeadAudioPlayer::initialize(s32 a1)
{
    void* audioDataMgr = operator new(0x24);
    if (audioDataMgr) {
        field<s32>(audioDataMgr, 0x0) = 0;
        field<s32>(audioDataMgr, 0x4) = 0;
        field<s32>(audioDataMgr, 0x8) = 0;
        field<s32>(audioDataMgr, 0xC) = 0;
        field<s32>(audioDataMgr, 0x10) = 0;
        field<s32>(audioDataMgr, 0x14) = 0;
        field<s32>(audioDataMgr, 0x18) = 0;
        field<s32>(audioDataMgr, 0x1C) = 0;
        field<s32>(audioDataMgr, 0x20) = 0;
        new (audioDataMgr) sead::AudioInitializer();
        field<s32>(audioDataMgr, 0x0) = (s32)data_003D7778;
    }
    mAudioInitializer = (sead::AudioInitializer*)audioDataMgr;
    ((sead::AudioInitializer*)audioDataMgr)->setRomFileArchive(*(sead::SafeString*)a1);
    mAudioInitializer->mExtraStreamBufferSize = 0x46000;
    mAudioSystemArg->mInitializer = mAudioInitializer;
    sead::AudioPlayerCtr* audioPlayer = new sead::AudioPlayerCtr();
    mAudioPlayer = (sead::AudioPlayer*)audioPlayer;
    mAudioSystemArg->mAudioPlayer = (sead::AudioPlayerBase*)audioPlayer;
    mAudioSystemArg->addModule(mAudio3DMgr);
    sead::TickTime tickTime;
    s32 randomSkipNum = tickTime.mTickLow & 7;
    for (s32 i = 0; (u32)randomSkipNum > (u32)i; i++) {
        nw::snd::internal::Util::calcRandom();
    }
    mIsInitialized = true;
}

al::SeadAudioPlayer::SeadAudioPlayer()
{
    unk4 = (s32)data_003D64B0;
    mAudioInitializer = NULL;
    mAudioSystemArg = NULL;
    mAudio3DMgr = NULL;
    mHeapCtrl = NULL;
    mIsInitialized = false;
    mLoadSoundFunc = (void*)&al::loadSeadSound;
    mAudioSystemArg = new sead::AudioSystemArg();
    void* p2 = operator new(0x18);
    if (p2) {
        field<s32>(p2, 0x0) = 0;
        field<s32>(p2, 0x4) = 0;
        field<s32>(p2, 0x8) = 0;
        field<s32>(p2, 0xC) = 0;
        field<s32>(p2, 0x10) = 0;
        field<s32>(p2, 0x14) = 0;
        new (p2) sead::Audio3DMgr();
        field<s32>(p2, 0x0) = (s32)data_003D70B0;
    }
    mAudio3DMgr = (sead::Audio3DMgr*)p2;
    ((sead::Audio3DMgr*)p2)->setSonicVelocity(data_003E2AD0 * 100.0f * 0.033333335f);
}

void sead::Audio3DMgr::setSonicVelocity(f32 velocity)
{
    mManager->mSonicVelocity = velocity;
}

void sead::AudioSystemArg::addModule(void* module)
{
    mModuleList.insertFront((sead::ListNode*)((u8*)module + mModuleListOffset));
    mModuleNum++;
}

void sead::AudioInitializer::setRomFileArchive(const sead::SafeString& path)
{
    mArchivePath.mStringTop = path.mStringTop;
    mSource = cSoundArchiveSource_RomFile;
}
