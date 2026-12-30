#include "Library/Cfl/CflCharInfoGet.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflDataSource.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Cfl/Manager.hpp"
#include "Library/Cfl/MiiDataCore.hpp"
#include "Library/Cfl/MiiDataOfficial.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Message/LmsBinary.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/CommandRequest.hpp"
#include "Library/Nn/CommandRequestType.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/FileBaseSetPosition.hpp"
#include "Library/Nn/FsArchiveSize.hpp"
#include "Library/Nn/FsContentArchive.hpp"
#include "Library/Nn/FsFileAccess.hpp"
#include "Library/Nn/FsFindArchive.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/NngxAddCmdlist.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/SharedMemoryBlock.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/SoundSystem.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

extern u32 cCflMatrix34CommandPadding;
extern u32 cCflMatrix44CommandPadding;
extern u32 cCflTextureMatrixCommand[12];
extern u8 data_003A7F84[];
extern u8 data_003A7F98[];
extern u32 cCflTextureMatrixReversedCommand[12];
extern u8 data_003A7FB4[];
extern u8 data_003A7FC8[];
extern u32 cCflMatrix34Command[16];
extern u32 cCflMatrix44Command[20];
extern u32 cCflMatrix44CommandHead[4];
extern u8 sCflResourceArchiveBuffer[128];

bool cfl::isCreateIDEqual(cfl::CreateID* a, cfl::CreateID* b)
{
    if (a) {
        s32 isEmptyA = a->mValue[0] == 0 && a->mValue[1] == 0 && a->mValue[2] == 0 && a->mValue[3] == 0 && a->mValue[4] == 0 ? 1 : 0;
        if (isEmptyA != 0) return false;
    }
    s32 flagsA = field<u8>(a, 0x0) & 32;
    if ((s32)((u32)flagsA >> 5) == 0) {
        if (b) {
            s32 isEmptyB = b->mValue[0] == 0 && b->mValue[1] == 0 && b->mValue[2] == 0 && b->mValue[3] == 0 && b->mValue[4] == 0 ? 1 : 0;
            if (isEmptyB != 0) return false;
        }
        s32 flagsB = field<u8>(b, 0x0) & 32;
        if ((s32)((u32)flagsB >> 5) == 0 && a->mValue[0] == b->mValue[0] && a->mValue[1] == b->mValue[1] && a->mValue[2] == b->mValue[2] && a->mValue[3] == b->mValue[3] && a->mValue[4] == b->mValue[4]) return true;
    }
    return false;
}

