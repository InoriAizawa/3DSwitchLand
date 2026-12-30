#include "Library/Nn/NngxShader.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Crt/String.hpp"
#include "Library/Crt/StringCompare.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/AttributeBinding.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/Program.hpp"
#include "Library/Nn/ProgramState.hpp"
#include "Library/Nn/Shader.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "Types.hpp"

void glBindAttribLocation(s32 program, s32 index, const char* name)
{
    s32 binding;
    s32 newName;
    nngx::Program* programObj = sProgramState->mPrograms[(program & 0x1FF)];
    if (programObj) {
        while (programObj->mId != program) {
            programObj = programObj->mNext;
            if (!programObj) break;
        }
    }
    void* sNngxAllocator2 = sNngxAllocator;
    if (!sNngxAllocator2) {
        binding = 0;
    } else {
        binding = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 0xC);
    }
    s32 newBinding = binding;
    u32 nameLength = strlen(name);
    void* sNngxAllocator3 = sNngxAllocator;
    if (!sNngxAllocator3) {
        newName = 0;
    } else {
        newName = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator3)(0x10000, 0x100, 0, (s32)nameLength + 1);
    }
    field<s32>(newBinding, 0x0) = newName;
    nngx::AttributeBinding* oldBinding = programObj->mAttributeBindings;
    if (oldBinding) {
        while (strcmp(oldBinding->mName, name) != 0) {
            oldBinding = oldBinding->mNext;
            if (!oldBinding) goto L48;
        }
        void* sNngxDeallocator2 = sNngxDeallocator;
        if (sNngxDeallocator2) {
            ((void (*)(s32, s32, s32, s32))sNngxDeallocator2)(0x10000, 0x100, 0, field<s32>(newBinding, 0x0));
            void* sNngxDeallocator3 = sNngxDeallocator;
            if (sNngxDeallocator3) ((void (*)(s32, s32, s32, s32))sNngxDeallocator3)(0x10000, 0x100, 0, newBinding);
        }
        oldBinding->mLocation = index;
        if (oldBinding) return;
    }
L48:;
    strcpy((void*)field<s32>(newBinding, 0x0), name);
    field<s32>(newBinding, 0x4) = index;
    field<s32>(newBinding, 0x8) = (s32)programObj->mAttributeBindings;
    programObj->mAttributeBindings = (nngx::AttributeBinding*)newBinding;
}

void glAttachShader(s32 program, s32 shader)
{
    nngx::ProgramState* programState = sProgramState;
    nngx::Program* programObj = programState->mPrograms[(program & 0x1FF)];
    if (programObj) {
        while (programObj->mId != program) {
            programObj = programObj->mNext;
            if (!programObj) break;
        }
    }
    programObj->mIsAttachmentChanged = true;
    if (shader != -1) {
        nngx::Shader* shaderObj = programState->mShaders[(shader & 0x1FF)];
        if (shaderObj) {
            while (shaderObj->mId != shader) {
                shaderObj = shaderObj->mNext;
                if (!shaderObj) break;
            }
        }
        s32 type = shaderObj->mType;
        if (type - 0x8B00 == 0x31) {
            shaderObj->mAttachCount++;
            programObj->mVertexShader = shaderObj;
            return;
        }
        if (type - 0x6000 == 1) {
            shaderObj->mAttachCount++;
            programObj->mGeometryShader = shaderObj;
        }
    } else {
        programObj->mFragmentShader = shader;
    }
}

