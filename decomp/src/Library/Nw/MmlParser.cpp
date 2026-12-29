#include "Library/Nw/ChannelStart.hpp"
#include "Library/Nw/EnvStatus.hpp"
#include "Library/Nw/LfoTarget.hpp"
#include "Library/Nw/MmlParser.hpp"
#include "Library/Nw/NoteOnInfo.hpp"
#include "Library/Nw/SequenceCallStack.hpp"
#include "Library/Nw/SequenceMute.hpp"
#include "Library/Nw/SequenceSoundPlayerControl.hpp"
#include "Library/Nw/SequenceSoundPlayerTrack.hpp"
#include "Library/Nw/SequenceTrack.hpp"
#include "Library/Nw/SoundThreadInstance.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern nw::snd::internal::driver::NoteOnInfo sSequenceTrackNoteOnInfo;
extern u8 data_003B0904[];
extern bool sIsPrintVarEnabled;

void nw::snd::internal::driver::SequenceTrack::releaseAllChannels(s32 release)
{
    updateChannelParam();
    nw::snd::internal::driver::Channel* channelList = mChannelList;
    while (channelList) {
        bool isActive = channelList->mIsActive;
        if (isActive) isActive = true;
        if (isActive) {
            if (release >= 0) channelList->mEnvelope.setRelease((u8)release);
            channelList->noteOff();
        }
        channelList = channelList->mNext;
    }
}

void nw::snd::internal::driver::SequenceTrack::open()
{
    mIsNoteFinishWait = false;
    mCallStackDepth = 0;
    mWait = 0;
    mIsOpened = true;
}

