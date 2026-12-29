#include "Library/Nn/DateTime.hpp"

#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/Crt/StringCompare.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/BufferState.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/CommandListCallback.hpp"
#include "Library/Nn/CommandRequest.hpp"
#include "Library/Nn/ExceptionGlobals.hpp"
#include "Library/Nn/GxLowRequest.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nn/NngxShader.hpp"
#include "Library/Nn/NngxState.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/NngxTextureCube.hpp"
#include "Library/Nn/NngxTextureObject.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/ProgramState.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Nn/TextureCollection.hpp"
#include "Library/Nn/VertexStateCollection.hpp"
#include "Library/Nw/GlGetFramebuffer.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/TextureImage.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Resource/ByamlStringTableIter.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Raw.hpp"
#include "Scene/FileLoader.hpp"
#include "System/Application.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

extern u8 data_003A2040[];
extern s32 data_003A2044[];
extern s32 data_003A204C[];
extern u8 data_003A2F7C[];
extern u8 data_003A421C[];
extern s32 data_0041D0FC;
extern s32 data_0041D100;
extern s32 data_00420160[];
extern u8 data_00421254[];
extern u8 data_0042126C[];

bool al::FileLoader::isExistFile(const sead::SafeString& path, sead::FileDevice* device)
{
    s32 isExist[1];
    sead::FileDevice* fileDevice = device;
    if (!fileDevice) fileDevice = mFileDevice;
    field<u8>(isExist, 0x0) = 0;
    fileDevice->tryIsExistFile((bool*)isExist, path);
    return field<s8>(isExist, 0x0);
}

s32 nn::fnd::DateTime::getDay()
{
    s32 day;
    s32 timeLow = field<s32>(this, 0x0);
    nn::fnd::convertDaysToDate(NULL, NULL, &day, (s32)(join(timeLow + 0x7CFC8400, field<s32>(this, 0x4) + ((u32)(timeLow + 0x7CFC8400) < (u32)0x7CFC8400) + 0x395F) / join(0x5265C00, 0)) - 0xB2407);
    return day;
}

s32 nn::fnd::DateTime::getHour()
{
    s32 timeLow = field<s32>(this, 0x0);
    s32 v2 = (s32)(((s64)0x4A90BE59 * (s32)(join(timeLow + 0x7CFC8400, field<s32>(this, 0x4) + ((u32)(timeLow + 0x7CFC8400) < (u32)0x7CFC8400) + 0x395F) % join(0x5265C00, 0))) >> 32);
    s32 hours = (v2 >> 0x14) - (v2 >> 0x1F);
    s32 v4 = (s32)(((s64)0x2AAAAAAB * hours) >> 32);
    s32 days = (v4 >> 2) - (v4 >> 0x1F);
    return hours + (days - (days << 2) << 3);
}

s32 nn::fnd::DateTime::getYear()
{
    s32 year;
    s32 timeLow = field<s32>(this, 0x0);
    nn::fnd::convertDaysToDate(&year, NULL, NULL, (s32)(join(timeLow + 0x7CFC8400, field<s32>(this, 0x4) + ((u32)(timeLow + 0x7CFC8400) < (u32)0x7CFC8400) + 0x395F) / join(0x5265C00, 0)) - 0xB2407);
    return year;
}

s32 nn::fnd::DateTime::getMonth()
{
    s32 month;
    s32 timeLow = field<s32>(this, 0x0);
    nn::fnd::convertDaysToDate(NULL, &month, NULL, (s32)(join(timeLow + 0x7CFC8400, field<s32>(this, 0x4) + ((u32)(timeLow + 0x7CFC8400) < (u32)0x7CFC8400) + 0x395F) / join(0x5265C00, 0)) - 0xB2407);
    return month;
}

s32 nn::fnd::DateTime::getMinute()
{
    s32 timeLow = field<s32>(this, 0x0);
    s32 v2 = (s32)(((s64)0x45E7B273 * (s32)(join(timeLow + 0x7CFC8400, field<s32>(this, 0x4) + ((u32)(timeLow + 0x7CFC8400) < (u32)0x7CFC8400) + 0x395F) % join(0x5265C00, 0))) >> 32);
    s32 minutes = (v2 >> 0xE) - (v2 >> 0x1F);
    s32 v4 = (s32)((join(0, minutes) + (s64)(s32)(s32)0x88888889 * minutes) >> 32);
    s32 hours = (v4 >> 5) - (v4 >> 0x1F);
    return minutes + (hours - (hours << 4) << 2);
}

s32 nn::fnd::DateTime::getSecond()
{
    s32 timeLow = field<s32>(this, 0x0);
    s32 v2 = (s32)(((s64)0x10624DD3 * (s32)(join(timeLow + 0x7CFC8400, field<s32>(this, 0x4) + ((u32)(timeLow + 0x7CFC8400) < (u32)0x7CFC8400) + 0x395F) % join(0x5265C00, 0))) >> 32);
    s32 seconds = (v2 >> 6) - (v2 >> 0x1F);
    s32 v4 = (s32)((join(0, seconds) + (s64)(s32)(s32)0x88888889 * seconds) >> 32);
    s32 minutes = (v4 >> 5) - (v4 >> 0x1F);
    return seconds + (minutes - (minutes << 4) << 2);
}

