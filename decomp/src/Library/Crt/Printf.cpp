#include "Library/Crt/Printf.hpp"

#include "Item/ItemDirectorGet.hpp"
#include "Library/Crt/CLocale.hpp"
#include "Library/Crt/String.hpp"
#include "Library/Crt/WideString.hpp"
#include "Library/FileLoadState.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/Command.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxlowCommands.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nn/SharedMemoryBlock.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/PrintfFlag.hpp"
#include "Library/Resource/ArchiveFileEntry.hpp"
#include "Library/Resource/FileLoadEntry.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include <stdarg.h>

s32 func_00288738(s32, s32, s32, s32);
s32 func_00288760(s32, s32, s32, s32);
s32 func_00288790(s32, s32, s32, s32);
s32 func_002887C4(s32, s32, s32, s32);
s32 func_002887E8(s32, s32, s32, s32);
s32 func_0028880C(s32, s32, s32, s32);

s32 tolower(s32 c)
{
    u8** ctypeTable = __rt_ctype_table();
    return ((*ctypeTable)[c] & 16) != 0 ? c + 32 : c;
}

s32 _mbrtowc(u16* out, s32 character, MbState* state)
{
    const u8* table = *__rt_ctype_table();
    if (table[0x101] == 1) {                                             // a character set with more than one byte for some
        const s32* entry = (const s32*)(table + 0x103);                  // how far its function is from the entry itself
        return ((s32 (*)(u16*, s32, MbState*))((s32)entry + *entry))(out, character, state);
    }
    if (table[character] == 0) return -1;
    *out = character;
    return 1;
}

void nn::os::LightSemaphore::acquire()
{
    s32 isAcquired;
    s32 isWaitStoreFailed;
    s32 v7;
    s32 isWaitStoreFailed2;
    for (;;) {
        s32 count = ldrex((s32)this);
        if (count <= 0) {
            clrex();
            isAcquired = 0;
        } else {
            s32 isStoreFailed = strex(count - 1, (s32)this);
            if (isStoreFailed != 0) continue;
            isAcquired = 1;
        }
        if (isAcquired != 0) break;
        do {
            s32 waitingNum = ldrexh((s32)&mWaitingNum);
            isWaitStoreFailed = strexh((s16)(waitingNum + 1), (s32)&mWaitingNum);
        } while (isWaitStoreFailed != 0);
        s32 v6 = ::svc<0x22, 0x3f>(v7, sAddressArbiter, (s32)this, 1, 1, (s32)this, 0);
        do {
            s32 waitingNum2 = ldrexh((s32)&mWaitingNum);
            isWaitStoreFailed2 = strexh((s16)(waitingNum2 - 1), (s32)&mWaitingNum);
        } while (isWaitStoreFailed2 != 0);
    }
}

s32 nn::os::LightSemaphore::release(s32 num)
{
    s32 v3;
    s32 v4;
    s32 count;
    s32 isStoreFailed;
    s16 maxCount = mMaxCount;
    do {
        count = ldrex((s32)this);
        isStoreFailed = strex(maxCount - num >= count ? count + num : maxCount, (s32)this);
    } while (isStoreFailed != 0);
    if (count <= 0 || mWaitingNum > 0) v3 = ::svc<0x22, 0x3f>(v4, sAddressArbiter, (s32)this, 0, num, count, (s32)this);
    return count;
}