void glShaderBinary(s32 num, s32* shaders, s32 format, void* data, s32 size)
{
    s32 entryIndex;
    s32 newBinary;
    s32 newFloats;
    s32 outputIndex;
    s32 output;
    u16 mappedRegister;
    s32 v80;
    s32 v81;
    s32 v85;
    s32 v86;
    void* newSymbolNames;
    s32 newUniforms;
    s32 shaderCode = (s32)((u8*)data + field<s32>(data, 0x4) * 4 + 0x8);
    s32 isFailed = 1;
    void* sNngxAllocator2 = sNngxAllocator;
    if (!sNngxAllocator2) {
        newBinary = 0;
    } else {
        newBinary = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 0x24);
    }
    s32 binaryObj = newBinary;
    if (binaryObj != 0) {
        field<s32>(binaryObj, 0x0) = 0;
        field<s32>(binaryObj, 0x4) = 0;
        field<s32>(binaryObj, 0x8) = 0;
        field<s32>(binaryObj, 0xC) = 0;
        field<s32>(binaryObj, 0x10) = 0;
        field<s32>(binaryObj, 0x14) = 0;
        field<s32>(binaryObj, 0x18) = 0;
        field<s32>(binaryObj, 0x1C) = 0;
        field<s32>(binaryObj, 0x20) = 0;
        void* sNngxAllocator3 = sNngxAllocator;
        void* newCode = sNngxAllocator3;
        if (sNngxAllocator3) newCode = (void*)((s32 (*)(s32, s32, s32, s32))sNngxAllocator3)(0x10000, 0x100, 0, field<s32>(shaderCode, 0xC) << 2);
        field<s32>(binaryObj, 0x0) = (s32)newCode;
        field<s32>(binaryObj, 0x4) = field<s32>(shaderCode, 0xC);
        void* sNngxAllocator4 = sNngxAllocator;
        void* newOperands = sNngxAllocator4;
        if (sNngxAllocator4) newOperands = (void*)((s32 (*)(s32, s32, s32, s32))sNngxAllocator4)(0x10000, 0x100, 0, field<s32>(shaderCode, 0x14) << 2);
        field<s32>(binaryObj, 0x8) = (s32)newOperands;
        field<s32>(binaryObj, 0xC) = field<s32>(shaderCode, 0x14);
        s32 code = field<s32>(binaryObj, 0x0);
        if (code != 0 && newOperands) {
            s32 codeNum = field<s32>(shaderCode, 0xC);
            s32 srcCode = field<s32>(shaderCode, 0x8) + shaderCode;
            if (codeNum != 0) {
                s32 v11 = srcCode - 4;
                s32 v12 = code - 4;
                if ((codeNum & 1) != 0) {
                    s32 v13 = field<s32>(v11, 0x4);
                    v11 += 4;
                    field<s32>(v12, 0x4) = v13;
                    v12 += 4;
                }
                s32 v14 = field<s32>(shaderCode, 0xC);
                s32 v15 = field<s32>(v11, 0x4);
                s32 v16 = (u32)v14 >> 1;
                if (v16 != 0) {
                    do {
                        s32 v17 = field<s32>(v11, 0x8);
                        v11 += 8;
                        field<s32>(v12, 0x4) = v15;
                        v15 = field<s32>(v11, 0x4);
                        v16--;
                        field<s32>(v12, 0x8) = v17;
                        v12 += 8;
                    } while (v16 != 0);
                }
            }
            s32 operandNum = field<s32>(shaderCode, 0x14);
            s32 srcOperand = field<s32>(shaderCode, 0x10) + shaderCode;
            if (operandNum != 0) {
                s32 operandIndex = operandNum & 1;
                if (operandIndex == 1) {
                    s32 v21 = field<s32>(srcOperand, 0x0);
                    srcOperand += 8;
                    field<s32>(field<s32>(binaryObj, 0x8), 0x0) = v21;
                }
                while ((u32)field<s32>(shaderCode, 0x14) > (u32)operandIndex) {
                    s32 v22 = (operandIndex << 2) + 4;
                    field<s32>(field<s32>(binaryObj, 0x8), operandIndex * 4) = field<s32>(srcOperand, 0x0);
                    s32 v23 = field<s32>(srcOperand, 0x8);
                    operandIndex += 2;
                    srcOperand += 16;
                    field<s32>(field<s32>(binaryObj, 0x8), v22) = v23;
                }
            }
            void* sNngxAllocator5 = sNngxAllocator;
            void* newEntries = sNngxAllocator5;
            if (sNngxAllocator5) newEntries = (void*)((s32 (*)(s32, s32, s32, s32))sNngxAllocator5)(0x10000, 0x100, 0, field<s32>(data, 0x4) * 0xE8);
            field<s32>(binaryObj, 0x10) = (s32)newEntries;
            field<s32>(binaryObj, 0x14) = field<s32>(data, 0x4);
            if (newEntries) {
                __aeabi_memclr(newEntries, field<s32>(data, 0x4) * 0xE8);
                for (entryIndex = 0; (u32)field<s32>(data, 0x4) > (u32)entryIndex; entryIndex++) {
                    s32 srcEntry = (s32)((u8*)data + field<s32>(data, entryIndex * 4 + 0x8));
                    s32 entryWord = entryIndex * 0x1D;
                    field<u8>(field<s32>(binaryObj, 0x10), entryWord * 8) = field<u8>(srcEntry, 0x6);
                    field<u8>(field<s32>(binaryObj, 0x10), entryWord * 8 + 0x1) = field<u8>(srcEntry, 0x7) & 1;
                    field<u8>(field<s32>(binaryObj, 0x10), entryWord * 8 + 0x2) = field<u8>(srcEntry, 0x14);
                    field<u8>(field<s32>(binaryObj, 0x10), entryWord * 8 + 0x3) = field<u8>(srcEntry, 0x15);
                    field<u8>(field<s32>(binaryObj, 0x10), entryWord * 8 + 0x4) = field<u8>(srcEntry, 0x16);
                    field<u8>(field<s32>(binaryObj, 0x10), entryWord * 8 + 0x5) = field<u8>(srcEntry, 0x17);
                    field<u16>(field<s32>(binaryObj, 0x10), entryWord * 8 + 0x6) = field<u16>(srcEntry, 0x10);
                    field<u16>(field<s32>(binaryObj, 0x10), entryWord * 8 + 0x8) = field<u16>(srcEntry, 0x12);
                    field<s32>(field<s32>(binaryObj, 0x10), entryWord * 8 + 0x14) = field<s32>(srcEntry, 0x8);
                    field<s32>(field<s32>(binaryObj, 0x10), entryWord * 8 + 0x18) = field<s32>(srcEntry, 0xC);
                    s32 constantNum = field<s32>(srcEntry, 0x1C);
                    s32 constants = field<s32>(srcEntry, 0x18) + srcEntry;
                    if (constantNum != 0) {
                        s32 v32 = constantNum & 1;
                        s32 i = 0;
                        if (v32 != 0) {
                            s32 v33 = (entryWord << 3) + 0x34;
                            do {
                                if (field<u16>(constants, i * 20) == 2) {
                                    s32 v34 = field<s32>(binaryObj, 0x10);
                                    field<s32>(v34, v33)++;
                                }
                                i++;
                            } while ((u32)i < (u32)v32);
                        }
                        if ((u32)field<s32>(srcEntry, 0x1C) > (u32)v32) {
                            s32 v35 = (entryWord << 3) + 0x34;
                            do {
                                s32 v36 = constants + v32 * 0x14;
                                if (field<u16>(v36, 0x0) == 2) {
                                    s32 v37 = field<s32>(binaryObj, 0x10);
                                    field<s32>(v37, v35)++;
                                }
                                if (field<u16>(v36, 0x14) == 2) {
                                    s32 v38 = field<s32>(binaryObj, 0x10);
                                    field<s32>(v38, v35)++;
                                }
                                v32 += 2;
                            } while ((u32)field<s32>(srcEntry, 0x1C) > (u32)v32);
                        }
                    }
                    s32 v39 = (entryWord << 3) + 0x34;
                    s32 v40 = field<s32>(field<s32>(binaryObj, 0x10), v39);
                    if (v40 != 0) {
                        void* sNngxAllocator6 = sNngxAllocator;
                        if (!sNngxAllocator6) {
                            newFloats = 0;
                        } else {
                            newFloats = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator6)(0x10000, 0x100, 0, v40 << 4);
                        }
                        field<s32>(field<s32>(binaryObj, 0x10), entryWord * 8 + 0x30) = newFloats;
                        s32 v43 = field<s32>(binaryObj, 0x10);
                        if (newFloats == 0) break;
                        field<s32>(v43, v39) = 0;
                    }
                    s32 constantIndex = 0;
                    if (field<s32>(srcEntry, 0x1C) != 0) {
                        s32 v44 = (entryWord << 3) + 0x1C;
                        s32 v45 = (entryWord << 3) + 0x30;
                        do {
                            s32 constant = constants + constantIndex * 0x14;
                            u16 constantType = field<u16>(constant, 0x0);
                            if (constantType == 0) {
                                if (field<s32>(constant, 0x4) != 0) {
                                    s32 v48 = field<s32>(binaryObj, 0x10);
                                    field<s32>(v48, v44) |= lsl(1, field<u16>(constant, 0x2));
                                }
                            } else if (constantType == 1) {
                                u16 intRegister = field<u16>(constant, 0x2);
                                if (intRegister < 4) field<s32>(field<s32>(binaryObj, 0x10), entryWord * 8 + intRegister * 4 + 0x20) = field<s32>(constant, 0x4);
                            } else if (constantType == 2) {
                                s32 v50 = field<s32>(binaryObj, 0x10);
                                field<s32>(field<s32>(v50, v45), field<s32>(v50, v39) * 16) = field<u16>(constant, 0x2);
                                s32 v51 = field<s32>(binaryObj, 0x10);
                                field<s32>(field<s32>(v51, v45), field<s32>(v51, v39) * 16 + 0x4) = field<s32>(constant, 0x10) << 8 | (u32)field<s32>(constant, 0xC) >> 16;
                                s32 v52 = field<s32>(binaryObj, 0x10);
                                field<s32>(field<s32>(v52, v45), field<s32>(v52, v39) * 16 + 0x8) = field<s32>(constant, 0xC) << 16 | (u32)field<s32>(constant, 0x8) >> 8;
                                s32 v53 = field<s32>(binaryObj, 0x10);
                                field<s32>(field<s32>(v53, v45), field<s32>(v53, v39) * 16 + 0xC) = field<s32>(constant, 0x4) | field<s32>(constant, 0x8) << 0x18;
                                s32 v54 = field<s32>(binaryObj, 0x10);
                                field<s32>(v54, v39)++;
                            }
                            constantIndex++;
                        } while ((u32)field<s32>(srcEntry, 0x1C) > (u32)constantIndex);
                    }
                    s32 v55 = (entryWord << 3) + 0xC;
                    field<s32>(field<s32>(binaryObj, 0x10), v55) = 0;
                    s32 v57 = 1;
                    for (s32 v56 = 0; (u32)v56 < 16; v56 += 2) {
                        if ((field<u16>(srcEntry, 0x10) & lsl(v57, v56)) != 0) {
                            s32 v58 = field<s32>(binaryObj, 0x10);
                            field<s32>(v58, v55)++;
                        }
                        if ((field<u16>(srcEntry, 0x10) & lsl(v57, v56 + 1)) != 0) {
                            s32 v59 = field<s32>(binaryObj, 0x10);
                            field<s32>(v59, v55)++;
                        }
                    }
                    s32 v60 = (entryWord << 3) + 16;
                    s32 v61 = 0;
                    field<s32>(field<s32>(binaryObj, 0x10), v60) = v61;
                    do {
                        if ((field<u16>(srcEntry, 0x12) & lsl(v57, v61)) != 0) {
                            s32 v62 = field<s32>(binaryObj, 0x10);
                            field<s32>(v62, v60)++;
                        }
                        v57 = 1;
                        if ((field<u16>(srcEntry, 0x12) & lsl(v57, v61 + 1)) != 0) {
                            s32 v63 = field<s32>(binaryObj, 0x10);
                            field<s32>(v63, v60)++;
                        }
                        v61 += 2;
                    } while ((u32)v61 < 16);
                    s32 outputEntry = field<s32>(srcEntry, 0x28) + srcEntry;
                    s32 outputEntries = outputEntry;
                    s32 restOutputNum = field<s32>(srcEntry, 0x2C);
                    s32 outputMask = field<u16>(srcEntry, 0x12);
                    if (restOutputNum != 0) {
                        s32 v68 = outputEntry + 2;
                        do {
                            u16 outputRegister = field<u16>(outputEntry, 0x0);
                            outputEntry += 8;
                            s32 v70 = outputRegister;
                            if (v70 == 9) outputRegister = field<u16>(v68, 0x0);
                            v68 += 8;
                            if (v70 == 9) outputMask &= ~lsl(1, outputRegister);
                            restOutputNum--;
                        } while (restOutputNum != 0);
                    }
                    s32 v71 = field<s32>(binaryObj, 0x10) + v39;
                    field<s32>(v71, 0x4) = 0x1F1F1F1F;
                    s32 v72 = v71 + 4;
                    s32 nextOutput = 3;
                    do {
                        field<s32>(v72, 0x4) = 0x1F1F1F1F;
                        field<s32>(v72, 0x8) = 0x1F1F1F1F;
                        v72 += 8;
                        outputIndex = nextOutput - 1;
                        nextOutput = outputIndex;
                    } while (outputIndex != 0);
                    s32 outputNum = field<s32>(srcEntry, 0x2C);
                    if (outputNum != 0) {
                        do {
                            s32 mapIndex = 0;
                            s32 componentNum = mapIndex;
                            s32 semantic = mapIndex;
                            switch (field<u16>(outputEntries, outputIndex * 8)) {
                            case 1:
                                semantic = 4;
                                break;
                            case 2:
                                semantic = 8;
                                break;
                            case 3:
                                semantic = 0xC;
                                break;
                            case 4:
                                semantic = 16;
                                break;
                            case 5:
                                semantic = 0xE;
                                break;
                            case 6:
                                semantic = 0x16;
                                break;
                            case 8:
                                semantic = 0x12;
                                break;
                            case 9:
                                goto L22F;
                            case 0: case 7: default:
                                break;
                            }
                            output = outputEntries + (outputIndex << 3);
                            mappedRegister = field<u16>(output, 0x2);
                            for (s32 n = 0; mappedRegister != n; n++) {
                                if ((lsr(outputMask, n) & 1) != 0) mapIndex++;
                            }
                            v80 = (entryWord << 3) + 0x54;
                            v81 = (mapIndex << 2) + 0x38;
                            for (s32 component = 0; component < 4; component++) {
                                if ((field<u16>(output, 0x4) & lsl(1, component)) != 0) {
                                    s32 v82 = field<s32>(binaryObj, 0x10) + (entryWord << 3);
                                    componentNum++;
                                    s32 v83 = field<s32>(v82, v81) & ~lsl(0xFF, component << 3);
                                    field<s32>(v82, v81) = v83;
                                    s32 v84 = semantic;
                                    field<s32>(field<s32>(binaryObj, 0x10), entryWord * 8 + v81) = v83 | lsl(semantic, component << 3);
                                    if (v84 != 0xE) {
                                        if (v84 > 0xE) {
                                            if (semantic == 16) {
                                                v85 = field<s32>(binaryObj, 0x10);
                                                v86 = field<s32>(v85, v80) | 0x10000;
                                                goto L211;
                                            }
                                            if (semantic != 0x12) {
                                                if (semantic != 0x16) goto L217;
                                                v85 = field<s32>(binaryObj, 0x10);
                                                v86 = field<s32>(v85, v80) | 0x400;
                                                goto L211;
                                            }
                                        } else {
                                            if (semantic == 2) {
                                                v85 = field<s32>(binaryObj, 0x10);
                                                v86 = field<s32>(v85, v80) | 1;
                                                goto L211;
                                            }
                                            if (semantic != 4) {
                                                if (semantic == 8) {
                                                    v85 = field<s32>(binaryObj, 0x10);
                                                    v86 = field<s32>(v85, v80) | 2;
                                                    goto L211;
                                                }
                                                if (semantic != 0xC) goto L217;
                                                v85 = field<s32>(binaryObj, 0x10);
                                                v86 = field<s32>(v85, v80) | 0x100;
                                                goto L211;
                                            }
                                        }
                                        s32 v87 = field<s32>(binaryObj, 0x10);
                                        field<s32>(v87, v80) |= 0x1000000;
                                        goto L217;
                                    }
                                    v85 = field<s32>(binaryObj, 0x10);
                                    v86 = field<s32>(v85, v80) | 0x200;
                                L211:;
                                    field<s32>(v85, v80) = v86;
                                L217:;
                                    semantic++;
                                }
                                switch (field<u16>(output, 0x0) - 3) {
                                case 0: case 2: case 3:
                                    if (componentNum != 2) goto L22C;
                                    break;
                                case 1:
                                    if (componentNum != 1) goto L22C;
                                    break;
                                case 5:
                                    if (componentNum != 3) goto L22C;
                                    break;
                                case 4: default:
                                    goto L22C;
                                }
                                component = 4;
                            L22C:;
                            }
                        L22F:;
                            nextOutput++;
                            outputNum = field<s32>(srcEntry, 0x2C);
                            outputIndex = nextOutput;
                        } while ((u32)outputNum > (u32)outputIndex);
                    }
                    if (outputNum != nextOutput) break;
                    void* sNngxAllocator7 = sNngxAllocator;
                    if (!sNngxAllocator7) {
                        newSymbolNames = NULL;
                    } else {
                        newSymbolNames = (void*)((s32 (*)(s32, s32, s32, s32))sNngxAllocator7)(0x10000, 0x100, 0, field<s32>(srcEntry, 0x3C));
                    }
                    s32 v89 = (entryWord << 3) + 0xE0;
                    field<s32>(field<s32>(binaryObj, 0x10), v89) = (s32)newSymbolNames;
                    if (!newSymbolNames) break;
                    memcpy(newSymbolNames, (void*)(field<s32>(srcEntry, 0x38) + srcEntry), field<s32>(srcEntry, 0x3C));
                    field<s32>(field<s32>(binaryObj, 0x10), entryWord * 8 + 0xE4) = field<s32>(srcEntry, 0x3C);
                    s32 srcUniforms = field<s32>(srcEntry, 0x30) + srcEntry;
                    s32 srcUniformNum = field<s32>(srcEntry, 0x34);
                    if (srcUniformNum != 0) {
                        s32 v94 = srcUniformNum & 1;
                        s32 v95 = 0;
                        if (v94 != 0) {
                            s32 v96 = (entryWord << 3) + 0x5C;
                            do {
                                if (field<u16>(srcUniforms, v95 * 8 + 0x4) >= 16) {
                                    s32 v97 = field<s32>(binaryObj, 0x10);
                                    field<s32>(v97, v96)++;
                                }
                                v95++;
                            } while ((u32)v95 < (u32)v94);
                        }
                        if ((u32)field<s32>(srcEntry, 0x34) > (u32)v94) {
                            s32 v98 = (entryWord << 3) + 0x5C;
                            do {
                                s32 v99 = srcUniforms + (v94 << 3);
                                if (field<u16>(v99, 0x4) >= 16) {
                                    s32 v100 = field<s32>(binaryObj, 0x10);
                                    field<s32>(v100, v98)++;
                                }
                                if (field<u16>(v99, 0xC) >= 16) {
                                    s32 v101 = field<s32>(binaryObj, 0x10);
                                    field<s32>(v101, v98)++;
                                }
                                v94 += 2;
                            } while ((u32)field<s32>(srcEntry, 0x34) > (u32)v94);
                        }
                    }
                    s32 v102 = (entryWord << 3) + 0x5C;
                    s32 v103 = field<s32>(field<s32>(binaryObj, 0x10), v102);
                    if (v103 != 0) {
                        void* sNngxAllocator8 = sNngxAllocator;
                        if (!sNngxAllocator8) {
                            newUniforms = 0;
                        } else {
                            newUniforms = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator8)(0x10000, 0x100, 0, v103 * 0x14);
                        }
                        field<s32>(field<s32>(binaryObj, 0x10), entryWord * 8 + 0x58) = newUniforms;
                        s32 v106 = field<s32>(binaryObj, 0x10);
                        if (newUniforms == 0) break;
                        field<s32>(v106, v102) = 0;
                    }
                    s32 uniformIndex = 0;
                    if (field<s32>(srcEntry, 0x34) != 0) {
                        s32 v108 = (entryWord << 3) + 0x58;
                        do {
                            s32 v109 = field<s32>(binaryObj, 0x10);
                            s32 srcUniform = srcUniforms + (uniformIndex << 3);
                            s32 swizzleNum = 0;
                            s32 dotPos = -1;
                            s32 charPos = swizzleNum;
                            s32 uniformName = field<s32>(srcUniform, 0x0) + field<s32>(v109, v89);
                            if (field<u8>(uniformName, 0x0) != 0) {
                                do {
                                    s8 character = field<s8>(uniformName, charPos);
                                    if (character == 0x2E) {
                                        dotPos = charPos;
                                    } else if (dotPos != -1) {
                                        if (character == 0x78 || character == 0x79 || character == 0x7A || character == 0x77) {
                                            swizzleNum++;
                                        } else {
                                            dotPos = -1;
                                            swizzleNum = 0;
                                        }
                                    }
                                    charPos++;
                                } while (field<u8>(uniformName, charPos) != 0);
                                if (swizzleNum != 0) goto L2C6;
                            }
                            swizzleNum = 4;
                        L2C6:;
                            u16 lastRegister = field<u16>(srcUniform, 0x6);
                            if (lastRegister >= 16) {
                                if (lastRegister >= 0x70) {
                                    if (lastRegister >= 0x78) {
                                        s32 v117 = field<s32>(v109, v102);
                                        field<s32>(field<s32>(v109, v108), v117 * 20) = 0x8B56;
                                        s32 v118 = field<s32>(binaryObj, 0x10);
                                        s32 v119 = field<s32>(v118, v102);
                                        field<s32>(field<s32>(v118, v108), v119 * 20 + 0x4) = field<u16>(srcUniform, 0x4) - 0x78;
                                        s32 v120 = field<s32>(binaryObj, 0x10);
                                        s32 v121 = field<s32>(v120, v102);
                                        field<s32>(field<s32>(v120, v108), v121 * 20 + 0x8) = 0;
                                        s32 v122 = field<s32>(binaryObj, 0x10);
                                        s32 v123 = field<s32>(v122, v102);
                                        field<s32>(field<s32>(v122, v108), v123 * 20 + 0xC) = field<s32>(srcUniform, 0x0);
                                        s32 v124 = field<s32>(binaryObj, 0x10);
                                        s32 v125 = field<s32>(v124, v102);
                                        field<s32>(field<s32>(v124, v108), v125 * 20 + 0x10) = field<u16>(srcUniform, 0x6) - field<u16>(srcUniform, 0x4) + 1;
                                        s32 v126 = field<s32>(binaryObj, 0x10);
                                        field<s32>(v126, v102)++;
                                    } else {
                                        s32 v127 = field<s32>(v109, v102);
                                        field<s32>(field<s32>(v109, v108), v127 * 20) = 0x8B54;
                                        s32 v128 = field<s32>(binaryObj, 0x10);
                                        s32 v129 = field<s32>(v128, v102);
                                        field<s32>(field<s32>(v128, v108), v129 * 20 + 0x4) = field<u16>(srcUniform, 0x4) - 0x70;
                                        s32 v130 = field<s32>(binaryObj, 0x10);
                                        s32 v131 = field<s32>(v130, v102);
                                        field<s32>(field<s32>(v130, v108), v131 * 20 + 0x8) = 0;
                                        s32 v132 = field<s32>(binaryObj, 0x10);
                                        s32 v133 = field<s32>(v132, v102);
                                        field<s32>(field<s32>(v132, v108), v133 * 20 + 0xC) = field<s32>(srcUniform, 0x0);
                                        s32 v134 = field<s32>(binaryObj, 0x10);
                                        s32 v135 = field<s32>(v134, v102);
                                        field<s32>(field<s32>(v134, v108), v135 * 20 + 0x10) = field<u16>(srcUniform, 0x6) - field<u16>(srcUniform, 0x4) + 1;
                                        s32 v136 = field<s32>(binaryObj, 0x10);
                                        field<s32>(v136, v102)++;
                                    }
                                } else {
                                    s32 v137 = field<s32>(v109, v102);
                                    s32 registerNum = lastRegister - field<u16>(srcUniform, 0x4) + 1;
                                    field<s32>(field<s32>(v109, v108), v137 * 20 + 0x10) = registerNum;
                                    if (swizzleNum == 1) {
                                        s32 v139 = field<s32>(binaryObj, 0x10);
                                        s32 v140 = field<s32>(v139, v102);
                                        field<s32>(field<s32>(v139, v108), v140 * 20) = 0x1406;
                                    } else if (swizzleNum == 2) {
                                        if ((registerNum & 1) != 0) {
                                            s32 v141 = field<s32>(binaryObj, 0x10);
                                            s32 v142 = field<s32>(v141, v102);
                                            field<s32>(field<s32>(v141, v108), v142 * 20) = 0x8B50;
                                        } else {
                                            s32 v143 = field<s32>(binaryObj, 0x10);
                                            s32 v144 = field<s32>(v143, v102);
                                            field<s32>(field<s32>(v143, v108), v144 * 20) = 0x8B5A;
                                        }
                                    } else if (swizzleNum == 3) {
                                        s32 v145 = (s32)(((s64)0x55555556 * registerNum) >> 32);
                                        s32 v146 = v145 - (v145 >> 0x1F);
                                        if (v146 - (v146 << 2) + registerNum != 0) {
                                            s32 v147 = field<s32>(binaryObj, 0x10);
                                            s32 v148 = field<s32>(v147, v102);
                                            field<s32>(field<s32>(v147, v108), v148 * 20) = 0x8B51;
                                        } else {
                                            s32 v149 = field<s32>(binaryObj, 0x10);
                                            s32 v150 = field<s32>(v149, v102);
                                            field<s32>(field<s32>(v149, v108), v150 * 20) = 0x8B5B;
                                        }
                                    } else if (swizzleNum == 4) {
                                        if ((registerNum & 3) != 0) {
                                            s32 v151 = field<s32>(binaryObj, 0x10);
                                            s32 v152 = field<s32>(v151, v102);
                                            field<s32>(field<s32>(v151, v108), v152 * 20) = 0x8B52;
                                        } else {
                                            s32 v153 = field<s32>(binaryObj, 0x10);
                                            s32 v154 = field<s32>(v153, v102);
                                            field<s32>(field<s32>(v153, v108), v154 * 20) = 0x8B5C;
                                        }
                                    }
                                    s32 v155 = field<s32>(binaryObj, 0x10);
                                    s32 v156 = field<s32>(v155, v102);
                                    field<s32>(field<s32>(v155, v108), v156 * 20 + 0x4) = field<u16>(srcUniform, 0x4) - 16;
                                    if (dotPos == -1) {
                                        s32 v157 = field<s32>(binaryObj, 0x10);
                                        s32 v158 = field<s32>(v157, v102);
                                        field<s32>(field<s32>(v157, v108), v158 * 20 + 0x8) = 0;
                                    } else {
                                        s8 swizzle = field<s8>(uniformName, dotPos + 0x1);
                                        if (swizzle == 0x77) {
                                            s32 v160 = field<s32>(binaryObj, 0x10);
                                            s32 v161 = field<s32>(v160, v102);
                                            field<s32>(field<s32>(v160, v108), v161 * 20 + 0x8) = 3;
                                        } else {
                                            if (swizzle != 0x78) {
                                                if (swizzle == 0x79) {
                                                    s32 v162 = field<s32>(binaryObj, 0x10);
                                                    s32 v163 = field<s32>(v162, v102);
                                                    field<s32>(field<s32>(v162, v108), v163 * 20 + 0x8) = 1;
                                                    goto L393;
                                                }
                                                if (swizzle == 0x7A) {
                                                    s32 v164 = field<s32>(binaryObj, 0x10);
                                                    s32 v165 = field<s32>(v164, v102);
                                                    field<s32>(field<s32>(v164, v108), v165 * 20 + 0x8) = 2;
                                                    goto L393;
                                                }
                                            }
                                            s32 v166 = field<s32>(binaryObj, 0x10);
                                            s32 v167 = field<s32>(v166, v102);
                                            field<s32>(field<s32>(v166, v108), v167 * 20 + 0x8) = 0;
                                        }
                                    L393:;
                                        field<u8>(uniformName, dotPos) = 0;
                                    }
                                    s32 v168 = field<s32>(binaryObj, 0x10);
                                    s32 v169 = field<s32>(v168, v102);
                                    field<s32>(field<s32>(v168, v108), v169 * 20 + 0xC) = field<s32>(srcUniform, 0x0);
                                    s32 v170 = field<s32>(binaryObj, 0x10);
                                    field<s32>(v170, v102)++;
                                }
                            } else {
                                u16 firstRegister = field<u16>(srcUniform, 0x4);
                                if (lastRegister == firstRegister) {
                                    if (swizzleNum == 1) {
                                        field<s32>(v109, entryWord * 8 + firstRegister * 8 + 0x60) = 0x1406;
                                    } else if (swizzleNum == 2) {
                                        field<s32>(v109, entryWord * 8 + firstRegister * 8 + 0x60) = 0x8B50;
                                    } else if (swizzleNum == 3) {
                                        field<s32>(v109, entryWord * 8 + firstRegister * 8 + 0x60) = 0x8B51;
                                    } else if (swizzleNum == 4) {
                                        field<s32>(v109, entryWord * 8 + firstRegister * 8 + 0x60) = 0x8B52;
                                    }
                                } else if (lastRegister - firstRegister == 1) {
                                    field<s32>(v109, entryWord * 8 + firstRegister * 8 + 0x60) = 0x8B5A;
                                } else if (lastRegister - firstRegister == 2) {
                                    field<s32>(v109, entryWord * 8 + firstRegister * 8 + 0x60) = 0x8B5B;
                                } else if (lastRegister - firstRegister == 3) {
                                    field<s32>(v109, entryWord * 8 + firstRegister * 8 + 0x60) = 0x8B5C;
                                }
                                field<s32>(field<s32>(binaryObj, 0x10), entryWord * 8 + field<u16>(srcUniform, 0x4) * 8 + 0x64) = field<s32>(srcUniform, 0x0);
                                if (dotPos != -1) field<u8>(uniformName, dotPos) = 0;
                            }
                            uniformIndex++;
                        } while ((u32)field<s32>(srcEntry, 0x34) > (u32)uniformIndex);
                    }
                }
                if (field<s32>(data, 0x4) == entryIndex) {
                    isFailed = 0;
                    goto L429;
                }
            }
            if (isFailed != 0) return;
        L429:;
            s32 shaderIndex = 0;
            if (num > 0) {
                do {
                    s32 shaderId = shaders[shaderIndex];
                    nngx::Shader* shaderObj = sProgramState->mShaders[(shaderId & 0x1FF)];
                    if (shaderObj) {
                        while (shaderObj->mId != shaderId) {
                            shaderObj = shaderObj->mNext;
                            if (!shaderObj) break;
                        }
                    }
                    nngx::ShaderBinary* binary = shaderObj->mBinary;
                    if (binary) {
                        s32 referenceNum = binary->mReferenceNum - 1;
                        binary->mReferenceNum = referenceNum;
                        nngx::ShaderBinary* oldBinary = shaderObj->mBinary;
                        if (referenceNum == 0) nngx::deleteShaderBinary(oldBinary);
                    }
                    shaderObj->mBinary = (nngx::ShaderBinary*)binaryObj;
                    shaderObj->mEntryIndex = shaderIndex;
                    shaderIndex++;
                } while (shaderIndex < num);
                if (isFailed != 0) return;
            }
            field<s32>(binaryObj, 0x18) = num;
            field<s32>(binaryObj, 0x1C) = 0;
            nngx::Shader** p5 = &sProgramState->mShaders[510];
            field<s32>(binaryObj, 0x20) = (s32)p5[2];
            nngx::Shader* p52 = p5[2];
            if (p52) field<s32>(p52, 0x1C) = binaryObj;
            p5[2] = (nngx::Shader*)binaryObj;
        }
    }
}