s32 nngx::initializeFrameBufferState(nngx::FrameBufferState* state)
{
    s32 v;
    sFrameBufferState = state;
    void* sNngxAllocator2 = sNngxAllocator;
    if (!sNngxAllocator2) {
        v = 0;
    } else {
        v = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 0x28);
    }
    if (v == 0) return -1;
    field<s32>(v, 0x0) = 0;
    field<s32>(v, 0x4) = 0;
    field<s32>(v, 0x8) = 0;
    field<s32>(v, 0xC) = 0;
    field<s32>(v, 0x10) = 0;
    field<s32>(v, 0x14) = 0;
    field<s32>(v, 0x18) = 0;
    field<s32>(v, 0x1C) = 0;
    field<s32>(v, 0x20) = 0;
    field<s32>(v, 0x24) = 0;
    field<s32>(v, 0x0) = 0;
    field<s32>(v, 0x10) = 0;
    field<s32>(v, 0x20) = 0;
    field<s32>(v, 0x24) = 0;
    nngx::FrameBufferState* sFrameBufferState2 = sFrameBufferState;
    sFrameBufferState2->mFrameBuffers = (nngx::FrameBuffer*)v;
    sFrameBufferState2->mRenderBuffers = NULL;
    sFrameBufferState2->mBoundFrameBuffer = (nngx::FrameBuffer*)v;
    sFrameBufferState2->mBoundRenderBuffer = NULL;
    return 0;
}