s32 __aeabi_idivmod(s32 dividend, s32 divisor)
{
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;
    s32 v22;
    s32 v23;
    s32 v24;
    s32 v25;
    s32 v27;
    s32 v28;
    s32 v29;
    s32 v30;
    s32 v31;
    s32 v32;
    s32 v33;
    s32 v34;
    s32 v35;
    s32 v36;
    s32 v37;
    s32 v38;
    s32 v39;
    s32 v40;
    s32 v41;
    s32 v42;
    s32 v43;
    s32 v44;
    s32 v45;
    s32 v46;
    s32 v47;
    s32 v48;
    s32 v49;
    s32 v50;
    s32 v51;
    s32 v52;
    s32 v53;
    s32 v54;
    s32 v55;
    s32 v56;
    s32 v57;
    s32 v58;
    s32 v59;
    s32 v2;
L0_0:;
    if ((dividend | divisor) < 0) goto L50;
    goto L2;
L50:;
    v = divisor & (s32)0x80000000;
    if (v < 0) goto L51_1;
    goto L52;
L51_1:;
    divisor = -divisor;
L52:;
    v2 = v ^ dividend >> 0x1F;
    if ((u32)dividend >> 0x1F != 0) goto L53_1;
    goto L54;
L53_1:;
    dividend = -dividend;
L54:;
    if ((u32)dividend >> 4 < (u32)divisor) goto L74;
L56:;
    if ((u32)dividend >> 8 < (u32)divisor) goto L68;
L58:;
    divisor <<= 6;
    v |= (s32)0xFC000000;
    if ((u32)dividend >> 8 < (u32)divisor) goto L68;
L5C:;
    divisor <<= 6;
    v |= 0x3F00000;
    if ((u32)dividend >> 8 < (u32)divisor) goto L68;
L60:;
    divisor <<= 6;
    v |= 0xFC000;
    if ((u32)dividend >> 8 >= (u32)divisor) goto L63_1;
    goto L65;
L63_1:;
    divisor <<= 6;
    v |= 0x3F00;
L65:;
    if (0 >= (u32)divisor) goto L85;
    goto L68;
L85:;
    if (v2 >> 0x1F < 0) goto L86_1;
    goto L87_850;
L86_1:;
    __aeabi_idiv0();
    return 0;
L87_850:;
    __aeabi_idiv0();
    return 0;
L68:;
    v3 = (u32)dividend >> 7;
    v4 = divisor;
    if ((u32)v3 >= (u32)v4) goto L69_1;
    goto L6A;
L69_1:;
    dividend = dividend - (divisor << 7);
L6A:;
    v5 = v * 2 + ((u32)v3 >= (u32)v4);
    v6 = (u32)dividend >> 6;
    v7 = divisor;
    if ((u32)v6 >= (u32)v7) goto L6C_1;
    goto L6D;
L6C_1:;
    dividend = dividend - (divisor << 6);
L6D:;
    v8 = v5 * 2 + ((u32)v6 >= (u32)v7);
    v9 = (u32)dividend >> 5;
    v10 = divisor;
    if ((u32)v9 >= (u32)v10) goto L6F_1;
    goto L70;
L6F_1:;
    dividend = dividend - (divisor << 5);
L70:;
    v11 = v8 * 2 + ((u32)v9 >= (u32)v10);
    v12 = (u32)dividend >> 4;
    v13 = divisor;
    if ((u32)v12 >= (u32)v13) goto L72_1;
    goto L73;
L72_1:;
    dividend = dividend - (divisor << 4);
L73:;
    v = v11 * 2 + ((u32)v12 >= (u32)v13);
L74:;
    v14 = (u32)dividend >> 3;
    v15 = divisor;
    if ((u32)v14 >= (u32)v15) goto L75_1;
    goto L76;
L75_1:;
    dividend = dividend - (divisor << 3);
L76:;
    v16 = v * 2 + ((u32)v14 >= (u32)v15);
    v17 = (u32)dividend >> 2;
    v18 = divisor;
    if ((u32)v17 >= (u32)v18) goto L78_1;
    goto L79;
L78_1:;
    dividend = dividend - (divisor << 2);
L79:;
    v = v16 * 2 + ((u32)v17 >= (u32)v18);
    if ((s32)((join(v16, 0) + join(v16, 0) + join(((u32)v17 >= (u32)v18), 0)) >> 32) != 0) goto L67_1;
    goto L7B;
L67_1:;
    divisor = (u32)divisor >> 6;
    goto L68;
L7B:;
    v19 = (u32)dividend >> 1;
    v20 = divisor;
    if ((u32)v19 >= (u32)v20) goto L7C_1;
    goto L7D;
L7C_1:;
    dividend = dividend - (divisor << 1);
L7D:;
    v21 = v * 2 + ((u32)v19 >= (u32)v20);
    v22 = dividend;
    v23 = divisor;
    if ((u32)v22 < (u32)v23) goto L7F_1;
    goto L80;
L7F_1:;
L80:;
    v24 = v21 * 2 + ((u32)v22 >= (u32)v23);
    v25 = (u32)v2 >> 0x1E & 1;
    if (v2 >> 0x1F < 0) goto L82_1;
    goto L83;
L82_1:;
    v24 = -v24;
L83:;
    if (v25 != 0) goto L83_1;
    goto L84;
L83_1:;
L84:;
    return v24;
L2:;
    if ((u32)dividend >> 1 < (u32)divisor) goto L49;
    goto L4;
L49:;
    if ((u32)dividend < (u32)divisor) goto L4D;
    goto L4B;
L4D:;
    return 0;
L4B:;
    return 1;
L4:;
    s32 v26 = 0;
    if ((u32)dividend >> 4 < (u32)divisor) goto L3C;
L7:;
    if ((u32)dividend >> 8 < (u32)divisor) goto L30;
L9:;
    if ((u32)dividend >> 0xC < (u32)divisor) goto L23;
LB:;
    if ((u32)dividend >> 16 < (u32)divisor) goto L17;
LD:;
    divisor <<= 8;
    v26 |= (s32)0xFF000000;
    if ((u32)dividend >> 16 >= (u32)divisor) goto L10_1;
    goto L12;
L10_1:;
    v26 |= 0xFF0000;
    divisor <<= 8;
L12:;
    if ((u32)dividend >> 0xC < (u32)divisor) goto L23;
L14:;
    if (0 >= (u32)divisor) goto L87;
    goto L17;
L87:;
    __aeabi_idiv0();
    return 0;
L17:;
    v27 = (u32)dividend >> 0xF;
    v28 = divisor;
    if ((u32)v27 >= (u32)v28) goto L18_1;
    goto L19;
L18_1:;
    dividend = dividend - (divisor << 0xF);
L19:;
    v29 = v26 * 2 + ((u32)v27 >= (u32)v28);
    v30 = (u32)dividend >> 0xE;
    v31 = divisor;
    if ((u32)v30 >= (u32)v31) goto L1B_1;
    goto L1C;
L1B_1:;
    dividend = dividend - (divisor << 0xE);
L1C:;
    v32 = v29 * 2 + ((u32)v30 >= (u32)v31);
    v33 = (u32)dividend >> 0xD;
    v34 = divisor;
    if ((u32)v33 >= (u32)v34) goto L1E_1;
    goto L1F;
L1E_1:;
    dividend = dividend - (divisor << 0xD);
L1F:;
    v35 = v32 * 2 + ((u32)v33 >= (u32)v34);
    v36 = (u32)dividend >> 0xC;
    v37 = divisor;
    if ((u32)v36 >= (u32)v37) goto L21_1;
    goto L22;
L21_1:;
    dividend = dividend - (divisor << 0xC);
L22:;
    v26 = v35 * 2 + ((u32)v36 >= (u32)v37);
L23:;
    v38 = (u32)dividend >> 0xB;
    v39 = divisor;
    if ((u32)v38 >= (u32)v39) goto L24_1;
    goto L25;
L24_1:;
    dividend = dividend - (divisor << 0xB);
L25:;
    v40 = v26 * 2 + ((u32)v38 >= (u32)v39);
    v41 = (u32)dividend >> 0xA;
    v42 = divisor;
    if ((u32)v41 >= (u32)v42) goto L27_1;
    goto L28;
L27_1:;
    dividend = dividend - (divisor << 0xA);
L28:;
    v43 = v40 * 2 + ((u32)v41 >= (u32)v42);
    v44 = (u32)dividend >> 9;
    v45 = divisor;
    if ((u32)v44 >= (u32)v45) goto L2A_1;
    goto L2B;
L2A_1:;
    dividend = dividend - (divisor << 9);
L2B:;
    v46 = v43 * 2 + ((u32)v44 >= (u32)v45);
    v47 = (u32)dividend >> 8;
    v48 = divisor;
    if ((u32)v47 >= (u32)v48) goto L2D_1;
    goto L2E;
L2D_1:;
    dividend = dividend - (divisor << 8);
L2E:;
    v26 = v46 * 2 + ((u32)v47 >= (u32)v48);
    if ((s32)((join(v46, 0) + join(v46, 0) + join(((u32)v47 >= (u32)v48), 0)) >> 32) != 0) goto L16_1;
    goto L30;
L16_1:;
    divisor = (u32)divisor >> 8;
    goto L17;
L30:;
    v49 = (u32)dividend >> 7;
    v50 = divisor;
    if ((u32)v49 >= (u32)v50) goto L31_1;
    goto L32;
L31_1:;
    dividend = dividend - (divisor << 7);
L32:;
    v51 = v26 * 2 + ((u32)v49 >= (u32)v50);
    v52 = (u32)dividend >> 6;
    v53 = divisor;
    if ((u32)v52 >= (u32)v53) goto L34_1;
    goto L35;
L34_1:;
    dividend = dividend - (divisor << 6);
L35:;
    v54 = v51 * 2 + ((u32)v52 >= (u32)v53);
    v55 = (u32)dividend >> 5;
    v56 = divisor;
    if ((u32)v55 >= (u32)v56) goto L37_1;
    goto L38;
L37_1:;
    dividend = dividend - (divisor << 5);
L38:;
    v57 = v54 * 2 + ((u32)v55 >= (u32)v56);
    v58 = (u32)dividend >> 4;
    v59 = divisor;
    if ((u32)v58 >= (u32)v59) goto L3A_1;
    goto L3B;
L3A_1:;
    dividend = dividend - (divisor << 4);
L3B:;
    v26 = v57 * 2 + ((u32)v58 >= (u32)v59);
L3C:;
    s32 v60 = (u32)dividend >> 3;
    s32 v61 = divisor;
    if ((u32)v60 >= (u32)v61) goto L3D_1;
    goto L3E;
L3D_1:;
    dividend = dividend - (divisor << 3);
L3E:;
    s32 v62 = v26 * 2 + ((u32)v60 >= (u32)v61);
    s32 v63 = (u32)dividend >> 2;
    s32 v64 = divisor;
    if ((u32)v63 >= (u32)v64) goto L40_1;
    goto L41;
L40_1:;
    dividend = dividend - (divisor << 2);
L41:;
    s32 v65 = v62 * 2 + ((u32)v63 >= (u32)v64);
    s32 v66 = (u32)dividend >> 1;
    s32 v67 = divisor;
    if ((u32)v66 >= (u32)v67) goto L43_1;
    goto L44;
L43_1:;
    dividend = dividend - (divisor << 1);
L44:;
    s32 v68 = v65 * 2 + ((u32)v66 >= (u32)v67);
    s32 v69 = dividend;
    s32 v70 = divisor;
    if ((u32)v69 < (u32)v70) goto L46_1;
    goto L47;
L46_1:;
L47:;
    return v68 * 2 + ((u32)v69 >= (u32)v70);
}