// Runs requests of a list that was recorded before, either from its own memory or copied into the bound list.
void nngxUseSavedCmdlist(s32 list, s32 bufferOffset, s32 bufferSize, s32 requestIndex, s32 requestNum, s32 stateMask, bool isCopy)
{
    s32 drawBuffer;
    s32 drawSize;
    u8* newBuffer;
    s32 endCommandSize;
    s32 invalidStates;
    nngx::CommandRequest* commandRequest = NULL;
    s32 isFirstDraw = 1;
    nngx::ContextState* sContextState2 = sContextState;
    nngx::CommandList* sBoundCommandList2 = sBoundCommandList;
    nngx::CommandList* savedList = sCommandLists[(list & 0x1F)];
    if (savedList) {
        while (savedList->mId != list) {
            savedList = savedList->mNext;
            if (!savedList) break;
        }
    }
    u32* sCommandPointer2 = sCommandPointer;
    s32 usedSize = (s32)((u8*)sCommandPointer2 + -(s32)sBoundCommandList2->mBuffer);
    sBoundCommandList2->mUsedBufferSize = usedSize;
    if (sBoundCommandList2->mSplitOffset == usedSize) {
        invalidStates = stateMask & ~sContextState2->mExcludedStateMask;
        if ((invalidStates & 1) == 0) goto L4A;
    } else {
        if (isCopy) {
            if (requestNum == 0) {
                invalidStates = stateMask & ~sContextState2->mExcludedStateMask;
                if ((invalidStates & 1) != 0) goto L47_1;
                goto L4A;
            }
            if (savedList->mRequests[requestIndex].mType == cCommandRequestType_Draw) {
                if ((usedSize & 8) == 0) {
                    invalidStates = stateMask & ~sContextState2->mExcludedStateMask;
                    if ((invalidStates & 1) != 0) goto L47_1;
                    goto L4A;
                }
                if (sCommandPointer2 < sCommandBufferEnd) {
                    *sCommandPointer2 = 0;
                    sCommandPointer2[1] = 0x8025E;
                    sCommandPointer = &sCommandPointer2[2];
                }
                sBoundCommandList2->mUsedBufferSize += 8;
                invalidStates = stateMask & ~sContextState2->mExcludedStateMask;
                if ((invalidStates & 1) != 0) goto L47_1;
                goto L4A;
            }
            if ((usedSize & 8) != 0) goto L2B;
        } else if ((usedSize & 8) != 0) {
            goto L2B;
        }
        endCommandSize = 32;
        goto L2E;
    L2B:;
        endCommandSize = 0x18;
    L2E:;
        if (endCommandSize != 0) {
            nngxSplitDrawCmdlist();
            invalidStates = stateMask & ~sContextState2->mExcludedStateMask;
            if ((invalidStates & 1) == 0) goto L4A;
        } else {
            invalidStates = stateMask & ~sContextState2->mExcludedStateMask;
            if ((invalidStates & 1) == 0) goto L4A;
        }
    }
L47_1:;
    sContextState2->mDirtyFlags |= 0x100000;
L4A:;
    if ((invalidStates & 2) != 0) sContextState2->mDirtyFlags |= 0x10000;
    if ((invalidStates & 4) != 0) sContextState2->mDirtyFlags |= 0x1800000;
    if ((invalidStates & 8) != 0) sContextState2->mDirtyFlags |= 0x600000;
    if ((invalidStates & 16) != 0) sContextState2->mDirtyFlags |= 0x10000;
    if ((invalidStates & 32) != 0) sContextState2->mDirtyFlags |= 0x80000;
    if ((invalidStates & 64) == 0) {
        if ((invalidStates & 128) == 0) goto L70;
    } else {
        s32 lutIndex = 0;
        s32 v7 = lutIndex;
        sContextState2->mDirtyFlags |= 0x2004038;
        do {
            s32 lutState = (s32)((u8*)sContextState2 + lutIndex * 4);
            lutIndex++;
            field<s32>(lutState, 0x10C) = v7;
            field<s32>(lutState, 0x190) = v7;
        } while (lutIndex < 0x21);
        if ((invalidStates & 128) == 0) goto L70;
    }
    sContextState2->mDirtyFlags |= 0x1C00;
L70:;
    if ((invalidStates & 0x100) != 0) sContextState2->mDirtyFlags |= 1;
    if ((invalidStates & 0x200) != 0) sContextState2->mDirtyFlags |= 0x80C2;
    if ((invalidStates & 0x400) != 0) sContextState2->mDirtyFlags |= 4;
    if ((invalidStates & 0x800) != 0) sContextState2->mDirtyFlags |= 0x100;
    if ((invalidStates & 0x1000) != 0) sContextState2->mDirtyFlags |= 0x200;
    sContextState2->mInvalidStateMask |= invalidStates;
    if (requestNum != 0) {
        memcpy(&sBoundCommandList2->mRequests[sBoundCommandList2->mRequestNum], &savedList->mRequests[requestIndex], requestNum * 7 << 2);
        commandRequest = &sBoundCommandList2->mRequests[sBoundCommandList2->mRequestNum];
    }
    s32 j = 0;
    if (!isCopy) {
        if (requestNum > 0) {
            do {
                if (commandRequest->mType == cCommandRequestType_Draw) {
                    s32 args = commandRequest->mArgs[2];
                    if ((args & 2) == 0) {
                        if (isFirstDraw != 0) {
                            commandRequest->mArgs[1] = commandRequest->mArgs[1] - (s32)&savedList->mBuffer[bufferOffset + commandRequest->mArgs[0] * -1];
                            isFirstDraw = 0;
                            commandRequest->mArgs[0] = (s32)&savedList->mBuffer[bufferOffset];
                        }
                        commandRequest->mArgs[2] = args | 2;
                    }
                }
                field<u8>(commandRequest, 0x1) = 0;
                j++;
                commandRequest->mStopsList = false;
                commandRequest = (nngx::CommandRequest*)((u8*)commandRequest + 0x1C);
            } while (j < requestNum);
        }
    } else {
        s32 args2 = 0;
        s32 copiedSize = j;
        s32 args3 = args2;
        s32 copyIndex = args2;
        if (requestNum > 0) {
            do {
                if (commandRequest->mType == cCommandRequestType_Draw) {
                    if (isFirstDraw == 0) {
                        drawBuffer = commandRequest->mArgs[0];
                        drawSize = commandRequest->mArgs[1];
                        newBuffer = (u8*)(args3 + args2);
                    } else {
                        isFirstDraw = 0;
                        if ((commandRequest->mArgs[2] & 2) == 0) {
                            commandRequest->mArgs[1] = commandRequest->mArgs[1] - (s32)&savedList->mBuffer[bufferOffset + commandRequest->mArgs[0] * -1];
                            commandRequest->mArgs[0] = (s32)&savedList->mBuffer[bufferOffset];
                        }
                        drawBuffer = commandRequest->mArgs[0];
                        drawSize = commandRequest->mArgs[1];
                        commandRequest->mArgs[1] = sBoundCommandList2->mUsedBufferSize - sBoundCommandList2->mSplitOffset + drawSize;
                        newBuffer = &sBoundCommandList2->mBuffer[sBoundCommandList2->mSplitOffset];
                    }
                    commandRequest->mArgs[0] = (s32)newBuffer;
                    memcpy(sCommandPointer, (void*)drawBuffer, drawSize);
                    sCommandPointer = (u32*)((u8*)sCommandPointer + (drawSize & ~3));
                    s32 args6 = commandRequest->mArgs[2];
                    if ((args6 & 2) == 0) copiedSize += drawSize;
                    commandRequest->mArgs[2] = args6 & ~2;
                    args3 = commandRequest->mArgs[1];
                    args2 = commandRequest->mArgs[0];
                    sBoundCommandList2->mSplitOffset += args3;
                }
                field<u8>(commandRequest, 0x1) = 0;
                copyIndex++;
                commandRequest->mStopsList = false;
                commandRequest = (nngx::CommandRequest*)((u8*)commandRequest + 0x1C);
            } while (copyIndex < requestNum);
        }
        if (bufferSize > copiedSize) {
            memcpy(sCommandPointer, &savedList->mBuffer[copiedSize + bufferOffset], bufferSize - copiedSize);
            sCommandPointer = (u32*)((u8*)sCommandPointer + (bufferSize - copiedSize & ~3));
        }
        j = (s32)((u8*)sCommandPointer + -(s32)sBoundCommandList2->mBuffer);
        sBoundCommandList2->mUsedBufferSize = j;
    }
    if (requestNum == 0) return;
    nn::gxlow::disableInterrupts();
    sBoundCommandList2->mRequestNum += requestNum;
    if (sRunningCommandList == sBoundCommandList2 && sIsCommandListRunning && !sIsCommandListBusy) {
        sIsCommandListBusy = true;
        nngx::runNextRequest();
    }
    nn::gxlow::enableInterrupts();
}