s32 nngx::initializeProgramState(void* state)
{
    s32 v16;
    s32 j;
    s32 n;
    s32* p4;
    nngx::ProgramState* sProgramState3;
    sProgramState = (nngx::ProgramState*)state;
    __aeabi_memclr(state, 0x1774);
    sNextShaderId = 1;
    sLastHasGeometryShader = -1;
    sNextProgramId = 1;
    s32 v3 = 0;
    if ((s32&)data_003A2F7C != -1) {
        do {
            s32 v4 = (v3 << 4) + (s32)data_003A2F7C;
            v3++;
            s32 v5 = field<s32>(v4, 0x0);
            s32 v6 = v5 * 3;
            data_00420160[v6] = field<s32>(v4, 0x4);
            s32 v7 = (v6 << 2) + (s32)data_00420160;
            field<s32>(v7, 0x4) = field<s32>(v4, 0x8);
            field<s32>(v7, 0x8) = field<s32>(v4, 0xC);
        } while (((s32*)&data_003A2F7C)[v3 * 4] != -1);
    }
    s32 i = 0;
    if ((s32&)data_003A421C != -1) {
        do {
            s32 v8 = (i << 3) + (s32)data_003A421C;
            i++;
            sRegisterAddresses[field<s32>(v8, 0x0)] = field<s32>(v8, 0x4);
        } while (((s32*)&data_003A421C)[i * 2] != -1);
    }
    nngx::ProgramState* sProgramState2 = sProgramState;
    sProgramState2->mDefaultRegisterValues[41] = 0x1000;
    sProgramState2->mDefaultRegisterMasks[41] = 2;
    sProgramState2->mDefaultRegisterValues[42] = 0;
    sProgramState2->mDefaultRegisterMasks[42] = 0xF;
    sProgramState2->mDefaultRegisterValues[43] = 0;
    sProgramState2->mDefaultRegisterMasks[43] = 0xF;
    sProgramState2->mDefaultRegisterValues[44] = 9;
    sProgramState2->mDefaultRegisterMasks[44] = 0xF;
    sProgramState2->mDefaultRegisterValues[45] = 0;
    sProgramState2->mDefaultRegisterMasks[45] = 0xF;
    sProgramState2->mDefaultRegisterValues[46] = 0;
    sProgramState2->mDefaultRegisterMasks[46] = 0xF;
    sProgramState2->mDefaultRegisterValues[47] = 0;
    sProgramState2->mDefaultRegisterMasks[47] = 0xF;
    sProgramState2->mDefaultRegisterValues[48] = 0x1C00301;
    sProgramState2->mDefaultRegisterMasks[48] = 0xF;
    sProgramState2->mDefaultRegisterValues[49] = (s32)(s32)0xE0C08000;
    sProgramState2->mDefaultRegisterMasks[49] = 0xF;
    sProgramState2->mDefaultRegisterValues[91] = 0x3C00;
    sProgramState2->mDefaultRegisterMasks[91] = 0xF;
    sProgramState2->mDefaultRegisterValues[25] = 0;
    sProgramState2->mDefaultRegisterMasks[25] = 0xF;
    sProgramState2->mDefaultRegisterValues[26] = 0x1F1F1F1F;
    sProgramState2->mDefaultRegisterMasks[26] = 0xF;
    sProgramState2->mDefaultRegisterValues[27] = 0x1F1F1F1F;
    sProgramState2->mDefaultRegisterMasks[27] = 0xF;
    sProgramState2->mDefaultRegisterValues[28] = 0x1F1F1F1F;
    sProgramState2->mDefaultRegisterMasks[28] = 0xF;
    sProgramState2->mDefaultRegisterValues[29] = 0x1F1F1F1F;
    sProgramState2->mDefaultRegisterMasks[29] = 0xF;
    sProgramState2->mDefaultRegisterValues[30] = 0x1F1F1F1F;
    sProgramState2->mDefaultRegisterMasks[30] = 0xF;
    sProgramState2->mDefaultRegisterValues[31] = 0x1F1F1F1F;
    sProgramState2->mDefaultRegisterMasks[31] = 0xF;
    sProgramState2->mDefaultRegisterValues[32] = 0x1F1F1F1F;
    sProgramState2->mDefaultRegisterMasks[32] = 0xF;
    sProgramState2->mDefaultRegisterValues[39] = 1;
    sProgramState2->mDefaultRegisterMasks[39] = 0xF;
    sProgramState2->mDefaultRegisterValues[23] = 0xBF0000;
    sProgramState2->mDefaultRegisterMasks[23] = 0xF;
    sProgramState2->mDefaultRegisterValues[24] = 0;
    sProgramState2->mDefaultRegisterMasks[24] = 0xF;
    sProgramState2->mDefaultRegisterValues[33] = 0;
    sProgramState2->mDefaultRegisterMasks[33] = 0xF;
    sProgramState2->mDefaultRegisterValues[34] = 0;
    sProgramState2->mDefaultRegisterMasks[34] = 0xF;
    sProgramState2->mDefaultRegisterValues[35] = 0;
    sProgramState2->mDefaultRegisterMasks[35] = 0xF;
    sProgramState2->mDefaultRegisterValues[36] = 0;
    sProgramState2->mDefaultRegisterMasks[36] = 0xF;
    sProgramState2->mDefaultRegisterValues[37] = 0;
    sProgramState2->mDefaultRegisterMasks[37] = 0xF;
    for (j = 0x5C; (u32)j <= 0xB3; j++) {
        s32 v9 = j;
        if (v9 != 0x8D) {
            if (v9 > 0x8D) {
                s32 v10 = j;
                if (v10 == 0xA3) goto LC9;
                if (v10 > 0xA3) {
                    s32 v11 = j;
                    if (v11 == 0xAE) goto LC9;
                    if (v11 > 0xAE) {
                        if (j != 0xB0) {
                            if (j == 0xB1) goto LCD;
                            if (j != 0xB3) goto LD4;
                            goto LC1;
                        }
                    } else if (j != 0xA5) {
                        if (j == 0xA6) goto LCD;
                        if (j != 0xA8) goto LD4;
                        goto LC1;
                    }
                } else {
                    s32 v12 = j;
                    if (v12 == 0x98) goto LC9;
                    if (v12 > 0x98) {
                        if (j != 0x9A) {
                            if (j == 0x9B) goto LCD;
                            if (j != 0x9D) goto LD4;
                            goto LC1;
                        }
                    } else if (j != 0x8F) {
                        if (j == 0x90) goto LCD;
                        if (j != 0x92) goto LD4;
                        goto LC1;
                    }
                }
            } else {
                s32 v13 = j;
                if (v13 == 0x77) goto LC9;
                if (v13 > 0x77) {
                    s32 v14 = j;
                    if (v14 == 0x82) goto LC9;
                    if (v14 > 0x82) {
                        if (j != 0x84) {
                            if (j == 0x85) goto LCD;
                            if (j != 0x87) goto LD4;
                            goto LC1;
                        }
                    } else if (j != 0x79) {
                        if (j == 0x7A) goto LCD;
                        if (j != 0x7C) goto LD4;
                        goto LC1;
                    }
                } else {
                    s32 v15 = j;
                    if (v15 == 0x6C) goto LC9;
                    if (v15 > 0x6C) {
                        if (j != 0x6E) {
                            if (j == 0x6F) goto LCD;
                            if (j != 0x71) goto LD4;
                            goto LC1;
                        }
                    } else {
                        if (j == 0x61) goto LC9;
                        if (j != 0x63) {
                            if (j == 0x64) goto LCD;
                            if (j != 0x66) goto LD4;
                            goto LC1;
                        }
                    }
                }
            }
            v16 = 0x800;
            goto LC2;
        LCD:;
            sProgramState2->mDefaultRegisterValues[j] = 1;
            sProgramState2->mDefaultRegisterMasks[j] = 0xF;
            goto LDA;
        LD4:;
            sProgramState2->mDefaultRegisterValues[j] = 0;
            sProgramState2->mDefaultRegisterMasks[j] = 0xF;
            goto LDA;
        LC1:;
            v16 = 0x3F000;
            goto LC2;
        }
    LC9:;
        v16 = 0x3C00;
    LC2:;
        sProgramState2->mDefaultRegisterValues[j] = v16;
        sProgramState2->mDefaultRegisterMasks[j] = 0xF;
    LDA:;
    }
    sProgramState2->mDefaultRegisterValues[94] = 0xCC330CC;
    sProgramState2->mDefaultRegisterMasks[94] = 0xF;
    u8* p = &sProgramState2->mDefaultRegisterMasks[50];
    sProgramState2->mDefaultRegisterValues[180] = 0xA0280A;
    sProgramState2->mDefaultRegisterMasks[180] = 0xF;
    sProgramState2->mDefaultRegisterValues[181] = 0;
    sProgramState2->mDefaultRegisterMasks[181] = 0xF;
    sProgramState2->mDefaultRegisterValues[184] = 1;
    sProgramState2->mDefaultRegisterMasks[184] = 0xF;
    sProgramState2->mDefaultRegisterValues[182] = (s32)(s32)0x88000400;
    sProgramState2->mDefaultRegisterMasks[182] = 0xF;
    sProgramState2->mDefaultRegisterValues[183] = -1;
    sProgramState2->mDefaultRegisterMasks[183] = 0xF;
    sProgramState2->mDefaultRegisterValues[186] = 0;
    sProgramState2->mDefaultRegisterMasks[186] = 0xF;
    sProgramState2->mDefaultRegisterValues[187] = 0;
    sProgramState2->mDefaultRegisterMasks[187] = 0xF;
    sProgramState2->mDefaultRegisterValues[185] = 0x2222222;
    sProgramState2->mDefaultRegisterMasks[185] = 0xF;
    sProgramState2->mDefaultRegisterValues[188] = 0;
    sProgramState2->mDefaultRegisterMasks[188] = 0xF;
    sProgramState2->mDefaultRegisterValues[80] = 0;
    sProgramState2->mDefaultRegisterMasks[80] = 0xF;
    sProgramState2->mDefaultRegisterValues[81] = 0;
    sProgramState2->mDefaultRegisterMasks[81] = 0xF;
    sProgramState2->mDefaultRegisterValues[82] = 0x3C00;
    sProgramState2->mDefaultRegisterMasks[82] = 0xF;
    sProgramState2->mDefaultRegisterValues[85] = 0;
    sProgramState2->mDefaultRegisterMasks[85] = 0xF;
    sProgramState2->mDefaultRegisterValues[86] = 0;
    sProgramState2->mDefaultRegisterMasks[86] = 0xF;
    sProgramState2->mDefaultRegisterValues[87] = 0x100;
    sProgramState2->mDefaultRegisterMasks[87] = 0xF;
    sProgramState2->mDefaultRegisterValues[88] = 0xA00;
    sProgramState2->mDefaultRegisterMasks[88] = 7;
    sProgramState2->mDefaultRegisterValues[83] = 0x3C00;
    sProgramState2->mDefaultRegisterMasks[83] = 0xF;
    sProgramState2->mDefaultRegisterValues[89] = 0xE40100;
    sProgramState2->mDefaultRegisterMasks[89] = 0xD;
    sProgramState2->mDefaultRegisterValues[90] = 16;
    s32* p2 = &sProgramState2->mDefaultRegisterValues[50];
    s32 k = 0;
    s32 m = 0x1E;
    sProgramState2->mDefaultRegisterMasks[90] = 0xF;
L11C:;
    for (;;) {
        *p2 = 0xEEE0EEE;
    L127:;
        for (;;) {
            *p = 0xF;
            for (;;) {
                m--;
                p2 = &p2[1];
                p = &p[1];
                k++;
                if (m == 0) break;
                if (k == 0) goto L11C;
                if (k == 5 || k == 0xA || k == 0xF || k == 0x14 || k == 0x19) {
                    *p2 = 0xEEE0EEE | 0xEEE0EEE >> 1;
                    goto L127;
                }
                *p2 = 0;
                *p = 0xF;
            }
            sProgramState2->mDefaultRegisterValues[84] = 0;
            sProgramState2->mDefaultRegisterMasks[84] = 0xF;
            memcpy((void*)sProgramState2->mRegisterValues, (void*)sProgramState2->mDefaultRegisterValues, 0x2F4);
            sProgramState3 = sProgramState;
            memcpy((void*)sProgramState3->mRegisterMasks, (void*)sProgramState3->mDefaultRegisterMasks, 0xBD);
            n = 3;
            p4 = &sRegisterAddresses[188];
        L13E:;
            do {
                n--;
                p4[1] = 0;
                p4[2] = 0;
                p4 = &p4[2];
            } while (n != 0);
            s32 v20 = 0;
            if (sShaderSetupRegisters[0] != 0xBD) {
                do {
                    s32 sShaderSetupRegisters2 = sShaderSetupRegisters[v20];
                    v20++;
                    data_00421240[(sShaderSetupRegisters2 >> 5)] = data_00421240[(sShaderSetupRegisters2 >> 5)] | lsl(1, sShaderSetupRegisters2 & 0x1F);
                } while (sShaderSetupRegisters[v20] != 0xBD);
            }
            s32 v21 = 3;
            s32 v22 = (s32)data_00421254;
            do {
                v21--;
                field<s32>(v22, 0x4) = 0;
                field<s32>(v22, 0x8) = 0;
                v22 += 8;
            } while (v21 != 0);
            s32 v23 = 0;
            if (sVertexShaderConstRegisters[0] != 0xBD) {
                do {
                    s32 sVertexShaderConstRegisters2 = sVertexShaderConstRegisters[v23];
                    v23++;
                    data_00421258[(sVertexShaderConstRegisters2 >> 5)] = data_00421258[(sVertexShaderConstRegisters2 >> 5)] | lsl(1, sVertexShaderConstRegisters2 & 0x1F);
                } while (sVertexShaderConstRegisters[v23] != 0xBD);
            }
            s32 v24 = 0;
            if (sGeometryShaderConstRegisters[0] != 0xBD) {
                do {
                    s32 sGeometryShaderConstRegisters2 = sGeometryShaderConstRegisters[v24];
                    v24++;
                    data_00421258[(sGeometryShaderConstRegisters2 >> 5)] = data_00421258[(sGeometryShaderConstRegisters2 >> 5)] | lsl(1, sGeometryShaderConstRegisters2 & 0x1F);
                } while (sGeometryShaderConstRegisters[v24] != 0xBD);
            }
            s32 v25 = 3;
            s32 v26 = (s32)data_0042126C;
            do {
                v25--;
                field<s32>(v26, 0x4) = 0;
                field<s32>(v26, 0x8) = 0;
                v26 += 8;
            } while (v25 != 0);
            s32 v27 = 0;
            if (sFragmentRegisters[0] != 0xBD) {
                do {
                    s32 sFragmentRegisters2 = sFragmentRegisters[v27];
                    v27++;
                    data_00421270[(sFragmentRegisters2 >> 5)] = data_00421270[(sFragmentRegisters2 >> 5)] | lsl(1, sFragmentRegisters2 & 0x1F);
                } while (sFragmentRegisters[v27] != 0xBD);
            }
            return 0;
        }
        sProgramState2->mDefaultRegisterValues[84] = 0;
        sProgramState2->mDefaultRegisterMasks[84] = 0xF;
        memcpy((void*)sProgramState2->mRegisterValues, (void*)sProgramState2->mDefaultRegisterValues, 0x2F4);
        sProgramState3 = sProgramState;
        memcpy((void*)sProgramState3->mRegisterMasks, (void*)sProgramState3->mDefaultRegisterMasks, 0xBD);
        n = 3;
        p4 = &sRegisterAddresses[188];
        goto L13E;
    }
    sProgramState2->mDefaultRegisterValues[84] = 0;
    sProgramState2->mDefaultRegisterMasks[84] = 0xF;
    memcpy((void*)sProgramState2->mRegisterValues, (void*)sProgramState2->mDefaultRegisterValues, 0x2F4);
    sProgramState3 = sProgramState;
    memcpy((void*)sProgramState3->mRegisterMasks, (void*)sProgramState3->mDefaultRegisterMasks, 0xBD);
    n = 3;
    p4 = &sRegisterAddresses[188];
    goto L13E;
}

