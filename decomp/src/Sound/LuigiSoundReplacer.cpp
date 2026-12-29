#include "Sound/LuigiSoundReplacer.hpp"

#include "Enemy/GessoUpdateVelocity.hpp"
#include "Library/Model/ModelKeeperJointMtx.hpp"
#include "Library/Nw/PlayerSoundBank.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Raw.hpp"
#include "Types.hpp"

LuigiSoundReplacer::LuigiSoundReplacer()
{
    mStartInfos[0].mBankIds[0] = 0x3000001;
    mStartInfos[0].mEnableFlag = 16;
    mStartInfos[1].mBankIds[0] = 0x3000001 | 0x3000001 >> 0x16;
    mStartInfos[1].mEnableFlag = 16;
    mStartInfos[2].mEnableFlag = 16;
    mStartInfos[2].mBankIds[0] = 0x3000016;
    mStartInfos[3].mEnableFlag = 16;
    mStartInfos[3].mBankIds[0] = (16 >> 3) + 0x3000016;
}

LuigiSoundReplacer::~LuigiSoundReplacer()
{

}

// A sound that uses one of Mario's sound banks gets Luigi's bank instead.
void LuigiSoundReplacer::replace(al::SoundReplaceTarget* sound)
{
    s32 soundInfo[8];
    if (rp::isPlayerVoiceId(vcall<s32>(sound, 0xC))) {
        field<s32>(soundInfo, 0x0) = 0;
        field<u8>(soundInfo, 0x18) = 0;
        field<s32>(soundInfo, 0x14) = 0;
        field<u8>(soundInfo, 0x19) = 0;
        field<s32>(soundInfo, 0x4) = -1;
        field<s32>(soundInfo, 0x8) = -1;
        field<s32>(soundInfo, 0xC) = -1;
        field<s32>(soundInfo, 0x10) = -1;
        al::SeadAudioPlayer* seadAudioPlayer = al::getSeadAudioPlayer();
        sead::AudioPlayer* audioPlayer = seadAudioPlayer->mAudioPlayer;
        s32 soundId = vcall<s32>(sound, 0x10);
        vcall<void>(audioPlayer, 0x40, (s32)soundInfo, soundId);
        s32 bankId = field<s32>(soundInfo, 0x4);
        s32 bankIndex = 0;
        while (sPlayerSoundBanks[bankIndex].mMarioBankId != bankId) {
            bankIndex++;
            if (bankIndex >= 4) return;
        }
        vcall<void>(sound, 0x8, (s32)&mStartInfos[bankIndex]);
    }
}