void cfl::setModelViewMatrix(sead::Matrix34f* positionMatrix, sead::Matrix34f* normalMatrix, bool usesCmdlist)
{
    s32 commands[16];
    s32 isNormalCopy;
    s32 lastNormalSize;
    u32* lastNormalCommands;
    s32 isCopy;
    s32 lastSize;
    u32* lastCommands;
    u32* commandTemplate = &cCflMatrix34Command[0];
    u32* headerTemplate = &commandTemplate[16];
    bool isReversed = sIsCflUniformReversed;
    if (!usesCmdlist) {
        s32 positionUniform = sCflShader.mPositionUniform;
        if (isReversed) {
            field<f32>(commands, 0x10) = positionMatrix->m[0][3];
            field<f32>(commands, 0x14) = positionMatrix->m[0][2];
            field<f32>(commands, 0x18) = positionMatrix->m[0][1];
            field<f32>(commands, 0x1C) = positionMatrix->m[0][0];
            field<f32>(commands, 0x20) = positionMatrix->m[1][3];
            field<f32>(commands, 0x24) = positionMatrix->m[1][2];
            field<f32>(commands, 0x28) = positionMatrix->m[1][1];
            field<f32>(commands, 0x2C) = positionMatrix->m[1][0];
            field<f32>(commands, 0x30) = positionMatrix->m[2][3];
            field<f32>(commands, 0x34) = positionMatrix->m[2][2];
            field<f32>(commands, 0x38) = positionMatrix->m[2][1];
            field<f32>(commands, 0x3C) = positionMatrix->m[2][0];
            glUniform4fv(positionUniform, 3, (f32*)((s32)commands + 16));
        } else {
            glUniform4fv(positionUniform, 3, positionMatrix->m[0]);
        }
        glGetError();
    } else {
        s32 positionHeader = sCflPositionRegister | (s32)0x80000000;
        if (isReversed) {
            copy<4>((void*)((s32)commands + 0x30), headerTemplate);
            field<s32>(commands, 0x30) = positionHeader;
            field<s32>(commands, 0x38) = bits(positionMatrix->m[0][0]);
            nngxAddCmdlist((void*)((s32)commands + 0x30), 16, true);
            nngxAddCmdlist(&positionMatrix->m[0][1], 0x2C, true);
            lastCommands = &cCflMatrix34CommandPadding;
            isCopy = 1;
            lastSize = 4;
        } else {
            copy<5>(commands, commandTemplate);
            copy<5>((void*)((s32)commands + 0x14), &commandTemplate[5]);
            copy<5>((void*)((s32)commands + 0x28), &commandTemplate[10]);
            isCopy = 1;
            u32 lastWord = commandTemplate[15];
            field<s32>(commands, 0x3C) = lastWord;
            field<s32>(commands, 0x0) = positionHeader;
            lastSize = 64;
            field<s32>(commands, 0x8) = bits(positionMatrix->m[0][3]);
            field<s32>(commands, 0x10) = bits(positionMatrix->m[0][2]);
            field<s32>(commands, 0x14) = bits(positionMatrix->m[0][1]);
            field<s32>(commands, 0x18) = bits(positionMatrix->m[0][0]);
            field<s32>(commands, 0x1C) = bits(positionMatrix->m[1][3]);
            field<s32>(commands, 0x20) = bits(positionMatrix->m[1][2]);
            field<s32>(commands, 0x24) = bits(positionMatrix->m[1][1]);
            field<s32>(commands, 0x28) = bits(positionMatrix->m[1][0]);
            field<s32>(commands, 0x2C) = bits(positionMatrix->m[2][3]);
            field<s32>(commands, 0x30) = bits(positionMatrix->m[2][2]);
            field<s32>(commands, 0x34) = bits(positionMatrix->m[2][1]);
            field<s32>(commands, 0x38) = bits(positionMatrix->m[2][0]);
            lastCommands = (u32*)commands;
        }
        nngxAddCmdlist(lastCommands, lastSize, isCopy);
    }
    if (normalMatrix) {
        s32 normalRegister = sCflNormalRegister;
        if (normalRegister != sCflPositionRegister) {
            if (!usesCmdlist) {
                s32 normalUniform = sCflShader.mNormalUniform;
                if (sIsCflUniformReversed) {
                    field<f32>(commands, 0x10) = normalMatrix->m[0][3];
                    field<f32>(commands, 0x14) = normalMatrix->m[0][2];
                    field<f32>(commands, 0x18) = normalMatrix->m[0][1];
                    field<f32>(commands, 0x1C) = normalMatrix->m[0][0];
                    field<f32>(commands, 0x20) = normalMatrix->m[1][3];
                    field<f32>(commands, 0x24) = normalMatrix->m[1][2];
                    field<f32>(commands, 0x28) = normalMatrix->m[1][1];
                    field<f32>(commands, 0x2C) = normalMatrix->m[1][0];
                    field<f32>(commands, 0x30) = normalMatrix->m[2][3];
                    field<f32>(commands, 0x34) = normalMatrix->m[2][2];
                    field<f32>(commands, 0x38) = normalMatrix->m[2][1];
                    field<f32>(commands, 0x3C) = normalMatrix->m[2][0];
                    glUniform4fv(normalUniform, 3, (f32*)((s32)commands + 16));
                } else {
                    glUniform4fv(normalUniform, 3, normalMatrix->m[0]);
                }
                glGetError();
                return;
            }
            if (sIsCflUniformReversed) {
                copy<4>((void*)((s32)commands + 0x30), headerTemplate);
                field<s32>(commands, 0x30) = normalRegister | (s32)0x80000000;
                field<s32>(commands, 0x38) = bits(normalMatrix->m[0][0]);
                nngxAddCmdlist((void*)((s32)commands + 0x30), 16, true);
                nngxAddCmdlist(&normalMatrix->m[0][1], 0x2C, true);
                lastNormalCommands = &cCflMatrix34CommandPadding;
                isNormalCopy = 1;
                lastNormalSize = 4;
            } else {
                copy<9>(commands, commandTemplate);
                copy<7>((void*)((s32)commands + 0x24), &commandTemplate[9]);
                isNormalCopy = 1;
                lastNormalSize = 64;
                field<s32>(commands, 0x0) = normalRegister | (s32)0x80000000;
                field<s32>(commands, 0x8) = bits(normalMatrix->m[0][3]);
                field<s32>(commands, 0x10) = bits(normalMatrix->m[0][2]);
                field<s32>(commands, 0x14) = bits(normalMatrix->m[0][1]);
                field<s32>(commands, 0x18) = bits(normalMatrix->m[0][0]);
                field<s32>(commands, 0x1C) = bits(normalMatrix->m[1][3]);
                field<s32>(commands, 0x20) = bits(normalMatrix->m[1][2]);
                field<s32>(commands, 0x24) = bits(normalMatrix->m[1][1]);
                field<s32>(commands, 0x28) = bits(normalMatrix->m[1][0]);
                field<s32>(commands, 0x2C) = bits(normalMatrix->m[2][3]);
                field<s32>(commands, 0x30) = bits(normalMatrix->m[2][2]);
                field<s32>(commands, 0x34) = bits(normalMatrix->m[2][1]);
                field<s32>(commands, 0x38) = bits(normalMatrix->m[2][0]);
                lastNormalCommands = (u32*)commands;
            }
            nngxAddCmdlist(lastNormalCommands, lastNormalSize, isNormalCopy);
        }
    }
}