s32 nngx::initializeContextState(void* state)
{
    sContextState = (nngx::ContextState*)state;
    __aeabi_memclr(state, 0x758);
    nngx::ContextState* sContextState2 = sContextState;
    sContextState2->unk18 = 0;
    sContextState2->unk19 = 0;
    sContextState2->mDrawMode = 4;
    sContextState2->mLastDrawMode = 4;
    sContextState2->unk1A = 1;
    sContextState2->mHasGeometryShader = false;
    sContextState2->mCurrentProgram = 0;
    sContextState2->mIsViewportSet = false;
    sContextState2->mViewportX = 0;
    sContextState2->mViewportY = 0;
    sContextState2->mViewportWidth = 0;
    sContextState2->mViewportHeight = 0;
    sContextState2->mIsCullFaceEnabled = false;
    sContextState2->mFrontFace = 0x901;
    sContextState2->mCullFaceMode = 0x405;
    sContextState2->mPolygonOffsetFactor = 0.0f;
    sContextState2->mPolygonOffsetUnits = 0.0f;
    sContextState2->mIsPolygonOffsetFillEnabled = false;
    sContextState2->mDepthRangeNear = 0.0f;
    sContextState2->mDepthRangeFar = 1.0f;
    sContextState2->unk48 = 0.0f;
    sContextState2->mActiveTexture = 0;
    sContextState2->mTextureBindings2D[0] = 0;
    sContextState2->mTextureBindingsCube[0] = 0;
    sContextState2->mIsTexture2DEnabled[0] = false;
    sContextState2->mIsTextureCubeEnabled[0] = false;
    sContextState2->mTextureSamplerTypes[0] = 0;
    sContextState2->mTextureBindings2D[1] = 0;
    sContextState2->mTextureBindingsCube[1] = 0;
    sContextState2->mIsTexture2DEnabled[1] = false;
    sContextState2->mIsTextureCubeEnabled[1] = false;
    sContextState2->mTextureSamplerTypes[1] = 0;
    sContextState2->mTextureBindings2D[2] = 0;
    sContextState2->mTextureBindingsCube[2] = 0;
    sContextState2->mIsTexture2DEnabled[2] = false;
    sContextState2->mIsTextureCubeEnabled[2] = false;
    sContextState2->mTextureSamplerTypes[2] = 0;
    s32 i = 16;
    s32* p = &sContextState2->mTextureBindingsCube[2];
    do {
        i--;
        p[1] = 0;
        p[2] = 0;
        p = &p[2];
    } while (i != 0);
    nngx::ContextState* sContextState3 = sContextState;
    s32 j = 0xC;
    f32* p2 = &sContextState3->mVertexAttributes[2];
    f32* p3 = &sContextState3->mVertexAttributes[1];
    f32* p4 = &sContextState3->mVertexAttributes[0];
    f32* p5 = &sContextState3->mVertexAttributes[3];
    sContextState3->mTextureCollectionBinding = 0;
    do {
        *p2 = 0.0f;
        j--;
        p2 = &p2[4];
        *p3 = 0.0f;
        *p4 = 0.0f;
        *p5 = 1.0f;
        p3 = &p3[4];
        p4 = &p4[4];
        p5 = &p5[4];
    } while (j != 0);
    do {
        nngx::ContextState* sContextState4 = sContextState;
        s32 v3 = (s32)((u8*)sContextState4 + j * 16);
        s32 v4 = field<s32>(v3, 0x298);
        s32 v5 = field<s32>(v3, 0x29C);
        s32 v6 = v4 & 0x7FFFFFFF;
        if (v6 != 0) v6 = (s32)((u32)(v4 << 1) >> 0x18) - 64;
        s32 v7 = v6 >= 0 ? (s32)((u32)(v4 << 9) >> 16 | v6 << 16 | (u32)v4 >> 0x1F << 0x17) : (s32)((u32)v4 >> 0x1F << 0x17);
        s32 v8 = field<s32>(v3, 0x2A0);
        s32 v9 = v5 & 0x7FFFFFFF;
        if (v9 != 0) v9 = (s32)((u32)(v5 << 1) >> 0x18) - 64;
        s32 v10 = v9 >= 0 ? (s32)((u32)(v5 << 9) >> 16 | v9 << 16 | (u32)v5 >> 0x1F << 0x17) : (s32)((u32)v5 >> 0x1F << 0x17);
        s32 v11 = field<s32>(v3, 0x2A4);
        s32 v12 = v8 & 0x7FFFFFFF;
        if (v12 != 0) v12 = (s32)((u32)(v8 << 1) >> 0x18) - 64;
        s32 v13 = v12 >= 0 ? (s32)((u32)(v8 << 9) >> 16 | v12 << 16 | (u32)v8 >> 0x1F << 0x17) : (s32)((u32)v8 >> 0x1F << 0x17);
        s32 v14 = v11 & 0x7FFFFFFF;
        if (v14 != 0) v14 = (s32)((u32)(v11 << 1) >> 0x18) - 64;
        s32 v15 = j * 3;
        j++;
        sContextState4->mVertexAttributeRegisters[v15] = (u32)v13 >> 16 | (v14 < 0 ? (s32)((u32)v11 >> 0x1F << 0x17) : (s32)((u32)(v11 << 9) >> 16 | v14 << 16 | (u32)v11 >> 0x1F << 0x17)) << 8;
        sContextState->mVertexAttributeRegisters[v15 + 1] = (u32)(v10 << 8) >> 16 | v13 << 16;
        sContextState->mVertexAttributeRegisters[v15 + 2] = v7 | v10 << 0x18;
    } while (j < 0xC);
    nngx::ContextState* sContextState5 = sContextState;
    s32 k = 0xC;
    s32* p6 = &sContextState5->mAttributeArrays[0].mBuffer;
    s32* p7 = &sContextState5->mAttributeArrays[0].mComponentNum;
    s32* p8 = &sContextState5->mAttributeArrays[0].mType;
    bool* p9 = &sContextState5->mAttributeArrays[0].mIsEnabled;
    do {
        k--;
        *p9 = false;
        p9 = &p9[24];
        *p6 = 0;
        p6 = &p6[6];
        *p7 = 4;
        p7 = &p7[6];
        *p8 = 0x1406;
        p8 = &p8[6];
    } while (k != 0);
    nngx::ContextState* sContextState6 = sContextState;
    sContextState6->mElementArrayBufferBinding = 0;
    sContextState6->mArrayBufferBinding = 0;
    sContextState6->mVertexStateCollectionBinding = 0;
    sContextState6->mIsScissorTestEnabled = false;
    sContextState6->mScissorX = 0;
    sContextState6->mScissorY = 0;
    sContextState6->mScissorWidth = 0;
    sContextState6->mScissorHeight = 0;
    sContextState6->unk579 = 0;
    sContextState6->unk524 = 0x207;
    sContextState6->unk528 = 0.0f;
    sContextState6->mIsStencilTestEnabled = false;
    sContextState6->mStencilFunc = 0x207;
    sContextState6->mStencilRef = 0;
    sContextState6->mStencilValueMask = -1;
    sContextState6->mStencilFail = 0x1E00;
    sContextState6->mStencilPassDepthFail = 0x1E00;
    sContextState6->mStencilPassDepthPass = 0x1E00;
    sContextState6->mIsDepthTestEnabled = false;
    sContextState6->mDepthFunc = 0x201;
    sContextState6->mIsEarlyDepthTestEnabled = false;
    sContextState6->mEarlyDepthFunc = 0x201;
    sContextState6->mIsBlendEnabled = false;
    sContextState6->mBlendSrcRgb = 1;
    sContextState6->mBlendDstRgb = 0;
    sContextState6->mBlendSrcAlpha = 1;
    sContextState6->mBlendDstAlpha = 0;
    sContextState6->mIsColorLogicOpEnabled = false;
    sContextState6->mLogicOpMode = 0x1503;
    sContextState6->unk574 = 0x6030;
    sContextState6->mBlendEquationRgb = 0x8006;
    sContextState6->mBlendEquationAlpha = 0x8006;
    sContextState6->mBlendColor[3] = 0.0f;
    sContextState6->mBlendColor[2] = 0.0f;
    sContextState6->mBlendColor[1] = 0.0f;
    sContextState6->mBlendColor[0] = 0.0f;
    sContextState6->mDepthWriteMask = true;
    sContextState6->mStencilWriteMask = -1;
    sContextState6->mClearStencil = 0;
    sContextState6->mClearDepth = 1.0f;
    sContextState6->unk5AC = 0xFFFFFF;
    sContextState6->unk5B0 = 0xFFFFFF >> 8;
    sContextState6->mClearEarlyDepth = 0xFFFFFF;
    sContextState6->mColorWriteMask[3] = true;
    sContextState6->mColorWriteMask[2] = true;
    sContextState6->mColorWriteMask[1] = true;
    sContextState6->mColorWriteMask[0] = true;
    sContextState6->mClearColor[3] = 0.0f;
    sContextState6->mClearColor[2] = 0.0f;
    sContextState6->mClearColor[1] = 0.0f;
    sContextState6->mClearColor[0] = 0.0f;
    sContextState6->mFrameBufferStatus = 0;
    sContextState6->mHasColorBuffer = false;
    sContextState6->mHasDepthBuffer = false;
    sContextState6->mHasStencilBuffer = false;
    sContextState6->mIsBlock32Mode = false;
    sContextState6->mFrameBufferWidth = 0;
    sContextState6->mFrameBufferHeight = 0;
    sContextState6->mDepthBufferFormat = 3;
    sContextState6->mColorBufferFormat = 0;
    sContextState6->mElementArrayAddress = 0;
    sContextState6->mElementArraySource = NULL;
    sContextState6->mVertexBaseAddress = 0;
    s32* p10 = &sContextState6->mVertexStrides[0];
    u32* p11 = &sContextState6->mVertexAddresses[0];
    void** p12 = &sContextState6->mVertexSources[0];
    s32 m = 0xC;
    do {
        *p10 = 0;
        p10 = &p10[1];
        *p11 = 0;
        p11 = &p11[1];
        m--;
        *p12 = NULL;
        p12 = &p12[1];
    } while (m != 0);
    nngx::ContextState* sContextState7 = sContextState;
    sContextState7->mTextureUnitRegister = 0;
    sContextState7->mUsesArrayBuffer = false;
    sContextState7->mUsedArrayNum = 0;
    sContextState7->mUsedAttributeNum = 0;
    __aeabi_memset((void*)sContextState7->mUsedAttributes, 0x30, 0xFF);
    return 0;
}