s32 copyStringAt(sead::BufferedSafeString* dst, s32 at, const sead::SafeString& src, s32 copyLength)
{
    s32 copiedLength = dst->copyAt(at, src, copyLength);
    return copiedLength;
}

u32 nn::os::AddressSpaceManager::allocate(nn::os::SharedMemoryBlock* block, s32 size, s32 gap)
{
    nn::os::CriticalSection* criticalSection;
    s32 v12;
    s32 v10;
    s32 v14;
    s32 v9;
    s32 oldCounter;
    s32 isUnlockStoreFailed;
    s32 isStoreFailed;
    s32 v18;
    s32 v19;
    u32 start;
    nn::os::SharedMemoryBlock* lastBlock;
    nn::os::SharedMemoryBlock* nextBlock;
    s32 isLocked = 1;
    if (tls() != mLock.mOwner) {
        do {
            s32 counter = ldrex((s32)&mLock);
            if (counter <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            isStoreFailed = strex(-counter, (s32)&mLock);
        } while (isStoreFailed != 0);
        if (isLocked != 0) {
            mLock.mOwner = tls();
        } else {
            mLock.enterImplWithoutBarrier();
        }
    }
    mLock.mLockCount++;
    nn::os::SharedMemoryBlock* firstBlock = mBlocks;
    u32 end = mEnd;
    nn::os::SharedMemoryBlock* previousBlock = firstBlock ? firstBlock->mPrev : firstBlock;
    u32 spaceEnd = end;
    if (previousBlock) {
        nn::os::SharedMemoryBlock* firstBlock2 = mBlocks;
        do {
            s32 address = previousBlock->mAddress;
            if ((u32)(size + gap) <= end - (previousBlock->mSize + address)) goto L36;
            previousBlock = previousBlock != firstBlock2 ? previousBlock->mPrev : NULL;
            end = address - gap;
        } while (previousBlock);
    }
    previousBlock = NULL;
L36:;
    if (!previousBlock) {
        start = mStart;
        s32 newEnd = start + size;
        if (!firstBlock) {
            if (spaceEnd >= (u32)newEnd) goto L91;
            criticalSection = &mLock;
            s32 lockCountFull = mLock.mLockCount - 1;
            mLock.mLockCount = lockCountFull;
            if (lockCountFull != 0) return 0;
            nn::os::CriticalSection* criticalSection2 = criticalSection;
            criticalSection->mOwner = 0;
            do {
                v9 = ldrex((s32)criticalSection2);
                v10 = strex(-v9, (s32)criticalSection2);
            } while (v10 != 0);
            if (-v9 <= 1) return 0;
        } else {
            if ((u32)(newEnd + gap) <= (u32)firstBlock->mAddress) goto L4A;
            criticalSection = &mLock;
            s32 lockCountNoRoom = mLock.mLockCount - 1;
            mLock.mLockCount = lockCountNoRoom;
            if (lockCountNoRoom != 0) return 0;
            nn::os::CriticalSection* criticalSection3 = criticalSection;
            criticalSection->mOwner = 0;
            do {
                v12 = ldrex((s32)criticalSection3);
                v10 = strex(-v12, (s32)criticalSection3);
            } while (v10 != 0);
            if (-v12 <= 1) return 0;
        }
        s32 v13 = ::svc<0x22, 0x3f>(v14, sAddressArbiter, (s32)criticalSection, 0, 1, v10, gap);
        return 0;
    }
    start = previousBlock->mAddress + previousBlock->mSize + gap;
    lastBlock = firstBlock ? firstBlock->mPrev : firstBlock;
    nextBlock = lastBlock != previousBlock ? previousBlock->mNext : NULL;
    if (nextBlock) {
        if (firstBlock != nextBlock) {
            block->mNext = nextBlock;
            nextBlock->mPrev->mNext = block;
            block->mPrev = nextBlock->mPrev;
            nextBlock->mPrev = block;
            goto L94;
        }
        if (firstBlock) goto L4A;
        block->mNext = block;
        block->mPrev = block;
        goto L50;
    }
    if (firstBlock) {
        block->mNext = firstBlock;
        firstBlock->mPrev->mNext = block;
        block->mPrev = firstBlock->mPrev;
        firstBlock->mPrev = block;
        goto L94;
    }
L91:;
    block->mNext = block;
    block->mPrev = block;
    mBlocks = block;
    goto L94;
L4A:;
    block->mNext = firstBlock;
    firstBlock->mPrev->mNext = block;
    block->mPrev = firstBlock->mPrev;
    firstBlock->mPrev = block;
L50:;
    mBlocks = block;
L94:;
    block->mAddress = start;
    block->mSize = size;
    s32 lockCount = mLock.mLockCount - 1;
    mLock.mLockCount = lockCount;
    if (lockCount == 0) {
        mLock.mOwner = 0;
        do {
            oldCounter = ldrex((s32)&mLock);
            isUnlockStoreFailed = strex(-oldCounter, (s32)&mLock);
        } while (isUnlockStoreFailed != 0);
        if (-oldCounter > 1) v18 = ::svc<0x22, 0x3f>(v19, sAddressArbiter, (s32)&mLock, 0, 1, isUnlockStoreFailed, gap);
    }
    return start;
}

void al::ArchiveEntry::request(const sead::SafeString& path, sead::Heap* heap, sead::FileDevice* device)
{
    setPath(path);
    const char* stringTop = mName.mStringTop;
    mLoadArg.mDevice = device;
    mLoadArg.mPath.mStringTop = stringTop;
    mLoadArg.mInstanceHeap = heap;
    mLoadArg.mLoadDataHeap = heap;
    setRequested();
}

void al::FileLoadEntry::setRequested()
{
    mState = cFileLoadState_Requested;
}

u8** __rt_ctype_table()
{
    return (u8**)&__rt_locale()->mCtype;
}

// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern ExtendedFloat _btod_d2e(u32 high, u32 low) __asm__("func_0010B790");
VALUE_IN_REGS extern ExtendedFloat _btod_ediv(const ExtendedFloat& a, const ExtendedFloat& b, s32 rounding) __asm__("func_0010B7C8");
VALUE_IN_REGS extern ExtendedFloat _btod_emul(const ExtendedFloat& a, const ExtendedFloat& b, s32 rounding) __asm__("func_00289388");
extern FpDigits _fp_digits(char* digits, const DoubleBits* value, s32 wanted, bool isFixed) __asm__("func_00288D54");

// The decimal digits of a number, without its sign. wanted says how many, or with isFixed how many behind the point.
FpDigits _fp_digits(char* digits, const DoubleBits* value, s32 wanted, bool isFixed)
{
    const s32 mostDigits = 17;
    const s32 rounding = 0;                                              // to the nearest: this library knows no other way
    // The same in two halves makes 1 of the lowest digit in a number of 64 bits: emul and ediv round it to an integer then.
    const s32 halfOfInteger = (0x3FFF + 63) / 2;

    u32 low = value->mLow;
    u32 high = value->mHigh;
    s32 binaryExponent = high << 1 >> 21;
    if (binaryExponent == 0) binaryExponent = -1;

    FpDigits result;
    if ((high << 1 | low) == 0) {
        s32 count = 0;
        s32 exponent = -wanted - 1;
        if (!isFixed) {
            for (; count < wanted; ++count) digits[count] = '0';
            count = wanted;
            exponent = 0;
        }
        digits[count] = '\0';
        result.mIsFixed = isFixed;
        result.mExponent = exponent;
        result.mDigitNum = count;
        return result;
    }

    s32 exponent = (binaryExponent - 1023) * 0x4D10 >> 16;               // times log10(2), which may be one too few
    for (;;) {
        s32 shift = isFixed ? -wanted : exponent - wanted + 1;           // the power of 10 of the last digit
        ExtendedFloat power = _btod_etento(shift > 0 ? shift : -shift, rounding);
        ExtendedFloat number = _btod_d2e(high, low);
        number.mExponent -= halfOfInteger;
        if (shift > 0) {
            power.mExponent += halfOfInteger;
            number = _btod_ediv(number, power, rounding);
        } else {
            power.mExponent -= halfOfInteger;
            number = _btod_emul(number, power, rounding);
        }
        u64 rest = (u64)number.mHigh << 32 | number.mLow;
        if ((number.mExponent & 0xFFFF) != 0) rest = 0x7FFFFFFFFFFFFFFF;  // too large for 64 bits

        if (!isFixed) {
            for (s32 i = wanted - 1; i >= 0; --i, rest /= 10) digits[i] = '0' + rest % 10;
            if (rest != 0) {
                ++exponent;
            } else if (digits[0] == '0') {
                --exponent;
            } else {
                result.mDigitNum = wanted;
                result.mExponent = exponent;
                break;
            }
        } else {
            s32 count = 0;
            for (; rest != 0 && count < mostDigits; rest /= 10) digits[count++] = '0' + rest % 10;
            if (rest == 0) {
                for (s32 i = 0, j = count - 1; i < j; ++i, --j) {
                    char digit = digits[j];
                    digits[j] = digits[i];
                    digits[i] = digit;
                }
                result.mDigitNum = count;
                result.mExponent = count - wanted - 1;
                break;
            }
            wanted = mostDigits;                                         // more than there can be: only the first ones
            isFixed = false;
        }
    }
    digits[result.mDigitNum] = '\0';
    result.mIsFixed = isFixed;
    return result;
}

s32 _printf_fp_dec_real(PrintfState* state, s32 conversion, va_list args)
{
    const s32 infinite = 3;
    const s32 notANumber = 7;
    const s32 mostDigits = 17;
    const s32 noExponent = 0x80000000;

    f64 number = va_arg(args, f64);
    const DoubleBits* value = (const DoubleBits*)&number;
    s32 kind = __ARM_fpclassify(value->mLow, value->mHigh);
    s32 sign = '\0';
    if ((value->mHigh & 0x80000000) != 0) {
        sign = '-';
    } else if (state->mFlags & cPrintfFlag_Plus) {
        sign = '+';
    } else if (state->mFlags & cPrintfFlag_Space) {
        sign = ' ';
    }
    if (kind == infinite || kind >= notANumber) {
        _printf_fp_infnan(state, conversion, kind, sign);
        return 2;
    }

    s32 precision = state->mFlags & cPrintfFlag_Precision ? state->mPrecision : 6;
    char digits[32];
    FpDigits found;
    s32 length = 0;                                                      // how many digits are printed
    s32 point = 0;                                                       // how many of them are in front of the point
    s32 first = 0;                                                       // where they start: zeros where digits has none
    s32 exponent = noExponent;
    switch (conversion) {
    case 'e':
        found = _fp_digits(digits, value, precision < mostDigits ? precision + 1 : mostDigits, false);
        length = precision + 1;
        point = 1;
        exponent = found.mExponent;
        break;
    case 'f':
        found = _fp_digits(digits, value, precision, true);
        length = found.mIsFixed ? found.mDigitNum : found.mExponent + precision + 1;
        if (length <= precision) {
            first = length - precision - 1;
            length = precision + 1;
        }
        point = length - precision;
        break;
    case 'g':
        if (precision < 1) precision = 1;
        found = _fp_digits(digits, value, precision > mostDigits ? mostDigits : precision, false);
        length = precision;
        if ((state->mFlags & cPrintfFlag_Alternate) == 0) {
            if (found.mDigitNum < length) length = found.mDigitNum;
            while (length > 1 && digits[length - 1] == '0') --length;
        }
        if (found.mExponent >= precision || found.mExponent < -4) {
            point = 1;
            exponent = found.mExponent;
        } else {
            if (found.mExponent <= 0) {
                first = found.mExponent;
                length -= found.mExponent;
            } else if (length < found.mExponent + 1) {
                length = found.mExponent + 1;
            }
            point = found.mExponent - first + 1;
        }
        break;
    }
    if ((state->mFlags & cPrintfFlag_Alternate) == 0 && point >= length) point = -1;  // nothing behind it

    char buffer[8];
    char* const end = buffer + sizeof(buffer) - 1;
    char* text = end;
    *text = '\0';
    if (exponent != noExponent) {
        char exponentSign = '+';
        if (exponent < 0) {
            exponent = -exponent;
            exponentSign = '-';
        }
        for (s32 least = 2; least > 0 || exponent != 0; --least, exponent /= 10) *--text = '0' + exponent % 10;
        *--text = exponentSign;
        *--text = state->mFlags & cPrintfFlag_UpperCase ? 'E' : 'e';
    }

    state->mWidth -= (sign != '\0') + length + (point >= 0) + (end - text);
    if ((state->mFlags & cPrintfFlag_Zero) == 0) _printf_pre_padding(state);
    if (sign != '\0') {
        state->put(sign);
        ++state->mLetterNum;
    }
    if (state->mFlags & cPrintfFlag_Zero) _printf_pre_padding(state);
    for (; length > 0; --length, ++first) {
        state->put(first >= 0 && first < found.mDigitNum ? digits[first] : '0');
        ++state->mLetterNum;
        if (--point == 0) {
            const s32* numeric = __rt_locale()->mNumeric;                // starts with where the text of the point is
            state->put(((const char*)numeric)[*numeric]);
            ++state->mLetterNum;
        }
    }
    while (text < end) {
        state->put(*text++);
        ++state->mLetterNum;
    }
    _printf_post_padding(state);
    return 2;
}

// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern ExtendedFloat _btod_emul(const ExtendedFloat& a, const ExtendedFloat& b, s32 rounding) __asm__("func_00289388");

// Brings a result to 64 digits. Of the digits behind them, lost holds the first 32 (the lowest is also set if any digit
// after those is). rounding: 0 to the nearest, -1 down, all others up.
static ExtendedFloat round(u32 sign, s32 exponent, u64 mantissa, u32 lost, s32 rounding)
{
    if (exponent < 0) {                                                  // too small: the digits move down until the exponent is 0
        s32 shift = -exponent;
        bool isInexact = lost != 0;
        if (shift > 64) {
            isInexact = isInexact || mantissa != 0;
            lost = 0;
        } else if (shift == 64) {
            isInexact = isInexact || (u32)mantissa != 0;
            lost = mantissa >> 32;
        } else {
            isInexact = isInexact || (shift > 32 && (u32)mantissa << (64 - shift) != 0);
            lost = shift > 32 ? mantissa >> (shift - 32) : (u32)mantissa << (32 - shift);
        }
        mantissa = shift < 64 ? mantissa >> shift : 0;
        lost |= isInexact;
        exponent = 0;
    }

    bool isRoundedUp = rounding != -1;
    if (rounding == 0) isRoundedUp = lost > 0x80000000 || (lost == 0x80000000 && (mantissa & 1) != 0);
    if (lost != 0 && isRoundedUp) {
        ++mantissa;
        if (mantissa == 0) {
            mantissa = 0x8000000000000000;
            ++exponent;
        }
    }
    ExtendedFloat result = { exponent | sign, (u32)(mantissa >> 32), (u32)mantissa };
    return result;
}

VALUE_IN_REGS ExtendedFloat _btod_emul(const ExtendedFloat& a, const ExtendedFloat& b, s32 rounding)
{
    if (((a.mExponent | b.mExponent) & 0x40000000) != 0) return a;

    // The product has 128 digits.
    u64 lowLow = (u64)a.mLow * b.mLow;
    u64 lowHigh = (u64)a.mLow * b.mHigh;
    u64 highLow = (u64)a.mHigh * b.mLow;
    u64 highHigh = (u64)a.mHigh * b.mHigh;
    u64 middle = (lowLow >> 32) + (u32)lowHigh + (u32)highLow;
    u64 mantissa = highHigh + (lowHigh >> 32) + (highLow >> 32) + (middle >> 32);
    u32 lost = (u32)middle | ((u32)lowLow != 0);

    s32 exponent = (a.mExponent & 0xFFFFFF) + (b.mExponent & 0xFFFFFF) - 0x3FFE;
    if ((mantissa >> 63) == 0) {
        mantissa = mantissa << 1 | lost >> 31;
        lost <<= 1;
        --exponent;
    }
    return round((a.mExponent ^ b.mExponent) & 0x80000000, exponent, mantissa, lost, rounding);
}

s32 _printf_wcs_common(PrintfState* state, const char16* text, s32 length)
{
    if (state->mIsWide == 0) {
        _printf_wstr(state, text, length);
    } else {
        _printf_wide_string(state, text, length);
    }
    return 1;
}

s32 _printf_wchar(PrintfState* state, s32 conversion, void* args)
{
    field<u16>(state, 0x24) = field<s32>(args, 0x0);
    field<u16>(state, 0x26) = 0;
    return _printf_wcs_common(state, (const char16*)state->mBuffer, 1);
}

s32 _printf_wstring(PrintfState* state, s32 conversion, void* args)
{
    return _printf_wcs_common(state, (const char16*)field<s32>(args, 0x0), -1);
}

s32 _printf_cs_common(PrintfState* state, const char* text, s32 length)
{
    s32 isWide = state->mIsWide;
    if (isWide == 0) {
        _printf_str(state, text, length);
    } else {
        _printf_mbs_to_wide(state, text, length);
    }
    return 1;
}

s32 _printf_char(PrintfState* state, s32 conversion, void* args)
{
    state->mBuffer[0] = field<s32>(args, 0x0);
    state->mBuffer[1] = 0;
    return _printf_cs_common(state, &state->mBuffer[0], 1);
}

s32 _printf_string(PrintfState* state, s32 conversion, void* args)
{
    return _printf_cs_common(state, (const char*)field<s32>(args, 0x0), -1);
}

void __aeabi_ldiv0()
{
    __rt_div0();
}

// Dividing by zero does nothing.
void __rt_div0()
{

}

nn::gxlow::InterruptReceiver* nn::gxlow::InterruptReceiver::getInstance()
{
    return &sInterruptReceiver;
}

s32 nn::gxlow::CommandQueue::push(nn::gxlow::Command* command)
{
    s32 address = mAddress;
    if (address == 0) return (s32)(s32)0xD8A02BF8;
    if (field<u8>(address, 0x1) >= 0xF) return (s32)(s32)0xD8A02A02;
    s32 header = ldrex(address);
    s32 requestNum = (u32)(header << 16) >> 0x18;
    s32 slot = (u8)header + requestNum;
    s32 v4 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x88888889 * (u32)slot)) >> 32) >> 3;
    s32 destination = mAddress + (slot + (v4 - (v4 << 4))) * 32 + 32;
    copy<5>((void*)destination, command);
    copy<3>((void*)(destination + 0x14), &command->mArgs[4]);
    set_cp15<7, 10, 0, 4>(0);
    s32 newHeader = (requestNum + 1) * 0x100 & 0xFF00 | header & ~0xFF00;
    for (;;) {
        s32 isStoreFailed = strex(newHeader, mAddress);
        if (isStoreFailed == 0) break;
        s32 currentHeader = ldrex(mAddress);
        newHeader = currentHeader & ~0xFF00 | ((s32)((u32)(currentHeader << 16) >> 0x18) + 1) * 0x100 & 0xFF00;
    }
    if ((s32)((u32)(newHeader << 16) >> 0x18) == 1) nn::gxlow::ipcTriggerCmdReqQueue(nn::gxlow::getSession());
    return 0;
}