nw::snd::internal::driver::Channel* nw::snd::internal::driver::SequenceTrack::noteOn(s32 key, s32 velocity, s32 length, bool isTie)
{
    nw::snd::internal::driver::NoteOnInfo noteOnInfo;
    s32 currentVolume;
    nw::snd::internal::driver::Channel* newChannel;
    u8 playerPriority;
    u8 priority;
    nw::snd::internal::driver::Channel* channelList = NULL;
    u8* p = &mPlayer->mMainVolume;
    nw::snd::internal::driver::Channel* channel = (nw::snd::internal::driver::Channel*)isTie;
    s32 v = 0;
    nw::snd::internal::driver::Channel* channel2 = channelList;
    s32 scaledVelocity = mVelocityRange * velocity;
    s32 v3 = (s32)((join((s32)channelList, scaledVelocity) + (s64)(s32)(s32)0x81020409 * scaledVelocity) >> 32);
    if ((u32)(s32)channel != (u32)v) {
        channelList = mChannelList;
        channel = channelList;
        v = 0;
    }
    s32 noteVelocity = (v3 >> 6) - (v3 >> 0x1F);
    if ((u32)(s32)channel != (u32)v) {
        channelList->mKey = key;
        f32 volume = (f32)noteVelocity * 0.007874016f;
        channelList->mInitVolume = volume * volume;
    }
    if (!mIsMonophonic) {
        if (channelList) goto L63;
    } else {
        channelList = mChannelList;
        if (channelList) {
            if (channelList->mEnvelope.mStatus != cEnvStatus_Release) {
                channelList->mKey = key;
                f32 volume2 = (f32)noteVelocity * 0.007874016f;
                channelList->mInitVolume = volume2 * volume2;
                channelList->mLength = length;
                goto L63;
            }
            channelList->stop();
        }
    }
    copy<5>(&noteOnInfo, (void*)&sSequenceTrackNoteOnInfo);
    copy<3>(&noteOnInfo.mPriority, (void*)data_003B0904);
    noteOnInfo.mProgramNo = mProgramNo;
    noteOnInfo.mKey = key;
    noteOnInfo.mVelocity = noteVelocity;
    noteOnInfo.mLength = !isTie ? length : -1;
    noteOnInfo.mInitPan = mInitPan;
    playerPriority = p[1];
    priority = mPriority;
    noteOnInfo.mChannelCallbackArg = this;
    noteOnInfo.mPriority = playerPriority + priority;
    newChannel = mPlayer->noteOn(mBankIndex, &noteOnInfo);
    channelList = newChannel;
    if (!channelList) return newChannel;
    if (channelList->mKeyGroup != 0) {
        nw::snd::internal::driver::Channel* channelList2 = mChannelList;
        while (channelList2) {
            if (channelList2->mKeyGroup == channelList->mKeyGroup) {
                channelList2->mEnvelope.setRelease(0x7E);
                channelList2->noteOff();
            }
            channelList2 = channelList2->mNext;
        }
    }
    channelList->mNext = mChannelList;
    mChannelList = channelList;
L63:;
    u8 attack = mAttack;
    if (attack <= 0x7F) channelList->mEnvelope.setAttack(attack);
    u8 decay = mDecay;
    if (decay <= 0x7F) channelList->mEnvelope.setDecay(decay);
    u8 sustain = mSustain;
    if (sustain <= 0x7F) channelList->mEnvelope.mSustain = sustain;
    u8 release = mRelease;
    if (release <= 0x7F) channelList->mEnvelope.setRelease(release);
    s16 envelopeHold = mEnvelopeHold;
    if (envelopeHold <= 0x7F) channelList->mEnvelope.setHold(envelopeHold);
    f32 sweepPitch = mSweepPitch;
    if (mIsPortamento) sweepPitch = (f32)(mPortamentoKey - key) + sweepPitch;
    u8 portamentoTime = mPortamentoTime;
    if (portamentoTime != 0) {
        s32 portamentoFrame = toInt((!(sweepPitch >= 0.0f) ? -sweepPitch : sweepPitch) * (f32)(portamentoTime * portamentoTime)) >> 5;
        channelList->setSweepParam(sweepPitch, portamentoFrame * 5, true);
    } else {
        channelList->setSweepParam(sweepPitch, length, false);
    }
    mPortamentoKey = key;
    bool isSilence = mIsSilence;
    u8* silenceVolume = &channelList->mSilenceVolumeFrom;
    if (isSilence) isSilence = true;
    u16 silenceCounter = field<u16>(silenceVolume, 0x4);
    u16 silenceFrame = field<u16>(silenceVolume, 0x2);
    s32 targetVolume = !isSilence ? 0xFF : 0;
    if (silenceCounter >= silenceFrame) {
        currentVolume = silenceVolume[1];
    } else {
        u8 originVolume = *silenceVolume;
        currentVolume = (u8)((silenceVolume[1] - originVolume) * silenceCounter / silenceFrame + originVolume);
    }
    *silenceVolume = currentVolume;
    silenceVolume[1] = targetVolume;
    field<u16>(silenceVolume, 0x2) = 0;
    field<u16>(silenceVolume, 0x4) = (s32)channel2;
    channelList->mIsReleasePriorityFix = mPlayer->mIsReleasePriorityFix;
    channelList->mPanMode = mPlayer->mPanMode;
    channelList->mPanCurve = mPlayer->mPanCurve;
    channelList->mVoice->setFrontBypass(mIsFrontBypass);
    newChannel = channelList;
    return newChannel;
}

void nw::snd::internal::driver::SequenceTrack::setPan(f32 pan)
{
    mExtPan = pan;
}

void nw::snd::internal::driver::SequenceTrack::setMute(SequenceMute mute)
{
    if (mute != cSequenceMute_Off) {
        if (mute == cSequenceMute_NoStop) {
            mIsMute = true;
            return;
        }
        if (mute == cSequenceMute_Release) {
            updateChannelParam();
            nw::snd::internal::driver::Channel* channelList = mChannelList;
            while (channelList) {
                bool isActive = channelList->mIsActive;
                if (isActive) isActive = true;
                if (isActive) channelList->noteOff();
                channelList = channelList->mNext;
            }
            nw::snd::internal::driver::Channel* channelList2 = mChannelList;
            while (channelList2) {
                channelList2->clearCallback();
                channelList2 = channelList2->mNext;
            }
        } else {
            if (mute != cSequenceMute_Stop) return;
            nw::snd::internal::driver::Channel* channelList3 = mChannelList;
            while (channelList3) {
                channelList3->clearCallback();
                channelList3->stop();
                channelList3 = channelList3->mNext;
            }
        }
        mChannelList = NULL;
        mIsMute = true;
        return;
    }
    mIsMute = false;
}