s32 nngx::initializeTextureState(void* state)
{
    s32 v6;
    nngx::TextureCube* defaultTextureCube;
    nngx::TextureCollection* defaultCollection;
    void* sNngxDeallocator5;
    s32 result = -1;
    sTextureState = (nngx::TextureState*)state;
    __aeabi_memclr(state, 0x8AC);
    sTextureState->mDefaultTexture2D = nngx::createTexture2D(0);
    sTextureState->mDefaultTextureCube = nngx::createTextureCube(0);
    void* sNngxAllocator2 = sNngxAllocator;
    if (!sNngxAllocator2) {
        v6 = 0;
    } else {
        v6 = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 0x9C);
    }
    void* p = (void*)v6;
    if (p) {
        __aeabi_memclr(p, 0x9C);
        field<s32>(p, 0x0) = 0;
    }
    nngx::TextureState* sTextureState2 = sTextureState;
    sTextureState2->mDefaultCollection = (nngx::TextureCollection*)p;
    nngx::Texture2D* defaultTexture2D = sTextureState2->mDefaultTexture2D;
    if (defaultTexture2D) {
        if (sTextureState2->mDefaultTextureCube && p) {
            result = 0;
            goto L61;
        }
        nngx::detachTextureImage(&defaultTexture2D->mImage);
        nngx::freeTextureImage(defaultTexture2D->mMemoryFlags, &defaultTexture2D->mImage);
        void* sNngxDeallocator2 = sNngxDeallocator;
        if (sNngxDeallocator2) ((void (*)(s32, s32, s32, s32))sNngxDeallocator2)(0x10000, 0x100, 0, (s32)defaultTexture2D);
    }
    defaultTextureCube = sTextureState->mDefaultTextureCube;
    if (defaultTextureCube) {
        for (s32 i = 0; i < 6; i++) {
            s32 v15 = (s32)((u8*)defaultTextureCube + i * 68);
            nngx::detachTextureImage((nngx::TextureImage*)(v15 + 0x34));
            nngx::freeTextureImage(defaultTextureCube->mMemoryFlags, (nngx::TextureImage*)(v15 + 0x34));
        }
        void* sNngxDeallocator3 = sNngxDeallocator;
        if (sNngxDeallocator3) ((void (*)(s32, s32, s32, s32))sNngxDeallocator3)(0x10000, 0x100, 0, (s32)defaultTextureCube);
    }
    defaultCollection = sTextureState->mDefaultCollection;
    if (defaultCollection) {
        void* sNngxDeallocator4 = sNngxDeallocator;
        if (!sNngxDeallocator4) goto L61;
        ((void (*)(s32, s32, s32, s32))sNngxDeallocator4)(0x10000, 0x100, 0, (s32)defaultCollection);
    }
    sNngxDeallocator5 = sNngxDeallocator;
    if (sNngxDeallocator5) ((void (*)(s32, s32, s32, s32))sNngxDeallocator5)(0x10000, 0x100, 0, (s32)sTextureState);