// Days since the beginning of 2000.
s32 nn::fnd::convertDateToDays(s32 year, s32 month, s32 day)
{
    s32 monthOffset;
    s32 yearOffset = year - 0x7D0;
    if (month > 2) {
        monthOffset = month - 3;
    } else {
        monthOffset = month + 9;
        yearOffset--;
    }
    s32 isLeapYear = 1;
    if (yearOffset < 0) {
        s32 v4 = (s32)(((s64)0x51EB851F * yearOffset) >> 32);
        if (yearOffset + (((v4 >> 7) - (v4 >> 0x1F)) * (-0x19) << 4) != 0) {
            s32 v5 = (s32)(((s64)0x51EB851F * yearOffset) >> 32);
            s32 v6 = ((v5 >> 5) - (v5 >> 0x1F)) * (-0x19);
            isLeapYear = yearOffset + (v6 << 2);
            if (yearOffset + (v6 << 2) == 0) goto L1E;
            if ((yearOffset & 3) != 0) {
                isLeapYear = 0;
                goto L1E;
            }
        }
        isLeapYear = 1;
    }
L1E:;
    s32 v7 = (s32)(((s64)0x51EB851F * yearOffset) >> 32);
    s32 v8 = monthOffset * 0x11;
    s32 v9 = ((v7 >> 5) - (v7 >> 0x1F)) * 0x23AB1;
    s32 v10 = (s32)(((s64)0x51EB851F * yearOffset) >> 32);
    s32 v11 = (yearOffset + (((v10 >> 5) - (v10 >> 0x1F)) * (-0x19) << 2)) * 0x5B5;
    s32 v12 = (s32)(((s64)0x66666667 * (v8 * 9 + 2)) >> 32);
    return (s32)(((s32)(v9 + ((u32)(v9 >> 0x1F) >> 0x1E)) >> 2) + ((s32)(v11 + ((u32)(v11 >> 0x1F) >> 0x1E)) >> 2) + ((v12 >> 1) - (v12 >> 0x1F)) + day + isLeapYear) + 0x3A;
}

