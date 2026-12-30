#include "Library/Nw/MmlSequenceTrack.hpp"

#include "Library/Nw/MmlParser.hpp"
#include "Library/Nw/SequenceArgType.hpp"
#include "Library/Nw/SequenceSoundPlayerControl.hpp"
#include "Library/Nw/SequenceSoundPlayerTrack.hpp"
#include "Library/Nw/SequenceTrack.hpp"
#include "Library/Nw/SoundThreadInstance.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_00425C08[];

// Reads a command's argument: a number, a random one between two, or a sequence variable's value.
s32 nw::snd::internal::driver::MmlParser::readArg(u8** address, nw::snd::internal::driver::SequenceSoundPlayer* player, nw::snd::internal::driver::SequenceTrack* track, SequenceArgType argType)
{
    u8* address2;
    u8* address3;
    u8 address32;
    u8* address4;
    u8 byte3;
    u8* address8;
    u8 varNo;
    s16* variablePtr;
    u8* address7;
    u8 maxHigh;
    s32 max;
    s32 minHigh;
    s32 min;
    s32 value = 0;
    switch (argType) {
    case cSequenceArgType_U8:
        address2 = *address;
        *address = &address2[1];
        value = *address2;
        break;
    case cSequenceArgType_S16:
        address3 = *address;
        *address = &address3[1];
        address32 = *address3;
        *address = &address3[2];
        value = address3[1] | 0xFFFF & address32 << 8;
        break;
    case cSequenceArgType_VariableLength:
        address4 = *address;
        *address = &address4[1];
        byte3 = *address4;
        value = byte3 & 0x7F | 0;
        if ((byte3 & 128) != 0) {
            do {
                u8* address5 = *address;
                *address = &address5[1];
                byte3 = *address5;
                value = byte3 & 0x7F | value << 7;
                if ((byte3 & 128) == 0) break;
                u8* address6 = *address;
                *address = &address6[1];
                byte3 = *address6;
                value = byte3 & 0x7F | value << 7;
            } while ((byte3 & 128) != 0);
        }
        break;
    case cSequenceArgType_Random:
        address7 = *address;
        *address = &address7[1];
        minHigh = 0xFFFF & *address7 << 8;
        *address = &address7[2];
        min = (s16)(address7[1] | minHigh);
        *address = &address7[3];
        maxHigh = address7[2];
        *address = &address7[4];
        max = (s16)(0xFFFF & maxHigh << 8 | address7[3]);
        value = min + ((max - min + 1) * nw::snd::internal::Util::calcRandom() >> 16);
        break;
    case cSequenceArgType_Variable:
        address8 = *address;
        *address = &address8[1];
        varNo = *address8;
        if (varNo >= 32) {
            if (varNo >= 0x30) {
                variablePtr = NULL;
            } else {
                variablePtr = track->getVariablePtr(varNo - 32);
            }
        } else {
            variablePtr = player->getVariablePtr(varNo);
        }
        if (variablePtr) value = *variablePtr;
        break;
    case cSequenceArgType_None: default:
        break;
    }
    return value;
}

s16* nw::snd::internal::driver::SequenceSoundPlayer::getVariablePtr(s32 varNo)
{
    return varNo < 16 ? &mLocalVariables[varNo] : varNo < 32 ? (s16*)((varNo << 1) + (s32)data_00425C08) : NULL;
}

nw::snd::internal::driver::MmlSequenceTrack::~MmlSequenceTrack()
{

}

nw::snd::internal::driver::MmlSequenceTrack::MmlSequenceTrack()
{

}