L61:;
    sNextTextureId = 1;
    __aeabi_memclr(sTextureState->mDefaultCollection, 0x9C);
    return result;
}

s32 nngx::initializeBufferState(void* state)
{
    s32 result;
    sBufferState = (nngx::BufferState*)state;
    __aeabi_memclr(state, 0x844);
    nngx::VertexStateCollection* vertexStates = nngx::createVertexStateCollection();
    nngx::BufferState* sBufferState2 = sBufferState;
    sBufferState2->mDefaultCollection = vertexStates;
    if (vertexStates) {
        result = 0;
        sNextBufferId = 1;
    } else {
        void* sNngxDeallocator2 = sNngxDeallocator;
        if (sNngxDeallocator2) ((void (*)(s32, s32, s32, s32))sNngxDeallocator2)(0x10000, 0x100, 0, (s32)sBufferState2);
        sBufferState = NULL;
        result = -1;
    }
    return result;
}

s32 nngx::initializeDirtyFlags(s32* dirtyFlags)
{
    sDirtyFlags = (nngx::DirtyFlags*)dirtyFlags;
    nngx::resetLightingState((nngx::DirtyFlags*)dirtyFlags);
    nngx::markFramebufferDirty(&sDirtyFlags->mFrameBufferFlags);
    nngx::initializeVertexSources(&sDirtyFlags->mVertexFlags);
    nngx::writeDefaultRegisters(&sDirtyFlags->mRegisterFlags);
    return 0;
}

