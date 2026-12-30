#include "Library/Nn/NngxState.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nn/NngxShader.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/ProgramState.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void nngx::markFramebufferDirty(s32* dirtyFlags)
{
    *dirtyFlags = 1;
}

void nngx::writeDefaultRegisters(s32* dirtyFlags)
{
    void* p;
    *dirtyFlags = 0x3FDC3FC;
    u32* sCommandPointer2 = sCommandPointer;
    if (sCommandPointer2 < sCommandBufferEnd) {
        *sCommandPointer2 = 1;
        sCommandPointer2[1] = 0x10245;
        sCommandPointer2 = &sCommandPointer2[2];
        sCommandPointer = sCommandPointer2;
    }
    if (sCommandPointer2 < sCommandBufferEnd) {
        *sCommandPointer2 = 0;
        sCommandPointer2[1] = 0x10244;
        sCommandPointer2 = &sCommandPointer2[2];
        sCommandPointer = sCommandPointer2;
    }
    if (sCommandPointer2 < sCommandBufferEnd) {
        *sCommandPointer2 = (s32)(s32)0x80000000;
        sCommandPointer2[1] = 0x80289;
        sCommandPointer2 = &sCommandPointer2[2];
        sCommandPointer = sCommandPointer2;
    }
    if (sCommandPointer2 < sCommandBufferEnd) {
        *sCommandPointer2 = 0;
        sCommandPointer2[1] = 0xB0229;
        sCommandPointer2 = &sCommandPointer2[2];
        sCommandPointer = sCommandPointer2;
    }
    if (sCommandPointer2 < sCommandBufferEnd) {
        *sCommandPointer2 = 0;
        sCommandPointer2[1] = 0xF0252;
        sCommandPointer2 = &sCommandPointer2[2];
        sCommandPointer = sCommandPointer2;
    }
    if (sCommandPointer2 < sCommandBufferEnd) {
        *sCommandPointer2 = 0;
        sCommandPointer2[1] = 0xF0251;
        sCommandPointer2 = &sCommandPointer2[2];
        sCommandPointer = sCommandPointer2;
    }
    if (sCommandPointer2 < sCommandBufferEnd) {
        *sCommandPointer2 = 0;
        sCommandPointer2[1] = 0xF0254;
        sCommandPointer2 = &sCommandPointer2[2];
        sCommandPointer = sCommandPointer2;
    }
    if (sCommandPointer2 < sCommandBufferEnd) {
        *sCommandPointer2 = 0;
        sCommandPointer2[1] = 0x10253;
        sCommandPointer2 = &sCommandPointer2[2];
        sCommandPointer = sCommandPointer2;
    }
    if (sCommandPointer2 < sCommandBufferEnd) {
        *sCommandPointer2 = 0;
        sCommandPointer2[1] = 0xF0242;
        sCommandPointer2 = &sCommandPointer2[2];
        sCommandPointer = sCommandPointer2;
    }
    if (sCommandPointer2 < sCommandBufferEnd) {
        *sCommandPointer2 = 0;
        sCommandPointer2[1] = 0xF024A;
        sCommandPointer2 = &sCommandPointer2[2];
        sCommandPointer = sCommandPointer2;
    }
    if (sCommandPointer2 < sCommandBufferEnd) {
        *sCommandPointer2 = 0;
        sCommandPointer2[1] = 0x5025E;
        sCommandPointer = &sCommandPointer2[2];
    }
    nngx::fillRegisters(0x101, 7, 0);
    u32* sCommandPointer3 = sCommandPointer;
    if (sCommandPointer3 < sCommandBufferEnd) {
        *sCommandPointer3 = 0x10140;
        sCommandPointer3[1] = 0xF011F;
        sCommandPointer = &sCommandPointer3[2];
    }
    sBlendFuncRegister = 0x1010000;
    sDepthTestRegister = 0x1F40;
    sStencilTestRegister = (s32)(s32)0xFF00FF10;
    sEarlyDepthFuncRegister = 3;
    sEarlyDepthClearRegister = 0xFFFFFF;
    sStencilOpRegister = 0;
    sLogicOpRegister = 3;
    sBlendColorRegister = 0;
    sGasDepthFuncRegister = 0x3000000;
    u32* sCommandPointer4 = sCommandPointer;
    if (sCommandPointer4 < sCommandBufferEnd) {
        *sCommandPointer4 = 0xE40100;
        sCommandPointer4[1] = 0xF0100;
        sCommandPointer4 = &sCommandPointer4[2];
        sCommandPointer = sCommandPointer4;
    }
    if (sCommandPointer4 < sCommandBufferEnd) {
        *sCommandPointer4 = sBlendFuncRegister;
        sCommandPointer4[1] = 0xF0101;
        sCommandPointer4 = &sCommandPointer4[2];
        sCommandPointer = sCommandPointer4;
    }
    if (sCommandPointer4 < sCommandBufferEnd) {
        *sCommandPointer4 = sDepthTestRegister;
        sCommandPointer4[1] = 0xF0107;
        sCommandPointer4 = &sCommandPointer4[2];
        sCommandPointer = sCommandPointer4;
    }
    if (sCommandPointer4 < sCommandBufferEnd) {
        *sCommandPointer4 = sStencilTestRegister;
        sCommandPointer4[1] = 0xF0105;
        sCommandPointer4 = &sCommandPointer4[2];
        sCommandPointer = sCommandPointer4;
    }
    if (sCommandPointer4 < sCommandBufferEnd) {
        *sCommandPointer4 = sEarlyDepthFuncRegister;
        sCommandPointer4[1] = 0x10061;
        sCommandPointer4 = &sCommandPointer4[2];
        sCommandPointer = sCommandPointer4;
    }
    if (sCommandPointer4 < sCommandBufferEnd) {
        *sCommandPointer4 = 0;
        sCommandPointer4[1] = 0x10062;
        sCommandPointer4 = &sCommandPointer4[2];
        sCommandPointer = sCommandPointer4;
    }
    if (sCommandPointer4 < sCommandBufferEnd) {
        *sCommandPointer4 = 0;
        sCommandPointer4[1] = 0xF0065;
        sCommandPointer4 = &sCommandPointer4[2];
        sCommandPointer = sCommandPointer4;
    }
    if (sCommandPointer4 < sCommandBufferEnd) {
        *sCommandPointer4 = 0;
        sCommandPointer4[1] = 0xF0066;
        sCommandPointer4 = &sCommandPointer4[2];
        sCommandPointer = sCommandPointer4;
    }
    if (sCommandPointer4 < sCommandBufferEnd) {
        *sCommandPointer4 = 0;
        sCommandPointer4[1] = 0xF0067;
        sCommandPointer4 = &sCommandPointer4[2];
        sCommandPointer = sCommandPointer4;
    }
    if (sCommandPointer4 < sCommandBufferEnd) {
        *sCommandPointer4 = 0;
        sCommandPointer4[1] = 0x10118;
        sCommandPointer4 = &sCommandPointer4[2];
        sCommandPointer = sCommandPointer4;
    }
    if (sCommandPointer4 < sCommandBufferEnd) {
        *sCommandPointer4 = 0;
        sCommandPointer4[1] = 0xF011B;
        sCommandPointer4 = &sCommandPointer4[2];
        sCommandPointer = sCommandPointer4;
    }
    if (sCommandPointer4 < sCommandBufferEnd) {
        *sCommandPointer4 = sEarlyDepthClearRegister;
        sCommandPointer4[1] = 0x7006A;
        sCommandPointer4 = &sCommandPointer4[2];
        sCommandPointer = sCommandPointer4;
    }
    if (sCommandPointer4 < sCommandBufferEnd) {
        *sCommandPointer4 = sLogicOpRegister;
        sCommandPointer4[1] = 0xF0102;
        sCommandPointer4 = &sCommandPointer4[2];
        sCommandPointer = sCommandPointer4;
    }
    if (sCommandPointer4 < sCommandBufferEnd) {
        *sCommandPointer4 = sGasDepthFuncRegister;
        sCommandPointer4[1] = 0x80126;
        sCommandPointer = &sCommandPointer4[2];
    }
    nngx::fillRegisters(64, 16, 0);
    nngx::fillRegisters(0x50, 7, 0x1F1F1F1F);
    u32* sCommandPointer5 = sCommandPointer;
    if (sCommandPointer5 < sCommandBufferEnd) {
        *sCommandPointer5 = 0x100;
        sCommandPointer5[1] = 0xF0058;
        sCommandPointer5 = &sCommandPointer5[2];
        sCommandPointer = sCommandPointer5;
    }
    if (sCommandPointer5 < sCommandBufferEnd) {
        *sCommandPointer5 = 1;
        sCommandPointer5[1] = 0xF004C;
        sCommandPointer5 = &sCommandPointer5[2];
        sCommandPointer = sCommandPointer5;
    }
    if (sCommandPointer5 < sCommandBufferEnd) {
        *sCommandPointer5 = 0;
        sCommandPointer5[1] = 0xF006F;
        sCommandPointer5 = &sCommandPointer5[2];
        sCommandPointer = sCommandPointer5;
    }
    if (sCommandPointer5 < sCommandBufferEnd) {
        *sCommandPointer5 = 0;
        sCommandPointer5[1] = 0x20060;
        sCommandPointer5 = &sCommandPointer5[2];
        sCommandPointer = sCommandPointer5;
    }
    if (sCommandPointer5 < sCommandBufferEnd) {
        *sCommandPointer5 = 0x20000;
        sCommandPointer5[1] = 0xC0069;
        sCommandPointer5 = &sCommandPointer5[2];
        sCommandPointer = sCommandPointer5;
    }
    if (sCommandPointer5 < sCommandBufferEnd) {
        *sCommandPointer5 = 0xF;
        sCommandPointer5[1] = 0xF0113;
        sCommandPointer5 = &sCommandPointer5[2];
        sCommandPointer = sCommandPointer5;
    }
    if (sCommandPointer5 < sCommandBufferEnd) {
        *sCommandPointer5 = 0xF;
        sCommandPointer5[1] = 0xF0112;
        sCommandPointer5 = &sCommandPointer5[2];
        sCommandPointer = sCommandPointer5;
    }
    if (sCommandPointer5 < sCommandBufferEnd) {
        *sCommandPointer5 = 3;
        sCommandPointer5[1] = 0xF0114;
        sCommandPointer5 = &sCommandPointer5[2];
        sCommandPointer = sCommandPointer5;
    }
    if (sCommandPointer5 < sCommandBufferEnd) {
        *sCommandPointer5 = 3;
        sCommandPointer5[1] = 0xF0115;
        sCommandPointer = &sCommandPointer5[2];
    }
    for (s32 i = 0; i < 7; i++) {
        u32* sCommandPointer6 = sCommandPointer;
        if (sCommandPointer6 < sCommandBufferEnd) {
            *sCommandPointer6 = i << 8;
            sCommandPointer6[1] = 0xF01C5;
            sCommandPointer = &sCommandPointer6[2];
        }
        for (s32 v = 0; v < 0x100; v += 8) {
            nngx::fillRegisters(0x1C8, 8, 0);
        }
    }
    u32* sCommandPointer7 = sCommandPointer;
    if (sCommandPointer7 < sCommandBufferEnd) {
        *sCommandPointer7 = (s32)(s32)0x80000000;
        sCommandPointer7[1] = 0xF0290;
        sCommandPointer = &sCommandPointer7[2];
    }
    for (s32 v2 = 0; v2 < 0x60; v2 += 2) {
        nngx::fillRegisters(0x291, 8, 0);
    }
    void* sNngxAllocator2 = sNngxAllocator;
    if (!sNngxAllocator2) {
        p = NULL;
    } else {
        p = (void*)((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 0x4000);
    }
    void* p2 = p;
    __aeabi_memclr(p, 0x4000);
    u32* sCommandPointer8 = sCommandPointer;
    if (sCommandPointer8 < sCommandBufferEnd) {
        *sCommandPointer8 = 0;
        sCommandPointer8[1] = 0xF02CB;
        sCommandPointer = &sCommandPointer8[2];
    }
    nngx::writeDataToRegister(0x2CC, 0x200, p2);
    u32* sCommandPointer9 = sCommandPointer;
    if (sCommandPointer9 < sCommandBufferEnd) {
        *sCommandPointer9 = 0x200;
        sCommandPointer9[1] = 0xF029B;
        sCommandPointer = &sCommandPointer9[2];
    }
    nngx::writeDataToRegister(0x29C, 0xE00, p2);
    u32* sCommandPointer10 = sCommandPointer;
    if (sCommandPointer10 < sCommandBufferEnd) {
        *sCommandPointer10 = 0;
        sCommandPointer10[1] = 0xF02BF;
        sCommandPointer = &sCommandPointer10[2];
    }
    void* sNngxDeallocator2 = sNngxDeallocator;
    if (sNngxDeallocator2) ((void (*)(s32, s32, s32, s32))sNngxDeallocator2)(0x10000, 0x100, 0, (s32)p2);
    for (s32 j = 0; j < 4; j++) {
        u32* sCommandPointer11 = sCommandPointer;
        if (sCommandPointer11 < sCommandBufferEnd) {
            *sCommandPointer11 = 0;
            sCommandPointer11[1] = j + 0x2B1 | 0xF0000;
            sCommandPointer = &sCommandPointer11[2];
        }
    }
    nngx::fillRegisters(0x28B, 2, -1);
    nngx::fillRegisters(0x205, 0x24, 0);
    u32* sCommandPointer12 = sCommandPointer;
    if (sCommandPointer12 < sCommandBufferEnd) {
        *sCommandPointer12 = 1;
        sCommandPointer12[1] = 0xF01D4;
        sCommandPointer12 = &sCommandPointer12[2];
        sCommandPointer = sCommandPointer12;
    }
    if (sCommandPointer12 < sCommandBufferEnd) {
        *sCommandPointer12 = (s32)(s32)0xFEFCF8F0;
        sCommandPointer12[1] = 0xF00AE;
        sCommandPointer = &sCommandPointer12[2];
    }
    nngx::ProgramState* sProgramState2 = sProgramState;
    for (s32 k = 0; k < 0xBD; k++) {
        s32 v12 = (s32)((u8*)sProgramState2 + k + 0x1000);
        u32* sCommandPointer13 = (u32*)field<u8>(v12, 0x5F4);
        u32* p3 = sCommandPointer13;
        u32* p4 = NULL;
        if (p3 != p4) {
            sCommandPointer13 = sCommandPointer;
            p3 = sCommandPointer13;
            p4 = sCommandBufferEnd;
        }
        if (p3 < p4) {
            *sCommandPointer13 = sProgramState2->mRegisterValues[k];
            sCommandPointer = &sCommandPointer13[1];
            sCommandPointer13[1] = sRegisterAddresses[k] | field<u8>(v12, 0x5F4) << 16;
            sCommandPointer = &sCommandPointer13[2];
        }
    }
}

void nngx::resetLightingState(nngx::DirtyFlags* state)
{
    nngx::ContextState* sContextState2 = sContextState;
    state->mLightingFlags = 0x1C00;
    u32* sCommandPointer2 = (u32*)(sContextState2->mTextureUnitRegister & ~0x2000 | 0x11000);
    sContextState2->mTextureUnitRegister = (s32)sCommandPointer2;
    u32* sCommandPointer3 = sCommandPointer;
    if (sCommandPointer3 < sCommandBufferEnd) {
        *sCommandPointer3 = (s32)sCommandPointer2;
        sCommandPointer2 = (u32*)0xD0080;
        sCommandPointer3[1] = (s32)sCommandPointer2;
        sCommandPointer = &sCommandPointer3[2];
    }
    for (s32 i = 1; i <= 0x1E; i++) {
        if (i == 0xC) {
            sCommandPointer2 = sCommandPointer;
            if (sCommandPointer2 < sCommandBufferEnd) {
                *sCommandPointer2 = 0xFF0000;
                sCommandPointer2[1] = 0xF008C;
                sCommandPointer2 = &sCommandPointer2[2];
                sCommandPointer = sCommandPointer2;
            }
        } else {
            u32* p = (u32*)i;
            s32 v = 0xF;
            if ((u32)(s32)p != (u32)v) {
                sCommandPointer2 = sCommandPointer;
                p = sCommandPointer2;
                v = (s32)sCommandBufferEnd;
            }
            if ((u32)(s32)p < (u32)v) {
                *sCommandPointer2 = 0;
                sCommandPointer2[1] = i + 128 | 0xF0000;
                sCommandPointer2 = &sCommandPointer2[2];
                sCommandPointer = sCommandPointer2;
            }
        }
    }
}

nn::os::ScopedLock::ScopedLock(nn::os::CriticalSection* criticalSection)
{
    s32 lockState;
    mCriticalSection = criticalSection;
    if (tls() != criticalSection->mOwner) {
        s32 isAcquired = 0;
        for (;;) {
            lockState = ldrex((s32)criticalSection);
            if (lockState > 0) {
                s32 storeResult = strex(-lockState, (s32)criticalSection);
                if (storeResult != 0) continue;
                break;
            }
            clrex();
        L13:;
            if (isAcquired != 0) {
                criticalSection->mOwner = tls();
                goto L19;
            }
            criticalSection->enterImplWithoutBarrier();
            goto L19;
        }
        isAcquired = 1;
        goto L13;
    }
L19:;
    criticalSection->mLockCount++;
}