void nw::snd::internal::driver::SequenceSoundPlayer::callUserProc(u16 procId, nw::snd::internal::driver::SequenceTrack* track)
{
    s32 callbackParam[4];
    nw::snd::internal::driver::SequenceTrack* sequenceTrack = track;
    if (mUserProcCallback) {
        field<s32>(callbackParam, 0x0) = (s32)mLocalVariables;
        u8** p = &sequenceTrack->mBaseAddress;
        field<s32>(callbackParam, 0x4) = (s32)sGlobalVariables;
        field<s32>(callbackParam, 0x8) = (s32)sequenceTrack->getVariablePtr(0);
        field<u8>(callbackParam, 0xC) = field<u8>(p, 0x8);
        ((void (*)(s32, s32, s32))mUserProcCallback)(procId, (s32)callbackParam, mUserProcArg);
        sequenceTrack = (nw::snd::internal::driver::SequenceTrack*)field<u8>(callbackParam, 0xC);
        field<u8>(p, 0x8) = (s32)sequenceTrack;
    }
}

void nw::snd::internal::driver::Channel::setSweepParam(f32 pitch, s32 length, bool isAuto)
{
    mSweepPitch = pitch;
    mSweepLength = length;
    mIsAutoSweep = isAuto;
    mSweepCounter = 0;
}