void cfl::setTextureMatrix(sead::Matrix34f* matrix, bool usesCmdlist)
{
    s32 commands[12];
    sead::Matrix34f* values;
    s32 count;
    s32 uniform;
    bool isReversed = sIsCflUniformReversed;
    if (!usesCmdlist) {
        s32 textureUniform = sCflShader.mTextureUniform;
        if (!isReversed) {
            values = matrix;
            count = 2;
            uniform = textureUniform;
        } else {
            values = (sead::Matrix34f*)((s32)commands + 16);
            field<f32>(commands, 0x10) = matrix->m[0][3];
            count = 2;
            field<f32>(commands, 0x14) = matrix->m[0][2];
            field<f32>(commands, 0x18) = matrix->m[0][1];
            field<f32>(commands, 0x1C) = matrix->m[0][0];
            field<f32>(commands, 0x20) = matrix->m[1][3];
            field<f32>(commands, 0x24) = matrix->m[1][2];
            field<f32>(commands, 0x28) = matrix->m[1][1];
            uniform = textureUniform;
            field<f32>(commands, 0x2C) = matrix->m[1][0];
        }
        glUniform4fv(uniform, count, values->m[0]);
        glGetError();
        return;
    }
    s32 header = sCflTextureRegister | (s32)0x80000000;
    if (isReversed) {
        copy<5>(commands, (void*)cCflTextureMatrixReversedCommand);
        copy<5>((void*)((s32)commands + 0x14), (void*)data_003A7FB4);
        copy<2>((void*)((s32)commands + 0x28), (void*)data_003A7FC8);
        field<s32>(commands, 0x0) = header;
        field<s32>(commands, 0x8) = bits(matrix->m[0][0]);
        field<s32>(commands, 0x10) = bits(matrix->m[0][1]);
        field<s32>(commands, 0x14) = bits(matrix->m[0][2]);
        field<s32>(commands, 0x18) = bits(matrix->m[0][3]);
        field<s32>(commands, 0x1C) = bits(matrix->m[1][0]);
        field<s32>(commands, 0x20) = bits(matrix->m[1][1]);
        field<s32>(commands, 0x24) = bits(matrix->m[1][2]);
        field<s32>(commands, 0x28) = bits(matrix->m[1][3]);
        nngxAddCmdlist(commands, 0x30, true);
        return;
    }
    copy<5>(commands, (void*)cCflTextureMatrixCommand);
    copy<5>((void*)((s32)commands + 0x14), (void*)data_003A7F84);
    copy<2>((void*)((s32)commands + 0x28), (void*)data_003A7F98);
    field<s32>(commands, 0x0) = header;
    field<s32>(commands, 0x8) = bits(matrix->m[0][3]);
    field<s32>(commands, 0x10) = bits(matrix->m[0][2]);
    field<s32>(commands, 0x14) = bits(matrix->m[0][1]);
    field<s32>(commands, 0x18) = bits(matrix->m[0][0]);
    field<s32>(commands, 0x1C) = bits(matrix->m[1][3]);
    field<s32>(commands, 0x20) = bits(matrix->m[1][2]);
    field<s32>(commands, 0x24) = bits(matrix->m[1][1]);
    field<s32>(commands, 0x28) = bits(matrix->m[1][0]);
    nngxAddCmdlist(commands, 0x30, true);
}

void nn::math::MTX34Transpose(sead::Matrix34f* out, sead::Matrix34f* in)
{
    f32 m = in->m[1][0];
    f32 m2 = in->m[2][0];
    f32 m3 = in->m[0][1];
    f32 m4 = in->m[1][1];
    f32 m5 = in->m[2][1];
    f32 m6 = in->m[0][2];
    f32 m7 = in->m[1][2];
    f32 m8 = in->m[2][2];
    out->m[0][0] = in->m[0][0];
    out->m[0][1] = m;
    out->m[0][2] = m2;
    out->m[0][3] = 0.0f;
    out->m[1][0] = m3;
    out->m[1][1] = m4;
    out->m[1][2] = m5;
    out->m[1][3] = 0.0f;
    out->m[2][0] = m6;
    out->m[2][1] = m7;
    out->m[2][2] = m8;
    out->m[2][3] = 0.0f;
}