u32 __aeabi_uidivmod(u32 dividend, u32 divisor)
{
    if (dividend >> 2 < divisor) return func_0028880C(dividend, divisor, 0, (dividend >> 2) - divisor);
    if (dividend >> 5 < divisor) return func_002887E8(dividend, divisor, 0, (dividend >> 5) - divisor);
    if (dividend >> 8 < divisor) return func_002887C4(dividend, divisor, 0, (dividend >> 8) - divisor);
    if (dividend >> 0xC < divisor) return func_00288790(dividend, divisor, 0, (dividend >> 0xC) - divisor);
    s32 v5 = (dividend >> 16) - divisor;
    if (dividend >> 16 < divisor) return func_00288760(dividend, divisor, 0, v5);
    return func_00288738(dividend, divisor, 0, v5);
}

void al::FileLoadEntry::clear()
{
    *((char*)mName.mStringTop) = 0;
    mState = cFileLoadState_None;
    mMessageQueue.pop(1);
}

s32 sead::MessageQueue::pop(s32 blockType)
{
    s32 message;
    if (blockType == 0) return mMessageQueueInner.dequeue();
    s32 result = mMessageQueueInner.tryDequeue(&message);
    if (result != 0) result = message;
    return result;
}

s32 _printf_hex_common(PrintfState* state, s32 conversion, u32 valueLow, u32 valueHigh)
{
    s32 rest = state->mFlags & 0x800;
    s32 hasLetters = 0;
    const char* digitLetters = rest != 0 ? "0123456789ABCDEF@0X" : "0123456789abcdef@0x";
    s32 digitNum = 0;
    for (;;) {
        hasLetters = (hasLetters != 0);
        rest = valueLow | valueHigh;
        if (rest == 0) break;
        char letter = digitLetters[(valueLow & 0xF)];
        valueLow = valueLow >> 4 | valueHigh << 0x1C;
        valueHigh >>= 4;
        state->mBuffer[digitNum] = letter;
        digitNum++;
    }
    s32 prefixLength = 0;
    if ((s32)(state->mFlags & 8) != 0) {
        if (conversion == 0x70) {
            digitLetters = &digitLetters[16];
            prefixLength = 1;
        } else if (digitNum != 0) {
            digitLetters = &digitLetters[17];
            prefixLength = 2;
        }
    }
    return _printf_int_common(state, digitNum, digitLetters, prefixLength);
}