void nw::snd::internal::driver::MmlParser::processCommand(nw::snd::internal::driver::SequenceTrack* track, s32 command, s32 arg1, s32 arg2)
{
    s8* moveValue;
    s32 frame;
    s16 counter2;
    s16 oldFrame2;
    s32 target;
    s32 currentValue;
    s32 originByte;
    s16 counter;
    s16 oldFrame;
    s8 origin;
    u8* address;
    s32 depth;
    u8 callStackDepth2;
    s32 callStackEntry2;
    s32 newDepth;
    s16* variablePtr;
    s32 result;
    s32 isNegative;
    s32 isTrue;
    nw::snd::internal::driver::SequenceSoundPlayer* player = track->mPlayer;
    s32 secondArg = arg2;
    s32 firstArg = arg1;
    if ((u32)command <= 0xFF) {
        s32 argByte = (u8)firstArg;
        s32 centeredArg = firstArg - 64;
        if (command == 0xCC) {
            track->mLfoTarget = (LfoTarget)argByte;
            return;
        }
        if (command > 0xCC) {
            if (command == 0xD9) {
                track->mFxSends[0] = argByte;
                return;
            }
            if (command > 0xD9) {
                if (command == 0xE0) {
                    track->mLfoParam.mDelay = firstArg * 5;
                    return;
                }
                if (command > 0xE0) {
                    if (command == 0xFB) {
                        track->mAttack = 0xFF;
                        track->mDecay = 0xFF;
                        track->mSustain = 0xFF;
                        track->mRelease = 0xFF;
                        track->mEnvelopeHold = 0xFF;
                        return;
                    }
                    if (command <= 0xFB) {
                        if (command != 0xE1) {
                            if (command != 0xE3) return;
                            track->mSweepPitch = (f32)firstArg * 0.015625f;
                            return;
                        }
                        if (firstArg > 0x3FF) {
                            firstArg = 0x3FF;
                        } else if (firstArg < 0) {
                            firstArg = 0;
                        }
                        player->mTempo = firstArg;
                        return;
                    }
                    if (command == 0xFC) {
                        u8 callStackDepth = track->mCallStackDepth;
                        if (callStackDepth == 0) return;
                        s32 callStackEntry = (s32)((u8*)track + callStackDepth * 8 + 0x1C);
                        if (field<u8>(callStackEntry, 0x4) == 0) return;
                        s32 loopCount = field<u8>(callStackEntry, 0x5);
                        s32 v19 = loopCount;
                        if (v19 != 0) {
                            loopCount = (u8)(loopCount - 1);
                            if (loopCount == 0) {
                                newDepth = callStackDepth - 1;
                                goto L18B;
                            }
                        }
                        field<u8>(callStackEntry, 0x5) = loopCount;
                        track->mCurrentAddress = (u8*)field<s32>(callStackEntry, 0x8);
                        return;
                    }
                    if (command != 0xFD) return;
                    nw::snd::internal::driver::SequenceCallStack* sequenceCallStack = NULL;
                    if (track->mCallStackDepth == 0) return;
                    do {
                        depth = (u8)(track->mCallStackDepth - 1);
                        track->mCallStackDepth = depth;
                        if (!track->mCallStack[depth].mIsLoop) {
                            sequenceCallStack = &track->mCallStack[track->mCallStackDepth];
                            break;
                        }
                    } while (depth != 0);
                    if (!sequenceCallStack) return;
                    address = sequenceCallStack->mAddress;
                    goto L16E;
                }
                switch (command - 0xDA) {
                case 0:
                    track->mFxSends[1] = argByte;
                    return;
                case 1:
                    track->mMainSend = argByte;
                    return;
                case 2:
                    track->mInitPan = centeredArg;
                    return;
                case 3:
                    track->setMute((SequenceMute)(u8)firstArg);
                    return;
                case 4:
                    return;
                case 5:
                    track->mIsDamper = (u32)argByte < 64 ? 0 : 1;
                    return;
                default:
                    return;
                }
            } else {
                switch (command - 0xCD) {
                case 0:
                    track->mLfoParam.mRange = argByte;
                    return;
                case 1:
                    track->mIsPortamento = firstArg == 0 ? firstArg : 1;
                    return;
                case 2:
                    track->mPortamentoTime = argByte;
                    return;
                case 3:
                    track->mAttack = argByte;
                    return;
                case 4:
                    track->mDecay = argByte;
                    return;
                case 5:
                    track->mSustain = argByte;
                    return;
                case 6:
                    track->mRelease = argByte;
                    return;
                case 7:
                    callStackDepth2 = track->mCallStackDepth;
                    if (callStackDepth2 >= 3) return;
                    callStackEntry2 = (s32)((u8*)track + callStackDepth2 * 8 + 0x1C);
                    field<s32>(callStackEntry2, 0x10) = (s32)track->mCurrentAddress;
                    field<u8>(callStackEntry2, 0xD) = argByte;
                    field<u8>(callStackEntry2, 0xC) = 1;
                    newDepth = track->mCallStackDepth + 1;
                    break;
                case 8:
                    track->mVolume2 = argByte;
                    return;
                case 9:
                    if (!sIsPrintVarEnabled) return;
                    if (firstArg < 32) {
                        player->getVariablePtr(firstArg);
                        return;
                    }
                    if (firstArg >= 0x30) return;
                    track->getVariablePtr(firstArg - 32);
                    return;
                case 10:
                    moveValue = &track->mSurroundPanOrigin;
                    frame = (s16)secondArg;
                    counter = field<s16>(moveValue, 0x4);
                    oldFrame = field<s16>(moveValue, 0x2);
                    target = (s8)firstArg;
                    if (counter < oldFrame) goto LCE;
                    goto LCC;
                case 11:
                    track->mLpfFreq = (f32)centeredArg * 0.015625f;
                    return;
                default:
                    return;
                }
            }
        L18B:;
            track->mCallStackDepth = newDepth;
            return;
        }
        if (command != 0xC0) {
            if (command > 0xC0) {
                switch (command - 0xC1) {
                case 0:
                    moveValue = (s8*)&track->mVolumeOrigin;
                    frame = (s16)secondArg;
                    counter2 = field<s16>(moveValue, 0x4);
                    oldFrame2 = field<s16>(moveValue, 0x2);
                    target = (u8)firstArg;
                    if (counter2 >= oldFrame2) {
                        currentValue = (u8)moveValue[1];
                        goto LA4;
                    }
                    originByte = (u8)*moveValue;
                    currentValue = (u8)(((u8)moveValue[1] - originByte) * counter2 / oldFrame2 + originByte);
                    goto LA4;
                case 1:
                    player->mMainVolume = argByte;
                    return;
                case 2:
                    track->mTranspose = firstArg;
                    return;
                case 3:
                    moveValue = &track->mPitchBendOrigin;
                    frame = (s16)secondArg;
                    counter = field<s16>(moveValue, 0x4);
                    oldFrame = field<s16>(moveValue, 0x2);
                    target = (s8)firstArg;
                    if (counter < oldFrame) goto LCE;
                    goto LCC;
                case 4:
                    track->mBendRange = argByte;
                    return;
                case 5:
                    track->mPriority = argByte;
                    return;
                case 6:
                    track->mIsNoteWait = firstArg == 0 ? firstArg : 1;
                    return;
                case 7:
                    track->mIsTie = firstArg == 0 ? firstArg : 1;
                    break;
                case 8:
                    track->mPortamentoKey = (u8)track->mTranspose + firstArg;
                    track->mIsPortamento = true;
                    return;
                case 9:
                    track->mLfoParam.mDepth = (f32)(u32)argByte * 0.0078125f;
                    return;
                case 10:
                    track->mLfoParam.mSpeed = (f32)(u32)argByte * 0.390625f;
                    return;
                default:
                    return;
                }
            } else {
                if (command != 0xB2) {
                    if (command > 0xB2) {
                        if (command == 0xB5) {
                            track->mBiquadFilterValue = (f32)firstArg * 0.007874016f;
                            return;
                        }
                        if (command > 0xB5) {
                            if (command == 0xB6) {
                                track->mBankIndex = argByte;
                                return;
                            }
                            if (command != 0xBF) return;
                            track->mIsFrontBypass = firstArg == 0 ? firstArg : 1;
                            return;
                        }
                        if (command == 0xB3) {
                            track->mVelocityRange = argByte;
                            return;
                        }
                        if (command == 0xB4) track->mBiquadFilterType = argByte;
                        return;
                    }
                    if (command == 0x8A) {
                        u8 callStackDepth3 = track->mCallStackDepth;
                        if (callStackDepth3 >= 3) return;
                        s32 callStackEntry3 = (s32)((u8*)track + callStackDepth3 * 8 + 0x1C);
                        field<s32>(callStackEntry3, 0x10) = (s32)track->mCurrentAddress;
                        field<u8>(callStackEntry3, 0xC) = 0;
                        track->mCallStackDepth++;
                    } else {
                        if (command > 0x8A) {
                            if (command == 0xB0) {
                                player->mTimebase = argByte;
                                return;
                            }
                            if (command != 0xB1) return;
                            track->mEnvelopeHold = argByte;
                            return;
                        }
                        if (command == 0x81) {
                            if (firstArg < 0x10000) track->mProgramNo = (u16)firstArg;
                            return;
                        }
                        if (command == 0x88) {
                            nw::snd::internal::driver::SequenceTrack* newTrack = player->getTrack(firstArg);
                            if (!newTrack || newTrack == track) return;
                            newTrack->close();
                            newTrack->setSequenceData(track->mBaseAddress, secondArg);
                            newTrack->open();
                            return;
                        }
                        if (command != 0x89) return;
                    }
                    address = &track->mBaseAddress[firstArg];
                    goto L16E;
                }
                s32 isMonophonic = firstArg == 0 ? firstArg : 1;
                track->mIsMonophonic = isMonophonic;
                if (isMonophonic == 0) return;
            }
            track->releaseAllChannels(-1);
            track->freeAllChannels();
            return;
        }
        moveValue = &track->mPanOrigin;
        frame = (s16)secondArg;
        counter = field<s16>(moveValue, 0x4);
        oldFrame = field<s16>(moveValue, 0x2);
        target = (s8)centeredArg;
        if (counter >= oldFrame) goto LCC;
    LCE:;
        origin = *moveValue;
        currentValue = (s8)((moveValue[1] - origin) * counter / oldFrame + origin);
        goto LA4;
    LCC:;
        currentValue = moveValue[1];
    LA4:;
        *moveValue = currentValue;
        moveValue[1] = target;
        field<u16>(moveValue, 0x2) = frame;
        field<u16>(moveValue, 0x4) = 0;
        return;
    L16E:;
        track->mCurrentAddress = address;
        return;
    }
    if ((u32)command < 0x10000) {
        s32 v3 = (u8)command & 0xF0;
        s32 v4 = v3;
        s32 v5 = 128;
        if (v4 != v5) {
            v4 = v3;
            v5 = 0x90;
        }
        s16* variable = NULL;
        if (v4 == v5) {
            if (firstArg >= 32) {
                s32 v6 = firstArg;
                if (v6 >= 0x30) {
                    variablePtr = NULL;
                } else {
                    variablePtr = track->getVariablePtr(firstArg - 32);
                }
            } else {
                variablePtr = player->getVariablePtr(firstArg);
            }
            variable = variablePtr;
            if (!variable) return;
        }
        if ((u8)command == 0x89) {
            result = (u16)*variable ^ secondArg;
        } else {
            if ((u8)command > 0x89) {
                if ((u8)command == 0x92) {
                    if (*variable > secondArg) goto L213;
                } else if ((u8)command > 0x92) {
                    if ((u8)command == 0x93) {
                        if (*variable <= secondArg) goto L213;
                    } else if ((u8)command == 0x94) {
                        if (*variable < secondArg) goto L213;
                    } else {
                        if ((u8)command != 0x95) {
                            if ((u8)command != 0xE0) return;
                            player->callUserProc((u16)firstArg, track);
                            return;
                        }
                        if (*variable != secondArg) goto L213;
                    }
                } else {
                    if ((u8)command == 0x8A) {
                        result = ~secondArg;
                        goto L1E5;
                    }
                    if ((u8)command == 0x8B) {
                        if (secondArg == 0) return;
                        *variable = *variable % secondArg;
                        return;
                    }
                    if ((u8)command == 0x90) {
                        if (*variable == secondArg) goto L213;
                    } else {
                        if ((u8)command != 0x91) return;
                        if (*variable >= secondArg) goto L213;
                    }
                }
                isTrue = 0;
                goto L216;
            L213:;
                isTrue = 1;
            L216:;
                track->mIsConditionTrue = isTrue;
                return;
            }
            s32 operand = (s16)secondArg;
            s32 negatedArg = -secondArg;
            switch ((u8)command - 128) {
            case 0:
                *variable = operand;
                return;
            case 1:
                result = *variable + (s16)secondArg;
                break;
            case 2:
                result = (u16)*variable - operand;
                break;
            case 3:
                result = (u16)*variable * operand;
                break;
            case 4:
                if (secondArg == 0) return;
                result = *variable / operand;
                break;
            case 5:
                result = secondArg < 0 ? asr(*variable, negatedArg) : lsl((u16)*variable, secondArg);
                break;
            case 6:
                isNegative = 0;
                if (secondArg < 0) {
                    secondArg = (s16)negatedArg;
                    isNegative = 1;
                }
                result = nw::snd::internal::Util::calcRandom() * (secondArg + 1) >> 16;
                if (isNegative != 0) result = -result;
                break;
            case 7:
                result = (u16)*variable & secondArg;
                break;
            case 8:
                result = (u16)*variable | secondArg;
                break;
            default:
                return;
            }
        }
    L1E5:;
        *variable = result;
    }
}

void nw::snd::internal::driver::MmlParser::processNoteOn(nw::snd::internal::driver::SequenceTrack* track, s32 key, s32 velocity, s32 length, bool isTie)
{
    track->noteOn(key, velocity, length, isTie);
}