s32 glCreateShader(s32 type)
{
    s32 bucket;
    s32 shaderObj;
    s32 newShader;
    void* sNngxAllocator2 = sNngxAllocator;
    if (!sNngxAllocator2) {
        newShader = 0;
    } else {
        newShader = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 0x1C);
    }
    field<s32>(newShader, 0x0) = 0;
    field<s32>(newShader, 0x4) = 0;
    field<s32>(newShader, 0x8) = 0;
    field<s32>(newShader, 0xC) = 0;
    field<s32>(newShader, 0x10) = 0;
    field<s32>(newShader, 0x14) = 0;
    field<s32>(newShader, 0x18) = 0;
    field<s32>(newShader, 0xC) = type;
    s32 shaderId = sNextShaderId;
    nngx::ProgramState* programState = sProgramState;
    for (;;) {
        bucket = (s32)((u8*)programState + (shaderId & 0x1FF) * 4);
        shaderObj = field<s32>(bucket, 0x808);
        if (shaderObj != 0) {
            s32 firstId = field<s32>(shaderObj, 0x8);
            s32 v6 = shaderId;
            if (firstId != v6) {
                if ((u32)firstId > (u32)v6) {
                    field<s32>(newShader, 0x8) = shaderId;
                    field<s32>(newShader, 0x18) = (s32)programState->mShaders[(shaderId & 0x1FF)];
                    goto L2E;
                }
                s32 nextShader = field<s32>(shaderObj, 0x18);
                s32 isUsed = 0;
                if (nextShader == 0) break;
                do {
                    s32 nextId = field<s32>(nextShader, 0x8);
                    s32 v10 = shaderId;
                    if (nextId == v10) {
                        isUsed = 1;
                        break;
                    }
                    if ((u32)nextId > (u32)v10) {
                        field<s32>(newShader, 0x8) = shaderId;
                        field<s32>(shaderObj, 0x18) = newShader;
                        field<s32>(newShader, 0x18) = nextShader;
                        goto L49;
                    }
                    shaderObj = nextShader;
                    nextShader = field<s32>(nextShader, 0x18);
                } while (nextShader != 0);
                if (0 != 0) goto L49;
                if (isUsed == 0 && nextShader == 0) break;
            }
            shaderId++;
            continue;
        }
        field<s32>(newShader, 0x8) = shaderId;
        field<s32>(newShader, 0x18) = 0;
        bucket = (s32)((u8*)programState + (shaderId & 0x1FF) * 4);
    L2E:;
        field<s32>(bucket, 0x808) = newShader;
    L49:;
        sNextShaderId = shaderId + 1;
        return shaderId;
    }
    field<s32>(shaderObj, 0x18) = newShader;
    field<s32>(newShader, 0x8) = shaderId;
    field<s32>(newShader, 0x18) = 0;
    goto L49;
}