bool nn::math::MTX34Inverse(sead::Matrix34f* out, sead::Matrix34f* in)
{
    f32 m = in->m[0][0];
    f32 m2 = in->m[0][1];
    f32 m3 = in->m[0][2];
    f32 m4 = in->m[1][0];
    f32 m5 = in->m[1][1];
    f32 m6 = in->m[1][2];
    f32 m7 = in->m[2][0];
    f32 m8 = in->m[2][1];
    f32 m9 = in->m[2][2];
    f32 determinant = m * m5 * m9 - m7 * m5 * m3 + (m2 * m6 * m7 - m4 * m2 * m9) + (m3 * m4 * m8 - m * m8 * m6);
    if (bits(determinant) == (s32)(s32)0x80000000 || bits(determinant) == 0) return false;
    f32 inverseDeterminant = 1.0f / determinant;
    f32 x3 = (m5 * m9 - m8 * m6) * inverseDeterminant;
    f32 x4 = -((m2 * m9 - m8 * m3) * inverseDeterminant);
    f32 x5 = (m2 * m6 - m5 * m3) * inverseDeterminant;
    f32 x6 = -((m4 * m9 - m7 * m6) * inverseDeterminant);
    f32 x7 = (m * m9 - m7 * m3) * inverseDeterminant;
    f32 x8 = -((m * m6 - m4 * m3) * inverseDeterminant);
    f32 x9 = (m4 * m8 - m7 * m5) * inverseDeterminant;
    f32 m10 = in->m[0][3];
    f32 x10 = -((m * m8 - m7 * m2) * inverseDeterminant);
    f32 x11 = (m * m5 - m4 * m2) * inverseDeterminant;
    f32 m11 = in->m[1][3];
    f32 m12 = in->m[2][3];
    out->m[0][0] = x3;
    out->m[0][1] = x4;
    out->m[0][2] = x5;
    out->m[0][3] = -(x3 * m10) - x4 * m11 - x5 * m12;
    out->m[1][0] = x6;
    out->m[1][1] = x7;
    out->m[1][2] = x8;
    out->m[1][3] = -(x6 * m10) - x7 * m11 - x8 * m12;
    out->m[2][0] = x9;
    out->m[2][1] = x10;
    out->m[2][2] = x11;
    out->m[2][3] = -(x9 * m10) - x10 * m11 - x11 * m12;
    return true;
}

void cfl::setProjectionMatrix(sead::Matrix44f* matrix)
{
    s32 commands[20];
    u32* lastCommands;
    s32 isCopy;
    s32 lastSize;
    s32 header = sCflProjectionRegister | (s32)0x80000000;
    if (sIsCflUniformReversed) {
        copy<4>((void*)((s32)commands + 64), (void*)cCflMatrix44CommandHead);
        field<s32>(commands, 0x40) = header;
        field<s32>(commands, 0x48) = bits(matrix->m[0]);
        nngxAddCmdlist((void*)((s32)commands + 64), 16, true);
        nngxAddCmdlist(&matrix->m[1], 0x3C, true);
        lastCommands = &cCflMatrix44CommandPadding;
        isCopy = 1;
        lastSize = 4;
    } else {
        memcpy(commands, (void*)cCflMatrix44Command, 0x50);
        field<s32>(commands, 0x0) = header;
        isCopy = 1;
        lastSize = 0x50;
        field<s32>(commands, 0x8) = bits(matrix->m[3]);
        field<s32>(commands, 0x10) = bits(matrix->m[2]);
        field<s32>(commands, 0x14) = bits(matrix->m[1]);
        field<s32>(commands, 0x18) = bits(matrix->m[0]);
        field<s32>(commands, 0x1C) = bits(matrix->m[7]);
        field<s32>(commands, 0x20) = bits(matrix->m[6]);
        field<s32>(commands, 0x24) = bits(matrix->m[5]);
        field<s32>(commands, 0x28) = bits(matrix->m[4]);
        field<s32>(commands, 0x2C) = bits(matrix->m[11]);
        field<s32>(commands, 0x30) = bits(matrix->m[10]);
        field<s32>(commands, 0x34) = bits(matrix->m[9]);
        field<s32>(commands, 0x38) = bits(matrix->m[8]);
        field<s32>(commands, 0x3C) = bits(matrix->m[15]);
        field<s32>(commands, 0x40) = bits(matrix->m[14]);
        field<s32>(commands, 0x44) = bits(matrix->m[13]);
        field<s32>(commands, 0x48) = bits(matrix->m[12]);
        lastCommands = (u32*)commands;
    }
    nngxAddCmdlist(lastCommands, lastSize, isCopy);
}