// Reads one command or note of the sequence; true at the end of the track.
bool nw::snd::internal::driver::MmlSequenceTrack::parse(bool isNoteOn)
{
    s32 jumpCommand;
    s32 arg;
    nw::snd::internal::driver::MmlParser* mmlParser = mMmlParser;
    s32 argType = 0;
    nw::snd::internal::driver::SequenceSoundPlayer* sequenceSoundPlayer = mPlayer;
    u8* currentAddress = mCurrentAddress;
    s32 secondArgType = argType;
    s32 isArgTypeSet = argType;
    mCurrentAddress = &currentAddress[1];
    u8 command = *currentAddress;
    s32 isExecute = 1;
    if (command == 0xA2) {
        mCurrentAddress = &currentAddress[2];
        command = currentAddress[1];
        bool isConditionTrue = mIsConditionTrue;
        isExecute = !isConditionTrue ? isConditionTrue : 1;
    }
    if (command != 0xA3) {
        if (command != 0xA4) {
            if (command == 0xA5) {
                u8* currentAddress3 = mCurrentAddress;
                secondArgType = 5;
                mCurrentAddress = &currentAddress3[1];
                command = *currentAddress3;
            }
        } else {
            u8* currentAddress4 = mCurrentAddress;
            secondArgType = 4;
            mCurrentAddress = &currentAddress4[1];
            command = *currentAddress4;
        }
    } else {
        u8* currentAddress5 = mCurrentAddress;
        secondArgType = 2;
        mCurrentAddress = &currentAddress5[1];
        command = *currentAddress5;
    }
    if (command != 0xA0) {
        if (command != 0xA1) goto L44;
        u8* currentAddress6 = mCurrentAddress;
        argType = 5;
        mCurrentAddress = &currentAddress6[1];
        command = *currentAddress6;
    } else {
        u8* currentAddress7 = mCurrentAddress;
        argType = 4;
        mCurrentAddress = &currentAddress7[1];
        command = *currentAddress7;
    }
    isArgTypeSet = 1;
L44:;
    if ((command & 128) != 0) {
        s32 firstArg = 0;
        s32 secondArg = firstArg;
        switch (((command & 0xF0) >> 4) - 8) {
        case 0:
            jumpCommand = command;
            if (jumpCommand == 0x88) {
                u8* currentAddress8 = mCurrentAddress;
                mCurrentAddress = &currentAddress8[1];
                u8 trackNo = *currentAddress8;
                mCurrentAddress = &currentAddress8[2];
                s32 v7 = currentAddress8[1] << 8;
                mCurrentAddress = &currentAddress8[3];
                s32 v8 = currentAddress8[2] | v7;
                mCurrentAddress = &currentAddress8[4];
                s32 trackOffset = currentAddress8[3] | v8 << 8;
                if (isExecute == 0) return false;
                mmlParser->processCommand(this, command, trackNo, trackOffset);
                return false;
            }
            if (jumpCommand > 0x88) {
                if (command == 0x89) {
                    u8* currentAddress9 = mCurrentAddress;
                    mCurrentAddress = &currentAddress9[1];
                    s32 v12 = *currentAddress9 << 8;
                    mCurrentAddress = &currentAddress9[2];
                    s32 v13 = currentAddress9[1] | v12;
                    mCurrentAddress = &currentAddress9[3];
                    arg = currentAddress9[2] | v13 << 8;
                    if (isExecute == 0) return false;
                } else {
                    if (command != 0x8A) return false;
                    u8* currentAddress10 = mCurrentAddress;
                    mCurrentAddress = &currentAddress10[1];
                    s32 v15 = *currentAddress10 << 8;
                    mCurrentAddress = &currentAddress10[2];
                    s32 v16 = currentAddress10[1] | v15;
                    mCurrentAddress = &currentAddress10[3];
                    arg = currentAddress10[2] | v16 << 8;
                    if (isExecute == 0) return false;
                }
            } else {
                if (command == 128) {
                    if (isArgTypeSet == 0) argType = 3;
                    s32 wait = mmlParser->readArg(&mCurrentAddress, sequenceSoundPlayer, this, (SequenceArgType)argType);
                    if (isExecute == 0) return false;
                    mWait = wait;
                    return false;
                }
                if (command != 0x81) return false;
                if (isArgTypeSet == 0) argType = 3;
                arg = mmlParser->readArg(&mCurrentAddress, sequenceSoundPlayer, this, (SequenceArgType)argType);
                if (isExecute == 0) return false;
            }
            break;
        case 1:
            if (isExecute != 0) goto LFA;
            return false;
        case 3: case 4: case 5:
            if (isArgTypeSet == 0) argType = 1;
            firstArg = (u8)mmlParser->readArg(&mCurrentAddress, sequenceSoundPlayer, this, (SequenceArgType)argType);
            if (secondArgType != 0) secondArg = mmlParser->readArg(&mCurrentAddress, sequenceSoundPlayer, this, (SequenceArgType)secondArgType);
            if (isExecute == 0) return false;
            goto LFA;
        case 6:
            if (isArgTypeSet == 0) argType = 2;
            arg = (s16)mmlParser->readArg(&mCurrentAddress, sequenceSoundPlayer, this, (SequenceArgType)argType);
            if (isExecute == 0) return false;
            break;
        case 7:
            if (command == 0xF0) {
                u8* currentAddress11 = mCurrentAddress;
                mCurrentAddress = &currentAddress11[1];
                u8 extendedCommand = *currentAddress11;
                if ((extendedCommand & 0xF0) == 128 || (extendedCommand & 0xF0) == 0x90) {
                    mCurrentAddress = &currentAddress11[2];
                    firstArg = currentAddress11[1];
                    if (isArgTypeSet == 0) argType = 2;
                    secondArg = (s16)mmlParser->readArg(&mCurrentAddress, sequenceSoundPlayer, this, (SequenceArgType)argType);
                    if (isExecute == 0) return false;
                } else {
                    if ((extendedCommand & 0xF0) != 0xE0) goto L14F;
                    if (isArgTypeSet == 0) argType = 2;
                    firstArg = (u16)mmlParser->readArg(&mCurrentAddress, sequenceSoundPlayer, this, (SequenceArgType)argType);
                    if (isExecute == 0) return false;
                }
                mmlParser->processCommand(this, extendedCommand + 0xF000, firstArg, secondArg);
                goto LFA;
            }
            if (command == 0xFE) {
                mCurrentAddress = &mCurrentAddress[2];
                return false;
            }
            if (command == 0xFF) {
                if (isExecute == 0) return false;
                return true;
            }
        L14F:;
            if (isExecute != 0) goto LFA;
            return false;
        case 2: default:
            return false;
        }
        mmlParser->processCommand(this, command, arg, secondArg);
        return false;
    LFA:;
        mmlParser->processCommand(this, command, firstArg, secondArg);
    } else {
        u8* currentAddress12 = mCurrentAddress;
        if (isArgTypeSet == 0) argType = 3;
        mCurrentAddress = &currentAddress12[1];
        u8 velocity = *currentAddress12;
        s32 length = mmlParser->readArg(&mCurrentAddress, sequenceSoundPlayer, this, (SequenceArgType)argType);
        s32 key = mTranspose + command;
        if (isExecute != 0) {
            if (!mIsMute && isNoteOn) mmlParser->processNoteOn(this, usat<7>(key), velocity, length <= 0 ? -1 : length, mIsTie);
            if (mIsNoteWait) {
                mWait = length;
                if (length == 0) mIsNoteFinishWait = true;
            }
        }
    }
    return false;
}