s32 glCreateProgram()
{
    s32 bucket;
    s32 programObj;
    void* newMemory;
    void* sNngxAllocator2 = sNngxAllocator;
    if (!sNngxAllocator2) {
        newMemory = NULL;
    } else {
        newMemory = (void*)((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 0xE9C);
    }
    void* newProgram = newMemory;
    __aeabi_memclr(newMemory, 0xE9C);
    s32 programId = sNextProgramId;
    nngx::ProgramState* programState = sProgramState;
    for (;;) {
        bucket = (s32)((u8*)programState + (programId & 0x1FF) * 4);
        programObj = field<s32>(bucket, 0x8);
        if (programObj != 0) {
            s32 firstId = field<s32>(programObj, 0x4);
            s32 v7 = programId;
            if (firstId != v7) {
                if ((u32)firstId > (u32)v7) {
                    field<s32>(newProgram, 0x4) = programId;
                    field<s32>(newProgram, 0x0) = (s32)programState->mPrograms[(programId & 0x1FF)];
                    goto L2A;
                }
                s32 nextProgram = field<s32>(programObj, 0x0);
                s32 isUsed = 0;
                if (nextProgram == 0) break;
                do {
                    s32 nextId = field<s32>(nextProgram, 0x4);
                    s32 v11 = programId;
                    if (nextId == v11) {
                        isUsed = 1;
                        break;
                    }
                    if ((u32)nextId > (u32)v11) {
                        field<s32>(newProgram, 0x4) = programId;
                        field<s32>(programObj, 0x0) = (s32)newProgram;
                        field<s32>(newProgram, 0x0) = nextProgram;
                        goto L45;
                    }
                    programObj = nextProgram;
                    nextProgram = field<s32>(nextProgram, 0x0);
                } while (nextProgram != 0);
                if (0 != 0) goto L45;
                if (isUsed == 0 && nextProgram == 0) break;
            }
            programId++;
            continue;
        }
        field<s32>(newProgram, 0x4) = programId;
        field<s32>(newProgram, 0x0) = 0;
        bucket = (s32)((u8*)programState + (programId & 0x1FF) * 4);
    L2A:;
        field<s32>(bucket, 0x8) = (s32)newProgram;
    L45:;
        sNextProgramId = programId + 1;
        return programId;
    }
    field<s32>(programObj, 0x0) = (s32)newProgram;
    field<s32>(newProgram, 0x4) = programId;
    field<s32>(newProgram, 0x0) = 0;
    goto L45;
}