void nngx::onDrawDone()
{
    nngx::CommandList* sRunningCommandList2 = sRunningCommandList;
    nngx::CommandRequest* commandRequest = &sRunningCommandList2->mRequests[sRunningCommandList2->mRunRequestNum];
    if ((commandRequest->mArgs[2] & 2) == 0) sRunningCommandList2->mRunBufferSize = commandRequest->mArgs[1] + sRunningCommandList2->mRunBufferSize;
    nngx::onRequestDone();
}

void nngx::onUpperVBlank()
{
    s32 callback = data_0041D0FC;
    if (callback != 0) ((void (*)(s32))callback)(0x400);
    s32 count = sUpperVBlankCount + 1;
    s32 v5 = (s32)(((s64)0x40000001 * count) >> 32);
    s32 v6 = (v5 >> 0x1D) - (v5 >> 0x1F);
    sUpperVBlankCount = count + (v6 + (v6 << 0x1F));
}

void nngx::onLowerVBlank()
{
    s32 callback = data_0041D100;
    if (callback != 0) ((void (*)(s32))callback)(0x401);
    s32 count = sLowerVBlankCount + 1;
    s32 v5 = (s32)(((s64)0x40000001 * count) >> 32);
    s32 v6 = (v5 >> 0x1D) - (v5 >> 0x1F);
    sLowerVBlankCount = count + (v6 + (v6 << 0x1F));
}