void glGetTexParameteriv(s32 target, s32 name, s32* params)
{
    nngx::TextureNode* value;
    nngx::ContextState* sContextState2 = sContextState;
    nngx::TextureState* texture = sTextureState;
    if (target - 0xD00 == 0xE1) {
        s32 activeTexture = sContextState2->mActiveTexture;
        if (sContextState2->mTextureBindings2D[activeTexture] != 0) texture = (nngx::TextureState*)texture->mBoundTextures2D[activeTexture];
        texture = (nngx::TextureState*)texture->mDefaultTexture2D;
        if (name == 0x6790) {
            value = texture->mNodes[9];
            goto L80;
        }
        if (name != 0x2803) {
            if (name > 0x2803) {
                if (name - 0x8103 == 0x37) goto L5F;
                if (name - 0x813A == 0x57) goto L61;
                if (name - 0x843A != 0xC7) return;
                goto L7D;
            }
            if (name - 0x1000 == 4) goto L4D;
            if (name - 0x2404 == 0x3FC) goto L49;
            if (name - 0x2800 == 1) {
                value = (nngx::TextureNode*)texture->mDefaultTextureCube;
                goto L80;
            }
            if (name - 0x2800 != 2) return;
            goto L4B;
        }
    } else {
        if (target - 0x84E1 != 0x32) return;
        s32 activeTexture2 = sContextState2->mActiveTexture;
        texture = sContextState2->mTextureBindingsCube[activeTexture2] != 0 ? (nngx::TextureState*)texture->mBoundTexturesCube[activeTexture2]->mObject : (nngx::TextureState*)texture->mDefaultTextureCube;
        if (name == 0x6790) {
            *params = (s32)texture->mNodes[9];
            params[1] = (s32)texture->mNodes[26];
            params[2] = (s32)texture->mNodes[43];
            params[3] = (s32)texture->mNodes[60];
            params[4] = (s32)texture->mNodes[77];
            texture = (nngx::TextureState*)texture->mNodes[94];
            params[5] = (s32)texture;
            return;
        }
        if (name != 0x2803) {
            if (name > 0x2803) {
                if (name - 0x8103 == 0x37) goto L5F;
                if (name - 0x813A == 0x57) goto L61;
                if (name - 0x843A != 0xC7) return;
                goto L7D;
            }
            if (name - 0x1000 == 4) goto L4D;
            if (name - 0x2404 == 0x3FC) goto L49;
            if (name - 0x2800 == 1) {
                texture = (nngx::TextureState*)texture->mDefaultTextureCube;
                *params = (s32)texture;
                return;
            }
            if (name - 0x2800 == 2) goto L4B;
            return;
        }
    }
    value = (nngx::TextureNode*)texture->mDeletedCollection;
    goto L80;
L5F:;
    value = texture->mNodes[1];
    goto L80;
L61:;
    value = (nngx::TextureNode*)field<u8>(texture, 0x30);
    goto L80;
L7D:;
    value = (nngx::TextureNode*)toInt(flt((s32)texture->mNodes[6]));
    goto L80;
L4D:;
    *params = toInt(flt((s32)texture->mNodes[2]));
    params[1] = toInt(flt((s32)texture->mNodes[3]));
    params[2] = toInt(flt((s32)texture->mNodes[4]));
    params[3] = toInt(flt((s32)texture->mNodes[5]));
    return;
L49:;
    value = (nngx::TextureNode*)texture->mDefaultTexture2D;
    goto L80;
L4B:;
    value = (nngx::TextureNode*)texture->mDefaultCollection;
L80:;
    *params = (s32)value;
    return;
}

s32 nn::fs::FileBase::tryRead(s32* readSize, void* buffer, u32 size)
{
    s32 readNow;
    s32 result;
    u32 restSize = size;
    s32 totalSize = 0;
    if ((s32)restSize != 0) {
        void* destination = buffer;
        for (;;) {
            result = nn::fs::readFile(&readNow, (void*)(mFile & ~1), mPositionLow, mPositionHigh, destination, restSize);
            if ((s32)((u32)result >> 0x1F) != 0) return result;
            s32 chunkSize = readNow;
            u32 positionLow = mPositionLow;
            totalSize += chunkSize;
            s32 newPositionHigh = mPositionHigh + (chunkSize >> 0x1F) + ((u32)(positionLow + chunkSize) < (u32)chunkSize);
            mPositionLow = positionLow + chunkSize;
            mPositionHigh = newPositionHigh;
            s32 lastChunkSize = readNow;
            if (lastChunkSize == (s32)restSize || lastChunkSize == 0) break;
            destination = (u8*)destination + lastChunkSize;
            restSize -= lastChunkSize;
        }
    }
    result = 0;
    *readSize = totalSize;
    return result;
}

CflResult cfl::waitAsync()
{
    CflResult sCflLastResult2;
    do {
        sCflLastResult2 = sCflLastResult;
        if (sCflManager) {
            bool isBusy = cfl::isBusy();
            if (isBusy) {
                sCflLastResult2 = cCflResult_Busy;
            } else {
                cfl::Manager* sCflManager2 = sCflManager;
                s32* suspendFlags = !sCflManager2 ? &sCflLastSuspendFlags : &sCflManager2->mSuspendFlags;
                if ((*suspendFlags & 4) == 0) {
                    s32* suspendFlags2 = !sCflManager2 ? &sCflLastSuspendFlags : &sCflManager2->mSuspendFlags;
                    if ((*suspendFlags2 & 8) == 0) {
                        sCflLastResult2 = sCflManager2->mResult;
                        goto L19;
                    }
                }
                sCflLastResult2 = cCflResult_Canceled;
            }
        }
    L19:;
    } while (sCflLastResult2 == cCflResult_Busy);
    return sCflLastResult2;
}

void cfl::finalizeAfterClose(cfl::FileAccessor* file)
{
    cfl::finalize();
}

void cfl::finalize()
{
    cfl::finalizeImpl(false);
}

bool cfl::isHighResolution()
{
    return sIsCflHighResolution;
}

cfl::MiiDataOfficial* cfl::getOfficialData(s32 index, bool isCheckSpecial)
{
    cfl::CharInfo charInfo;
    s32 result = 0;
    if ((u32)index < 0x64 && cfl::isInitialized()) {
        cfl::Database* sCflDatabase2 = sCflDatabase;
        if (sCflDatabase2) {
            s32 isAvailable = 0;
            if (!cfl::isSuspended(1) && !cfl::isSuspended(0)) isAvailable = 1;
            if (isAvailable != 0) {
                s32 officialData = (s32)((u8*)sCflDatabase2 + index * 92);
                if (!cfl::isCreateIDEmpty((cfl::CreateID*)(officialData + 0x14))) {
                    cfl::unpackCharInfo(&charInfo, (cfl::MiiDataCore*)(officialData + 8), true, (u16*)(officialData + 0x50));
                    if (cfl::isCharInfoValid(&charInfo, true) && !cfl::isTemporaryMii(&charInfo.mCreateID) && (!isCheckSpecial || cfl::isNormalMii(&charInfo.mCreateID) || sIsSpecialMiiAllowed)) result = officialData + 8;
                }
            }
        }
    }
    return (cfl::MiiDataOfficial*)result;
}

