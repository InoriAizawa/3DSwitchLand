#include "Boss/SphereHitInfo.hpp"
#include "Library/Collision/CollisionDirector.hpp"
#include "Library/Collision/CollisionPartsKeeperOctree.hpp"
#include "Library/Collision/CollisionStrikeSphere.hpp"
#include "Library/Execute/ExecutorUserRegister.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Shadow/ShadowKeeperFind.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);

void al::CollisionDirector::execute()
{
    al::CollisionPartsKeeperBase* partsKeeper = mPartsKeeper;
    if (!partsKeeper) return;
    partsKeeper->movement();
}

al::CollisionDirector::CollisionDirector()
{
    mPartsKeeper = NULL;
    mPartsFilter = NULL;
    mTriangleFilter = NULL;
    mArrowHitInfoPool = NULL;
    mSphereHitInfoPool = NULL;
    mSphereHitInfoBuffer = NULL;
    void* arrowPool = operator new(0x14);
    if (arrowPool) {
        field<s32>(arrowPool, 0x0) = 0;
        field<s32>(arrowPool, 0x4) = 0;
        field<s32>(arrowPool, 0x8) = 0;
        field<s32>(arrowPool, 0xC) = 0;
        field<s32>(arrowPool, 0x10) = 0;
    }
    mArrowHitInfoPool = (al::ArrowHitInfoPool*)arrowPool;
    void* arrowBuffer = allocFromHeap(0x4600, NULL, 4);
    if (arrowBuffer) {
        s32 v3 = 0;
        s32 i = 0x7F;
        field<s32>(arrowPool, 0xC) = (s32)arrowBuffer;
        do {
            i--;
            field<s32>(arrowBuffer, v3 * 4) = (s32)((u8*)arrowBuffer + v3 * 4 + 0x88);
            v3 += 0x22;
        } while (i != 0);
        field<s32>(arrowBuffer, 0x4378) = 0;
        field<s32>(arrowPool, 0x10) = (s32)arrowBuffer;
        ((sead::PtrArrayImpl*)arrowPool)->setBuffer(128, (u8*)arrowBuffer + 0x4400);
    }
    void* spherePool = operator new(0x14);
    if (spherePool) {
        field<s32>(spherePool, 0x0) = 0;
        field<s32>(spherePool, 0x4) = 0;
        field<s32>(spherePool, 0x8) = 0;
        field<s32>(spherePool, 0xC) = 0;
        field<s32>(spherePool, 0x10) = 0;
    }
    mSphereHitInfoPool = (al::SphereHitInfoPool*)spherePool;
    void* sphereBuffer = allocFromHeap(0x4600, NULL, 4);
    if (sphereBuffer) {
        s32 v7 = 0;
        s32 j = 0x7F;
        field<s32>(spherePool, 0xC) = (s32)sphereBuffer;
        do {
            j--;
            field<s32>(sphereBuffer, v7 * 4) = (s32)((u8*)sphereBuffer + v7 * 4 + 0x88);
            v7 += 0x22;
        } while (j != 0);
        field<s32>(sphereBuffer, 0x4378) = 0;
        field<s32>(spherePool, 0x10) = (s32)sphereBuffer;
        ((sead::PtrArrayImpl*)spherePool)->setBuffer(128, (u8*)sphereBuffer + 0x4400);
    }
    void* hitInfoBuffer = operator new[](0x1100);
    if (hitInfoBuffer) constructArray(hitInfoBuffer, (void*)&al::constructSphereHitInfo, 0x88, 32);
    mSphereHitInfoBuffer = (al::SphereHitInfo*)hitInfoBuffer;
    al::registerExecutorUser(this, "\203\122\203\212\203\127\203\207\203\223\203\146\203\102\203\214\203\116\203\136\201\133" /* コリジョンディレクター */);
    mPartsKeeper = (al::CollisionPartsKeeperBase*)new al::CollisionPartsKeeperOctree(0x100, 4);
}