void nngx::onDisplayTransferDone()
{
    nngx::onRequestDone();
}

void nngx::onMemoryFill0Done()
{
    nngx::onRequestDone();
}

void nngx::onMemoryFill1Done()
{
    nngx::onRequestDone();
}

sead::StrTreeMapNode* sead::StrTreeMap::findNode_(sead::StrTreeMapNode* node, const sead::SafeString& key)
{
    s32 character;
    s32 nodeCharacter;
    sead::StrTreeMapNode* left = node;
    if (left) {
    L5:;
        for (;;) {
            vcall<void>(&key, 0x8);
            const char* keyString = key.cstr();
            const char* nodeString = left->mKey.cstr();
            if (keyString == nodeString) break;
            const char* stringTop = key.mStringTop;
            s32 i = 0;
            for (;;) {
                character = (s8)stringTop[i];
                if (character == 0 && nodeString[i] == 0) return left;
                if (character == 0) break;
                nodeCharacter = (s8)nodeString[i];
                if (nodeCharacter != 0) {
                    if (character < nodeCharacter) break;
                    if (character <= nodeCharacter) {
                        i++;
                        if (0xFFFF > i) continue;
                        return left;
                    }
                }
                left = left->mRight;
            L2D:;
                if (left) goto L5;
                return NULL;
            }
            left = left->mLeft;
            goto L2D;
        }
        return left;
    }
    return NULL;
}

s32 nn::os::runThread(nn::os::ThreadStart* start)
{
    s32 v13;
    nn::os::clearTlsSlots();
    initializeExceptionGlobals();
    initializeFpu();
    ((void (*)(s32, s32))start->mInvoke)((s32)start->mFunction, (s32)start->mArg);
    ((void (*)(s32))start->mDestroyArg)((s32)start->mArg);
    if (start->mUsesAutoStack) nn::os::freeAutoStack(start->mAutoStack);
    s32 v12 = ::svc<0x9, 0x0>(v13);
    return v12;
}

s32 nn::svc::GetThreadPriority(s32* priority, nn::Handle thread)
{
    s32 v2;
    s32 v = ::svc<0xb, 0x2>(v2, thread.mValue);
    *priority = v2;
    return v;
}

u8* allocateExceptionBuffer()
{
    void* buffer = malloc(0x88);
    if (buffer) field<u8>(buffer, 0x0) = 0;
    return (u8*)buffer;
}

void* takeExceptionBuffer(ExceptionBuffer* buffer, u32 size)
{
    if (size > 128 || !buffer || buffer->mIsUsed) return NULL;
    buffer->mIsUsed = true;
    return (u8*)buffer + 0x8;
}

void returnExceptionBuffer(u8* buffer, void* exception)
{
    if (!buffer || (s32)exception != (s32)&buffer[8]) return;
    *buffer = 0;
}

void abortProgram(s32 code)
{
    abort();
}

ExceptionGlobals* __cxa_get_globals()
{
    ExceptionGlobals** address = getExceptionGlobalsAddress();
    ExceptionGlobals* globals = *address;
    if (!globals) {
        globals = (ExceptionGlobals*)malloc(sizeof(ExceptionGlobals));
        if (!globals) abort();
        *address = globals;
        globals->mUncaughtNum = 0;
        globals->mUnexpectedHandler = NULL;
        globals->mTerminateHandler = (void*)abortProgram;
        globals->mIsTerminateCalled = false;
        globals->mCallHook = NULL;
        globals->mCaughtExceptions = NULL;
        globals->mPropagatingExceptions = NULL;
        globals->mEmergencyBuffer = NULL;                                // nothing in the program asks for one
    }
    return globals;
}

const char* al::getLanguageName()
{
    u8 sLanguage2 = sLanguage;
    s32 index = 0;
    for (;;) {
        s32 entry = (index << 3) + (s32)data_003A2040;
        if (field<s32>(entry, 0x0) == sLanguage2) return (const char*)data_003A2044[index * 2];
        if (field<s32>(entry, 0x8) == sLanguage2) break;
        index += 2;
        if (index >= 0xE) return "JpJapanese";
    }
    return (const char*)data_003A204C[index * 2];
}

// Tells the file system's service which process this session belongs to.
s32 nn::fs::ipcInitialize(s32* session)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8010002;
    field<s32>(tls(), 0x84) = 32;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

nn::os::ScopedLock::~ScopedLock()
{
    s32 r5;
    s32 lockState;
    s32 storeResult;
    s32 v4;
    s32 v5;
    nn::os::CriticalSection* criticalSection = mCriticalSection;
    s32 lockCount = criticalSection->mLockCount - 1;
    criticalSection->mLockCount = lockCount;
    if (lockCount == 0) {
        criticalSection->mOwner = 0;
        do {
            lockState = ldrex((s32)criticalSection);
            storeResult = strex(-lockState, (s32)criticalSection);
        } while (storeResult != 0);
        if (-lockState > 1) v4 = ::svc<0x22, 0x3f>(v5, sAddressArbiter, (s32)criticalSection, 0, 1, (s32)this, r5);
    }
}