s32 _printf_int_hex(PrintfState* state, s32 conversion, void* args)
{
    return _printf_hex_common(state, conversion, _printf_truncate_unsigned(field<s32>(args, 0x0), state), 0);
}

s32 _printf_longlong_hex(PrintfState* state, s32 conversion, void* args)
{
    s32 argument = (s32)((u8*)args + 0x7) & ~7;
    return _printf_hex_common(state, conversion, field<s32>(argument, 0x0), field<s32>(argument, 0x4));
}

s32 _printf_p(PrintfState* state, s32 conversion, void* args)
{
    s32 address = field<s32>(args, 0x0);
    state->mFlags |= 32;
    state->mPrecision = 8;
    return _printf_hex_common(state, conversion, address, 0);
}

s32 _printf_oct_common(PrintfState* state, s32 conversion, u32 valueLow, u32 valueHigh)
{
    s32 t_2;
    s32 digitNum = 0;
    for (;;) {
        t_2 = (t_2 != 0);
        s32 rest = valueLow | valueHigh;
        if (rest == 0) break;
        s32 letter = (s32)(valueLow & 7) + 0x30;
        valueLow = valueLow >> 3 | valueHigh << 0x1D;
        state->mBuffer[digitNum] = letter;
        digitNum++;
        valueHigh >>= 3;
    }
    s32 prefixLength = 0;
    u32 flags = state->mFlags;
    const char* prefix = "";
    s32 v3 = (t_2 != 0);
    if ((s32)(flags & 8) != 0 && (s32)(flags & 32 | digitNum) != 0) {
        prefixLength = 1;
        prefix = "0";
        state->mPrecision--;
    }
    return _printf_int_common(state, digitNum, prefix, prefixLength);
}

