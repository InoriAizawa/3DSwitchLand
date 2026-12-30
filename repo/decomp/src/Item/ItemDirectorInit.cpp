#include "Item/ItemDirectorInit.hpp"

#include "Item/AssistItemPool.hpp"
#include "Item/BoomerangFlowerPool.hpp"
#include "Item/CoinCollectPool.hpp"
#include "Item/CountUpTimerPool.hpp"
#include "Item/KickKouraPool.hpp"
#include "Item/KinokoSuperFastPool.hpp"
#include "Item/KinokoSuperPool.hpp"
#include "Item/PatapataWingPool.hpp"
#include "Item/PoisonFastPool.hpp"
#include "Item/PoisonPool.hpp"
#include "Item/SuperLeafPool.hpp"
#include "Item/SuperLeafSpecialPool.hpp"
#include "Item/SuperStarPool.hpp"
#include "Library/Sead/SafeString.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

ItemDirector::ItemDirector(bool isLeafSpecial, bool isOneUpDouble, s32 createNum)
{
    mIsLeafSpecial = isLeafSpecial;
    mCreateNum = createNum;
    mIsOneUpDouble = isOneUpDouble;
    mIsValidPopCoin = true;
    s32 oneUpCreateNum = 6;
    mOneUpCreateNum = oneUpCreateNum;
    mPopCoinPool = NULL;
    if (isOneUpDouble) oneUpCreateNum = 0xA;
    mCountUpCoinPool = NULL;
    mFireFlowerPool = NULL;
    mOneUpPool = NULL;
    mOneUpFastPool = NULL;
    mPoisonPool = NULL;
    mPoisonFastPool = NULL;
    mKinokoSuperPool = NULL;
    mKinokoSuperFastPool = NULL;
    mBoomerangFlowerPool = NULL;
    mPatapataWingPool = NULL;
    mAssistItemPool = NULL;
    mSuperLeafPool = NULL;
    mSuperLeafSpecialPool = NULL;
    mSuperStarPool = NULL;
    mCountUpTimerPool = NULL;
    mCoinCollectPool = NULL;
    mKickKouraPool = NULL;
    mCoinCharger = NULL;
    if (isOneUpDouble) mOneUpCreateNum = oneUpCreateNum;
    void* popCoinPool = operator new(0xA7C);
    if (popCoinPool) {
        field<s32>(popCoinPool, 0x0) = 0;
        field<s32>(popCoinPool, 0x4) = 0;
        void* newPopCoinPool = popCoinPool;
        field<s32>(popCoinPool, 0x8) = 0;
        ((sead::PtrArrayImpl*)popCoinPool)->setBuffer(0x14, (u8*)popCoinPool + 0xC);
        field<s32>(newPopCoinPool, 0x5C) = 0;
        field<s32>(newPopCoinPool, 0x60) = 0;
        field<s32>(newPopCoinPool, 0x64) = 0;
        field<s32>(newPopCoinPool, 0x68) = 0;
        field<s32>(newPopCoinPool, 0x6C) = 0;
        if ((s32)((u8*)newPopCoinPool + 0x70) != 0) {
            ((sead::FreeList*)((u8*)newPopCoinPool + 0x68))->setWork((u8*)newPopCoinPool + 0x70, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)newPopCoinPool + 0x5C))->setBuffer(128, (u8*)newPopCoinPool + 0x870);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)newPopCoinPool + 0xA70), "\203\122\203\103\203\223" /* コイン */);
        popCoinPool = newPopCoinPool;
        field<s32>(popCoinPool, 0xA78) = 0;
    }
    mPopCoinPool = (CoinPopUpPool*)popCoinPool;
    void* countUpCoinPool = operator new(0xA50);
    if (countUpCoinPool) {
        field<s32>(countUpCoinPool, 0x0) = 0;
        field<s32>(countUpCoinPool, 0x4) = 0;
        void* newCountUpCoinPool = countUpCoinPool;
        field<s32>(countUpCoinPool, 0x8) = 0;
        ((sead::PtrArrayImpl*)countUpCoinPool)->setBuffer(9, (u8*)countUpCoinPool + 0xC);
        field<s32>(newCountUpCoinPool, 0x30) = 0;
        field<s32>(newCountUpCoinPool, 0x34) = 0;
        field<s32>(newCountUpCoinPool, 0x38) = 0;
        field<s32>(newCountUpCoinPool, 0x3C) = 0;
        field<s32>(newCountUpCoinPool, 0x40) = 0;
        if ((s32)((u8*)newCountUpCoinPool + 0x44) != 0) {
            ((sead::FreeList*)((u8*)newCountUpCoinPool + 0x3C))->setWork((u8*)newCountUpCoinPool + 0x44, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)newCountUpCoinPool + 0x30))->setBuffer(128, (u8*)newCountUpCoinPool + 0x844);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)newCountUpCoinPool + 0xA44), "\203\112\203\105\203\223\203\147\203\101\203\142\203\166\227\160\203\122\203\103\203\223" /* カウントアップ用コイン */);
        countUpCoinPool = newCountUpCoinPool;
        field<s32>(countUpCoinPool, 0xA4C) = 0;
    }
    mCountUpCoinPool = (CountUpCoinPool*)countUpCoinPool;
    void* fireFlowerPool = operator new(0xA3C);
    if (fireFlowerPool) {
        field<s32>(fireFlowerPool, 0x0) = 0;
        field<s32>(fireFlowerPool, 0x4) = 0;
        void* newFireFlowerPool = fireFlowerPool;
        field<s32>(fireFlowerPool, 0x8) = 0;
        ((sead::PtrArrayImpl*)fireFlowerPool)->setBuffer(4, (u8*)fireFlowerPool + 0xC);
        field<s32>(newFireFlowerPool, 0x1C) = 0;
        field<s32>(newFireFlowerPool, 0x20) = 0;
        field<s32>(newFireFlowerPool, 0x24) = 0;
        field<s32>(newFireFlowerPool, 0x28) = 0;
        field<s32>(newFireFlowerPool, 0x2C) = 0;
        if ((s32)((u8*)newFireFlowerPool + 0x30) != 0) {
            ((sead::FreeList*)((u8*)newFireFlowerPool + 0x28))->setWork((u8*)newFireFlowerPool + 0x30, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)newFireFlowerPool + 0x1C))->setBuffer(128, (u8*)newFireFlowerPool + 0x830);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)newFireFlowerPool + 0xA30), "\203\164\203\100\203\103\203\101\203\164\203\211\203\217\201\133" /* ファイアフラワー */);
        fireFlowerPool = newFireFlowerPool;
        field<s32>(fireFlowerPool, 0xA38) = 0;
    }
    mFireFlowerPool = (FireFlowerPool*)fireFlowerPool;
    void* oneUpPool = operator new(0xA54);
    if (oneUpPool) {
        field<s32>(oneUpPool, 0x0) = 0;
        field<s32>(oneUpPool, 0x4) = 0;
        void* newOneUpPool = oneUpPool;
        field<s32>(oneUpPool, 0x8) = 0;
        ((sead::PtrArrayImpl*)oneUpPool)->setBuffer(0xA, (u8*)oneUpPool + 0xC);
        field<s32>(newOneUpPool, 0x34) = 0;
        field<s32>(newOneUpPool, 0x38) = 0;
        field<s32>(newOneUpPool, 0x3C) = 0;
        field<s32>(newOneUpPool, 0x40) = 0;
        field<s32>(newOneUpPool, 0x44) = 0;
        if ((s32)((u8*)newOneUpPool + 0x48) != 0) {
            ((sead::FreeList*)((u8*)newOneUpPool + 0x40))->setWork((u8*)newOneUpPool + 0x48, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)newOneUpPool + 0x34))->setBuffer(128, (u8*)newOneUpPool + 0x848);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)newOneUpPool + 0xA48), "1UP\203\114\203\155\203\122" /* 1UPキノコ */);
        oneUpPool = newOneUpPool;
        field<s32>(oneUpPool, 0xA50) = 0;
    }
    mOneUpPool = (OneUpPool*)oneUpPool;
    void* oneUpFastPool = operator new(0xA34);
    if (oneUpFastPool) {
        void* newOneUpFastPool = oneUpFastPool;
        field<s32>(newOneUpFastPool, 0x0) = 0;
        field<s32>(newOneUpFastPool, 0x4) = 0;
        field<s32>(newOneUpFastPool, 0x8) = 0;
        ((sead::PtrArrayImpl*)newOneUpFastPool)->setBuffer(2, (u8*)newOneUpFastPool + 0xC);
        field<s32>(newOneUpFastPool, 0x14) = 0;
        field<s32>(newOneUpFastPool, 0x18) = 0;
        field<s32>(newOneUpFastPool, 0x1C) = 0;
        field<s32>(newOneUpFastPool, 0x20) = 0;
        field<s32>(newOneUpFastPool, 0x24) = 0;
        if ((s32)((u8*)newOneUpFastPool + 0x28) != 0) {
            ((sead::FreeList*)((u8*)newOneUpFastPool + 0x20))->setWork((u8*)newOneUpFastPool + 0x28, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)newOneUpFastPool + 0x14))->setBuffer(128, (u8*)newOneUpFastPool + 0x828);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)newOneUpFastPool + 0xA28), "\215\202\221\2541UP\203\114\203\155\203\122" /* 高速1UPキノコ */);
        oneUpFastPool = newOneUpFastPool;
        field<s32>(oneUpFastPool, 0xA30) = 0;
    }
    mOneUpFastPool = (OneUpFastPool*)oneUpFastPool;
    void* poisonPool = operator new(0xA3C);
    if (poisonPool) {
        void* p12 = poisonPool;
        field<s32>(p12, 0x0) = 0;
        field<s32>(p12, 0x4) = 0;
        field<s32>(p12, 0x8) = 0;
        ((sead::PtrArrayImpl*)p12)->setBuffer(4, (u8*)p12 + 0xC);
        field<s32>(p12, 0x1C) = 0;
        field<s32>(p12, 0x20) = 0;
        field<s32>(p12, 0x24) = 0;
        field<s32>(p12, 0x28) = 0;
        field<s32>(p12, 0x2C) = 0;
        if ((s32)((u8*)p12 + 0x30) != 0) {
            ((sead::FreeList*)((u8*)p12 + 0x28))->setWork((u8*)p12 + 0x30, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)p12 + 0x1C))->setBuffer(128, (u8*)p12 + 0x830);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)p12 + 0xA30), "\223\305\203\114\203\155\203\122" /* 毒キノコ */);
        poisonPool = p12;
        field<s32>(poisonPool, 0xA38) = 0;
    }
    mPoisonPool = (PoisonPool*)poisonPool;
    void* p13 = operator new(0xA34);
    if (p13) {
        void* p14 = p13;
        field<s32>(p14, 0x0) = 0;
        field<s32>(p14, 0x4) = 0;
        field<s32>(p14, 0x8) = 0;
        ((sead::PtrArrayImpl*)p14)->setBuffer(2, (u8*)p14 + 0xC);
        field<s32>(p14, 0x14) = 0;
        field<s32>(p14, 0x18) = 0;
        field<s32>(p14, 0x1C) = 0;
        field<s32>(p14, 0x20) = 0;
        field<s32>(p14, 0x24) = 0;
        if ((s32)((u8*)p14 + 0x28) != 0) {
            ((sead::FreeList*)((u8*)p14 + 0x20))->setWork((u8*)p14 + 0x28, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)p14 + 0x14))->setBuffer(128, (u8*)p14 + 0x828);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)p14 + 0xA28), "\215\202\221\254\223\305\203\114\203\155\203\122" /* 高速毒キノコ */);
        p13 = p14;
        field<s32>(p13, 0xA30) = 0;
    }
    mPoisonFastPool = (PoisonFastPool*)p13;
    void* p15 = operator new(0xA3C);
    if (p15) {
        void* p16 = p15;
        field<s32>(p16, 0x0) = 0;
        field<s32>(p16, 0x4) = 0;
        field<s32>(p16, 0x8) = 0;
        ((sead::PtrArrayImpl*)p16)->setBuffer(4, (u8*)p16 + 0xC);
        field<s32>(p16, 0x1C) = 0;
        field<s32>(p16, 0x20) = 0;
        field<s32>(p16, 0x24) = 0;
        field<s32>(p16, 0x28) = 0;
        field<s32>(p16, 0x2C) = 0;
        if ((s32)((u8*)p16 + 0x30) != 0) {
            ((sead::FreeList*)((u8*)p16 + 0x28))->setWork((u8*)p16 + 0x30, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)p16 + 0x1C))->setBuffer(128, (u8*)p16 + 0x830);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)p16 + 0xA30), "\203\130\201\133\203\160\201\133\203\114\203\155\203\122" /* スーパーキノコ */);
        p15 = p16;
        field<s32>(p15, 0xA38) = 0;
    }
    mKinokoSuperPool = (KinokoSuperPool*)p15;
    void* p17 = operator new(0xA34);
    if (p17) {
        field<s32>(p17, 0x0) = 0;
        field<s32>(p17, 0x4) = 0;
        void* p18 = p17;
        field<s32>(p17, 0x8) = 0;
        ((sead::PtrArrayImpl*)p17)->setBuffer(2, (u8*)p17 + 0xC);
        field<s32>(p18, 0x14) = 0;
        field<s32>(p18, 0x18) = 0;
        field<s32>(p18, 0x1C) = 0;
        field<s32>(p18, 0x20) = 0;
        field<s32>(p18, 0x24) = 0;
        if ((s32)((u8*)p18 + 0x28) != 0) {
            ((sead::FreeList*)((u8*)p18 + 0x20))->setWork((u8*)p18 + 0x28, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)p18 + 0x14))->setBuffer(128, (u8*)p18 + 0x828);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)p18 + 0xA28), "\215\202\221\254\203\130\201\133\203\160\201\133\203\114\203\155\203\122" /* 高速スーパーキノコ */);
        p17 = p18;
        field<s32>(p17, 0xA30) = 0;
    }
    mKinokoSuperFastPool = (KinokoSuperFastPool*)p17;
    void* p19 = operator new(0xA3C);
    if (p19) {
        field<s32>(p19, 0x0) = 0;
        field<s32>(p19, 0x4) = 0;
        void* p20 = p19;
        field<s32>(p19, 0x8) = 0;
        ((sead::PtrArrayImpl*)p19)->setBuffer(4, (u8*)p19 + 0xC);
        field<s32>(p20, 0x1C) = 0;
        field<s32>(p20, 0x20) = 0;
        field<s32>(p20, 0x24) = 0;
        field<s32>(p20, 0x28) = 0;
        field<s32>(p20, 0x2C) = 0;
        if ((s32)((u8*)p20 + 0x30) != 0) {
            ((sead::FreeList*)((u8*)p20 + 0x28))->setWork((u8*)p20 + 0x30, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)p20 + 0x1C))->setBuffer(128, (u8*)p20 + 0x830);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)p20 + 0xA30), "\203\165\201\133\203\201\203\211\203\223\203\164\203\211\203\217\201\133" /* ブーメランフラワー */);
        p19 = p20;
        field<s32>(p19, 0xA38) = 0;
    }
    mBoomerangFlowerPool = (BoomerangFlowerPool*)p19;
    void* p21 = operator new(0xA30);
    if (p21) {
        field<s32>(p21, 0x0) = 0;
        field<s32>(p21, 0x4) = 0;
        void* p22 = p21;
        field<s32>(p21, 0x8) = 0;
        ((sead::PtrArrayImpl*)p21)->setBuffer(1, (u8*)p21 + 0xC);
        field<s32>(p22, 0x10) = 0;
        field<s32>(p22, 0x14) = 0;
        field<s32>(p22, 0x18) = 0;
        field<s32>(p22, 0x1C) = 0;
        field<s32>(p22, 0x20) = 0;
        if ((s32)((u8*)p22 + 0x24) != 0) {
            ((sead::FreeList*)((u8*)p22 + 0x1C))->setWork((u8*)p22 + 0x24, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)p22 + 0x10))->setBuffer(128, (u8*)p22 + 0x824);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)p22 + 0xA24), "\203\160\203\136\203\160\203\136\202\314\211\110" /* パタパタの羽 */);
        p21 = p22;
        field<s32>(p21, 0xA2C) = 0;
    }
    mPatapataWingPool = (PatapataWingPool*)p21;
    void* p23 = operator new(0xA30);
    if (p23) {
        field<s32>(p23, 0x0) = 0;
        field<s32>(p23, 0x4) = 0;
        void* p24 = p23;
        field<s32>(p23, 0x8) = 0;
        ((sead::PtrArrayImpl*)p23)->setBuffer(1, (u8*)p23 + 0xC);
        field<s32>(p24, 0x10) = 0;
        field<s32>(p24, 0x14) = 0;
        field<s32>(p24, 0x18) = 0;
        field<s32>(p24, 0x1C) = 0;
        field<s32>(p24, 0x20) = 0;
        if ((s32)((u8*)p24 + 0x24) != 0) {
            ((sead::FreeList*)((u8*)p24 + 0x1C))->setWork((u8*)p24 + 0x24, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)p24 + 0x10))->setBuffer(128, (u8*)p24 + 0x824);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)p24 + 0xA24), "\203\101\203\126\203\130\203\147\203\101\203\103\203\145\203\200" /* アシストアイテム */);
        p23 = p24;
        field<s32>(p23, 0xA2C) = 0;
    }
    mAssistItemPool = (AssistItemPool*)p23;
    void* p25 = operator new(0xA3C);
    if (p25) {
        field<s32>(p25, 0x0) = 0;
        field<s32>(p25, 0x4) = 0;
        void* p26 = p25;
        field<s32>(p25, 0x8) = 0;
        ((sead::PtrArrayImpl*)p25)->setBuffer(4, (u8*)p25 + 0xC);
        field<s32>(p26, 0x1C) = 0;
        field<s32>(p26, 0x20) = 0;
        field<s32>(p26, 0x24) = 0;
        field<s32>(p26, 0x28) = 0;
        field<s32>(p26, 0x2C) = 0;
        if ((s32)((u8*)p26 + 0x30) != 0) {
            ((sead::FreeList*)((u8*)p26 + 0x28))->setWork((u8*)p26 + 0x30, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)p26 + 0x1C))->setBuffer(128, (u8*)p26 + 0x830);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)p26 + 0xA30), "\203\130\201\133\203\160\201\133\202\261\202\314\202\315" /* スーパーこのは */);
        p25 = p26;
        field<s32>(p25, 0xA38) = 0;
    }
    mSuperLeafPool = (SuperLeafPool*)p25;
    void* p27 = operator new(0xA3C);
    if (p27) {
        field<s32>(p27, 0x0) = 0;
        field<s32>(p27, 0x4) = 0;
        void* p28 = p27;
        field<s32>(p27, 0x8) = 0;
        ((sead::PtrArrayImpl*)p27)->setBuffer(4, (u8*)p27 + 0xC);
        field<s32>(p28, 0x1C) = 0;
        field<s32>(p28, 0x20) = 0;
        field<s32>(p28, 0x24) = 0;
        field<s32>(p28, 0x28) = 0;
        field<s32>(p28, 0x2C) = 0;
        if ((s32)((u8*)p28 + 0x30) != 0) {
            ((sead::FreeList*)((u8*)p28 + 0x28))->setWork((u8*)p28 + 0x30, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)p28 + 0x1C))->setBuffer(128, (u8*)p28 + 0x830);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)p28 + 0xA30), "\203\130\201\133\203\160\201\133\202\261\202\314\202\315\203\130\203\171\203\126\203\203\203\213" /* スーパーこのはスペシャル */);
        p27 = p28;
        field<s32>(p27, 0xA38) = 0;
    }
    mSuperLeafSpecialPool = (SuperLeafSpecialPool*)p27;
    void* p29 = operator new(0xA3C);
    if (p29) {
        field<s32>(p29, 0x0) = 0;
        field<s32>(p29, 0x4) = 0;
        void* p30 = p29;
        field<s32>(p29, 0x8) = 0;
        ((sead::PtrArrayImpl*)p29)->setBuffer(4, (u8*)p29 + 0xC);
        field<s32>(p30, 0x1C) = 0;
        field<s32>(p30, 0x20) = 0;
        field<s32>(p30, 0x24) = 0;
        field<s32>(p30, 0x28) = 0;
        field<s32>(p30, 0x2C) = 0;
        if ((s32)((u8*)p30 + 0x30) != 0) {
            ((sead::FreeList*)((u8*)p30 + 0x28))->setWork((u8*)p30 + 0x30, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)p30 + 0x1C))->setBuffer(128, (u8*)p30 + 0x830);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)p30 + 0xA30), "\203\130\201\133\203\160\201\133\203\130\203\136\201\133" /* スーパースター */);
        p29 = p30;
        field<s32>(p29, 0xA38) = 0;
    }
    mSuperStarPool = (SuperStarPool*)p29;
    void* p31 = operator new(0xA34);
    if (p31) {
        field<s32>(p31, 0x0) = 0;
        field<s32>(p31, 0x4) = 0;
        void* p32 = p31;
        field<s32>(p31, 0x8) = 0;
        ((sead::PtrArrayImpl*)p31)->setBuffer(2, (u8*)p31 + 0xC);
        field<s32>(p32, 0x14) = 0;
        field<s32>(p32, 0x18) = 0;
        field<s32>(p32, 0x1C) = 0;
        field<s32>(p32, 0x20) = 0;
        field<s32>(p32, 0x24) = 0;
        if ((s32)((u8*)p32 + 0x28) != 0) {
            ((sead::FreeList*)((u8*)p32 + 0x20))->setWork((u8*)p32 + 0x28, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)p32 + 0x14))->setBuffer(128, (u8*)p32 + 0x828);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)p32 + 0xA28), "\203\112\203\105\203\223\203\147\203\101\203\142\203\166\216\236\214\166" /* カウントアップ時計 */);
        p31 = p32;
        field<s32>(p31, 0xA30) = 0;
    }
    mCountUpTimerPool = (CountUpTimerPool*)p31;
    void* p33 = operator new(0xA38);
    if (p33) {
        field<s32>(p33, 0x0) = 0;
        field<s32>(p33, 0x4) = 0;
        void* p34 = p33;
        field<s32>(p33, 0x8) = 0;
        ((sead::PtrArrayImpl*)p33)->setBuffer(3, (u8*)p33 + 0xC);
        field<s32>(p34, 0x18) = 0;
        field<s32>(p34, 0x1C) = 0;
        field<s32>(p34, 0x20) = 0;
        field<s32>(p34, 0x24) = 0;
        field<s32>(p34, 0x28) = 0;
        if ((s32)((u8*)p34 + 0x2C) != 0) {
            ((sead::FreeList*)((u8*)p34 + 0x24))->setWork((u8*)p34 + 0x2C, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)p34 + 0x18))->setBuffer(128, (u8*)p34 + 0x82C);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)p34 + 0xA2C), "\203\122\203\214\203\116\203\147\203\122\203\103\203\223" /* コレクトコイン */);
        p33 = p34;
        field<s32>(p33, 0xA34) = 0;
    }
    mCoinCollectPool = (CoinCollectPool*)p33;
    void* p35 = operator new(0xA38);
    if (p35) {
        field<s32>(p35, 0x0) = 0;
        field<s32>(p35, 0x4) = 0;
        void* p36 = p35;
        field<s32>(p35, 0x8) = 0;
        ((sead::PtrArrayImpl*)p35)->setBuffer(3, (u8*)p35 + 0xC);
        field<s32>(p36, 0x18) = 0;
        field<s32>(p36, 0x1C) = 0;
        field<s32>(p36, 0x20) = 0;
        field<s32>(p36, 0x24) = 0;
        field<s32>(p36, 0x28) = 0;
        if ((s32)((u8*)p36 + 0x2C) != 0) {
            ((sead::FreeList*)((u8*)p36 + 0x24))->setWork((u8*)p36 + 0x2C, 16, 128);
            ((sead::PtrArrayImpl*)((u8*)p36 + 0x18))->setBuffer(128, (u8*)p36 + 0x82C);
        }
        sead::constructSafeString((sead::SafeString*)((u8*)p36 + 0xA2C), "\203\114\203\142\203\116\215\142\227\205" /* キック甲羅 */);
        p35 = p36;
        field<s32>(p35, 0xA34) = 0;
    }
    mKickKouraPool = (KickKouraPool*)p35;
}

void sead::FreeList::setWork(void* work, s32 elemSize, s32 num)
{
    s32 elemWords = (s32)(elemSize + ((u32)(elemSize >> 0x1F) >> 0x1E)) >> 2;
    mFree = work;
    if (num - 1 > 0) {
        s32 wordIndex = 0;
        s32 restNum = num - 1;
        do {
            restNum--;
            field<s32>(work, wordIndex * 4) = (s32)((u8*)work + elemWords * 4 + wordIndex * 4);
            wordIndex += elemWords;
        } while (restNum != 0);
    }
    field<s32>(work, elemWords * (num - 1) * 4) = 0;
    mWork = work;
}

void sead::PtrArrayImpl::setBuffer(s32 ptrNumMax, void* buffer)
{
    if (ptrNumMax > 0 && buffer) {
        mPtrNum = 0;
        mPtrNumMax = ptrNumMax;
        mPtrs = (void**)buffer;
    }
}