f32 sinF(f32 angle)
{
    s32 quadrant;
    s32 raw = bits(angle);
    if ((u32)(raw << 1) < 0x7E921FB6) {
        quadrant = (u32)(raw << 1) < 0x73000000 ? -1 : 0;                // so small that nothing has to be worked out
    } else if ((u32)(raw & 0x7FFFFFFF) < 0x46490E49) {
        f32 turns = angle * 0.63661975f;
        turns = raw < 0 ? turns - 8388608.0f + 8388608.0f : turns + 8388608.0f - 8388608.0f;
        quadrant = toInt(turns) & 3;
        angle = angle - turns * 1.5703125f - turns * 0.0004837513f - turns * 7.5495336e-8f - turns * 2.563344e-12f;
    } else {
        angle = reduceAngleF(&quadrant, raw, angle);
    }
    if (quadrant < 0) {
        u32 size = bits(angle) << 1;
        if (size > 0xFF000000) return angle + angle;
        if (size == 0xFF000000) {
            setErrno(1);
            return 0.0f / 0.0f;
        }
        if (classifyFloat(bits(angle)) == 4) underflowF();
        return angle;
    }
    f32 square = angle * angle;
    f32 result = (quadrant & 1) != 0 ? 1.0f + square * (-0.49999896f + square * (0.041656293f + square * -0.0013597823f)) : angle + angle * ((-0.16666651f + square * (0.008331979f - square * 0.00019495636f)) * square);
    return (quadrant & 2) != 0 ? -result : result;
}

f32 cosF(f32 angle)
{
    s32 quadrant;
    f32 result;
    s32 angleBits = bits(angle);
    if (0x7E921FB6 <= (u32)(angleBits << 1)) {
        if (0x46490E49 <= (u32)(angleBits & 0x7FFFFFFF)) {
            angle = reduceAngleF(&quadrant, angleBits, angle);
        } else {
            f32 scaledAngle = angle * 0.63661975f;
            f32 roundedQuadrant = (angleBits & (s32)0x80000000) != 0 ? scaledAngle - 8388608.0f + 8388608.0f : scaledAngle + 8388608.0f - 8388608.0f;
            quadrant = toInt(roundedQuadrant) & 3;
            angle = angle - roundedQuadrant * 1.5703125f - roundedQuadrant * 0.0004837513f - roundedQuadrant * 7.5495336e-8f - roundedQuadrant * 2.563344e-12f;
        }
    } else {
        quadrant = 0x73000000 > (u32)(angleBits << 1) ? -1 : 0;
    }
    s32 quadrantNum = quadrant;
    f32 remainder = angle;
    if (quadrantNum < 0) {
        s32 shiftedBits = bits(remainder) << 1;
        if ((u32)shiftedBits > (u32)(s32)(s32)0xFF000000) return remainder + remainder;
        if ((u32)shiftedBits < (u32)(s32)(s32)0xFF000000) return 1.0f;
        setErrno(1);
        return 0.0f / 0.0f;
    }
    if ((quadrantNum & 1) == 0) {
        result = 1.0f + remainder * remainder * (-0.49999896f + remainder * remainder * (0.041656293f + remainder * remainder * -0.0013597823f));
        if ((quadrantNum & 2) == 0) return result;
    } else {
        result = remainder + remainder * ((-0.16666651f + remainder * remainder * (0.008331979f - remainder * remainder * 0.00019495636f)) * (remainder * remainder));
        if ((quadrantNum & 2) != 0) return result;
    }
    return -result;
}

void nn::fs::closeFile(void* file)
{
    if (!file) return;
    vcall<void>(file, 0x20);
}

s32 nn::fs::FileBase::tryGetSize(s64* size)
{
    s32 fileSize[3];
    s32 result = nn::fs::getFileSize((s64*)fileSize, (void*)(mFile & ~1));
    if ((result >> 0x1F) + 1 == 0) {
        mSizeLow = 0;
        mSizeHigh = 0;
    } else {
        copy<2>(&mSizeLow, fileSize);
        copy<2>(size, fileSize);
    }
    return result;
}

s32 nn::fs::FileBase::tryOpen(const char16* path, s32 openMode)
{
    s32 pathParam[3];
    s32 fileHandle;
    char16 letter;
    const char16* localPath = path;
    void* archive = nn::fs::findArchive(path);
    if (!archive) return (s32)(s32)0xC8804465;
    do {
        letter = *localPath;
        localPath = &localPath[1];
    } while (letter != 0x3A);
    field<s32>(pathParam, 0x0) = 4;
    field<s32>(pathParam, 0x4) = (s32)localPath;
    field<s32>(pathParam, 0x8) = (al::getStringLength(localPath) + 1) * 2;
    s32 result = vcall<s32>(archive, 0x0, (s32)&fileHandle, (s32)pathParam, openMode);
    s32 level = (u32)result >> 0x1E & 1;
    s32 isFailed = (u32)result >> 0x1F;
    if (isFailed == 0) {
        result = fileHandle;
        mFile = result;
    }
    if (isFailed == 0) result = 0;
    return result;
}

s32 mbstowcs(const char16* dst, const char* src, u32 num)
{
    u16 wideLetter;
    s32 result;
    const char16* destination;
    const char* source = src;
    s32 wideNum = 0;
    for (;;) {
        if (!dst || num > (u32)wideNum) {
            char letter = *source;
            source = &source[1];
            result = _mbrtowc(&wideLetter, letter, NULL);
            if (result == -1) break;
            if (result == -2) continue;
            if (dst) {
                result = wideLetter;
                destination = &dst[wideNum];
            }
            wideNum++;
            if (dst) *((char16*)destination) = result;
            if (wideLetter != 0) continue;
            wideNum--;
        }
        result = wideNum;
        break;
    }
    return result;
}