s32 _printf_int_oct(PrintfState* state, s32 conversion, void* args)
{
    return _printf_oct_common(state, 0, _printf_truncate_unsigned(field<s32>(args, 0x0), state), 0);
}

s32 _printf_longlong_oct(PrintfState* state, s32 conversion, void* args)
{
    s32 argument = (s32)((u8*)args + 0x7) & ~7;
    return _printf_oct_common(state, argument, field<s32>(argument, 0x0), field<s32>(argument, 0x4));
}

// The remainder comes back in a register that the declaration can't show.
u64 _ll_udiv10(u32 valueLow, u32 valueHigh)
{
    return (u64)join(valueLow, valueHigh) / 10;
}

// The buffer holds the digits from the last to the first.
s32 _printf_int_common(PrintfState* state, s32 count, const char* prefix, s32 prefixLength)
{
    s32 minimum = 1;
    if (state->mFlags & cPrintfFlag_Precision) {
        minimum = state->mPrecision;
        state->mFlags &= ~cPrintfFlag_Zero;
    }
    s32 zeros = minimum > count ? minimum - count : 0;
    state->mWidth -= zeros + count + prefixLength;

    if ((state->mFlags & cPrintfFlag_Zero) == 0) _printf_pre_padding(state);
    for (s32 i = 0; i < prefixLength; ++i) {
        state->put(prefix[i]);
        ++state->mLetterNum;
    }
    if (state->mFlags & cPrintfFlag_Zero) _printf_pre_padding(state);    // zeros go between the sign and the number
    while (zeros-- > 0) {
        state->put('0');
        ++state->mLetterNum;
    }
    while (count-- > 0) {
        state->put(state->mBuffer[count]);
        ++state->mLetterNum;
    }
    _printf_post_padding(state);
    return state->mFlags & cPrintfFlag_LongLong ? 2 : 1;                 // how many words of the arguments are used up
}

s32 _printf_truncate_signed(s32 value, PrintfState* state)
{
    u32 flags = state->mFlags;
    if ((s32)(flags & 0x400) != 0) return (s8)value;
    if ((s32)(flags & 0x100) != 0) value = (s16)value;
    return value;
}

u32 _printf_truncate_unsigned(u32 value, PrintfState* state)
{
    u32 flags = state->mFlags;
    if ((s32)(flags & 0x400) != 0) return (u8)value;
    if ((s32)(flags & 0x100) != 0) value = (u16)value;
    return value;
}

void _printf_pre_padding(PrintfState* state)
{
    char padding = state->mFlags & cPrintfFlag_Zero ? '0' : ' ';
    if (state->mFlags & cPrintfFlag_Left) return;
    for (s32 left = state->mWidth; left > 0; --left) {
        state->put(padding);
        ++state->mLetterNum;
    }
}

void _printf_post_padding(PrintfState* state)
{
    if ((state->mFlags & cPrintfFlag_Left) == 0) return;
    for (s32 left = state->mWidth; left > 0; --left) {
        state->put(' ');
        ++state->mLetterNum;
    }
}