CflResult cfl::mountResource()
{
    if (!sIsCflResourceMounted) {
        if ((u32)nn::fs::getContentArchiveWorkSize(0, 0, 0x10202, 0x4009B, 0, 2, 2) > 128) nn::dbg::breakAsPanic();
        s32 result = nn::fs::mountContentArchive("$CFLRES:", 0, 0x10202, 0x4009B, 0, 2, 2, (void*)sCflResourceArchiveBuffer, 128);
        if ((result & (s32)0x80000000) < 0) {
            if ((s32)((u32)result >> 0x1F) != 0) nn::applet::handleFailedResult(result);
            return cCflResult_FileError;
        }
        sIsCflResourceMounted = true;
    }
    return cCflResult_Success;
}

bool cfl::isSuspended(s32 kind)
{
    cfl::Manager* sCflManager2 = sCflManager;
    s32 isSuspended = *(!sCflManager2 ? &sCflLastSuspendFlags : &sCflManager2->mSuspendFlags) & lsl(1, kind);
    if (isSuspended != 0) isSuspended = 1;
    return isSuspended;
}

enum { cMiddleDBMagic = 0x444D4643 };                                      // CFMD

enum { cOfficialMiiNum = 100, cDefaultMiiNum = 6 };

// Miis that a program has collected.
struct MiddleDB
{
    u32 mMagic; // 0
    u8 unk4[0x8];
    cfl::MiiDataOfficial* mMiis; // C
    u16 mMaxNum; // 10
    u16 mNum; // 12
};

static CflResult readOfficialMii(cfl::CharInfo* charInfo, u32 index)
{
    if (charInfo == NULL || index >= cOfficialMiiNum) return cCflResult_InvalidParam;
    cfl::MiiDataOfficial* mii = cfl::getOfficialData(index, true);
    if (mii == NULL) return cCflResult_InvalidData;
    cfl::unpackCharInfo(charInfo, mii, true, mii->mCreatorName);
    return cfl::isCharInfoValid(charInfo, true) ? cCflResult_Success : cCflResult_InvalidData;
}

static bool readMiddleMii(cfl::CharInfo* charInfo, const MiddleDB* database, s32 index)
{
    if ((u32)index >= database->mMaxNum || database->mNum == 0) return false;
    const cfl::MiiDataOfficial* mii = &database->mMiis[index];
    if (cfl::isCreateIDEmpty((cfl::CreateID*)&mii->mCreateID)) return false;
    cfl::unpackCharInfo(charInfo, (cfl::MiiDataCore*)mii, true, (u16*)mii->mCreatorName);
    return true;
}

CflResult cfl::getCharInfo(cfl::CharInfo* charInfo, CflDataSource source, void* data, s32 index)
{
    if (!cfl::isInitialized()) return cCflResult_NotInitialized;

    u32 magic = 0;
    if (data != NULL) memcpy(&magic, data, sizeof(magic));

    CflResult result = cCflResult_NotInitialized;
    switch (source) {
    case cCflDataSource_Official:
        result = readOfficialMii(charInfo, index);
        break;
    case cCflDataSource_Default: {
        if ((u32)index >= cDefaultMiiNum) return cCflResult_InvalidParam;
        cfl::MiiDataOfficial* mii = cfl::getDefaultMii((cfl::DefaultMiiList*)&sDefaultMiiNum, index);
        cfl::unpackCharInfo(charInfo, mii, true, mii->mCreatorName);
        result = cCflResult_Success;
        break;
    }
    case cCflDataSource_MiddleDB:
        if (data == NULL || magic != cMiddleDBMagic) return cCflResult_InvalidParam;
        result = readMiddleMii(charInfo, (const MiddleDB*)data, index) ? cCflResult_Success : cCflResult_InvalidData;
        break;
    case cCflDataSource_StoreDataOfficial:
    case cCflDataSource_StoreData: {
        if (data == NULL || magic == cMiddleDBMagic) return cCflResult_InvalidParam;
        const cfl::StoreData* storeData = &((const cfl::StoreData*)data)[index];
        if (cfl::calcCrc16(0, (void*)storeData, sizeof(cfl::StoreData)) != 0) return cCflResult_InvalidData;
        u16 officialIndex;
        if (source == cCflDataSource_StoreDataOfficial && cfl::findOfficialMii(&officialIndex, (cfl::CreateID*)&storeData->mCreateID)) {
            result = readOfficialMii(charInfo, officialIndex);
        } else {
            cfl::unpackCharInfo(charInfo, (cfl::MiiDataCore*)storeData, true, (u16*)storeData->mCreatorName);
            result = cCflResult_Success;
        }
        break;
    }
    }
    if (result != cCflResult_Success) return result;
    if (cfl::isCreateIDEmpty(&charInfo->mCreateID) || !cfl::isCharInfoValid(charInfo, true)) return cCflResult_InvalidData;
    return cCflResult_Success;
}

cfl::Manager* cfl::getManager()
{
    return sCflManager;
}

bool cfl::isBusy()
{
    bool isBusy = cfl::isInitialized();
    if (isBusy) {
        cfl::Manager* manager = cfl::getManager();
        isBusy = manager->mIsBusy;
    }
    return isBusy;
}

bool cfl::isInitialized()
{
    s32 sCflManager2 = (s32)sCflManager;
    if (sCflManager2 != 0) sCflManager2 = 1;
    return sCflManager2;
}

void nngxGetAllocator(void** allocator, void** deallocator)
{
    if (allocator) *allocator = sNngxAllocator;
    if (deallocator) *deallocator = sNngxDeallocator;
}

void cfl::deleteTexture(cfl::Texture* texture)
{
    void* deallocator;
    s32 id = texture->mId;
    if (id != 0) {
        if (texture->mOwnsMemory != 0) {
            s32 data = texture->mData;
            s32 memoryArea = texture->mMemoryArea;
            nngxGetAllocator(NULL, &deallocator);
            ((void (*)(s32, s32, s32, s32))deallocator)(memoryArea, 0x101, id, data);
        }
        texture->mId = 0;
        texture->mWidth = 0;
        texture->mHeight = 0;
        texture->mOwnsMemory = 0;
    }
}
