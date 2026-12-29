#include "System/PhotoLibrary.hpp"

#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoArchiveInternal.hpp"
#include "System/PhotoArchiveSdmc.hpp"
#include "System/PhotoArchiveTwl.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDatabaseCreate.hpp"
#include "System/PhotoDatabaseLoad.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoFaceList.hpp"
#include "System/PhotoHeaderReader.hpp"
#include "System/PhotoNumberArray.hpp"
#include "System/PhotoPictureReader.hpp"
#include "System/PhotoWriteParamSave.hpp"
#include "Types.hpp"

void rp::initPhotoLibrary(nn::fnd::IAllocator* allocator, nn::fnd::IAllocator* fileAllocator, bool isUseTwl, bool isUseSdmc, u32 maxFileSize)
{
    if (!sIsPhotoLibraryInitialized) {
        rp::setPhotoAllocators(allocator, fileAllocator);
        if (!sPhotoDatabase) {
            sPhotoDatabaseAllocator = NULL;
            PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
            sPhotoDatabaseAllocator = photoAllocator;
            nn::fnd::IAllocator* allocator2 = photoAllocator->mAllocator;
            s32 newDatabase = vcall<s32>(allocator2, 0x0, 0xB0, 4);
            if (newDatabase != 0) {
                s32 i = 0;
                do {
                    s32 v4 = i * 0xB;
                    if (newDatabase + (v4 << 4) != 0) new ((void*)(newDatabase + (v4 << 4))) PhotoDatabase();
                    i++;
                } while ((u32)(i) < (u32)1);
            }
            sPhotoDatabase = (PhotoDatabase*)newDatabase;
        }
        if (!sPhotoArchiveSdmc) {
            sPhotoArchiveSdmcAllocator = NULL;
            PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
            sPhotoArchiveSdmcAllocator = photoAllocator2;
            nn::fnd::IAllocator* allocator3 = photoAllocator2->mAllocator;
            s32 newSdmc = vcall<s32>(allocator3, 0x0, 0xC, 4);
            if (newSdmc != 0) {
                s32 j = 0;
                do {
                    s32 v7 = j * 3;
                    if (newSdmc + (v7 << 2) != 0) new ((void*)(newSdmc + (v7 << 2))) PhotoArchiveSdmc();
                    j++;
                } while ((u32)(j) < (u32)1);
            }
            sPhotoArchiveSdmc = (PhotoArchiveSdmc*)newSdmc;
        }
        if (!sPhotoArchiveInternal) {
            sPhotoArchiveInternalAllocator = NULL;
            PhotoAllocator* photoAllocator3 = rp::getPhotoAllocator();
            sPhotoArchiveInternalAllocator = photoAllocator3;
            nn::fnd::IAllocator* allocator4 = photoAllocator3->mAllocator;
            s32 newInternal = vcall<s32>(allocator4, 0x0, 0xC, 4);
            if (newInternal != 0) {
                s32 k = 0;
                do {
                    s32 v10 = k * 3;
                    if (newInternal + (v10 << 2) != 0) new ((void*)(newInternal + (v10 << 2))) PhotoArchiveInternal();
                    k++;
                } while ((u32)(k) < (u32)1);
            }
            sPhotoArchiveInternal = (PhotoArchiveInternal*)newInternal;
        }
        if (!sPhotoArchiveTwl) {
            sPhotoArchiveTwlAllocator = NULL;
            PhotoAllocator* photoAllocator4 = rp::getPhotoAllocator();
            sPhotoArchiveTwlAllocator = photoAllocator4;
            nn::fnd::IAllocator* allocator5 = photoAllocator4->mAllocator;
            s32 newTwl = vcall<s32>(allocator5, 0x0, 0xC, 4);
            if (newTwl != 0) {
                s32 m = 0;
                do {
                    s32 v13 = m * 3;
                    if (newTwl + (v13 << 2) != 0) new ((void*)(newTwl + (v13 << 2))) PhotoArchiveTwl();
                    m++;
                } while ((u32)(m) < (u32)1);
            }
            sPhotoArchiveTwl = (PhotoArchiveTwl*)newTwl;
        }
        if (isUseSdmc) {
            PhotoArchiveSdmc* sPhotoArchiveSdmc2 = sPhotoArchiveSdmc;
            sPhotoArchiveSdmc2->mount();
        }
        if (isUseTwl) {
            PhotoArchiveInternal* sPhotoArchiveInternal2 = sPhotoArchiveInternal;
            sPhotoArchiveInternal2->mount();
            PhotoArchiveTwl* sPhotoArchiveTwl2 = sPhotoArchiveTwl;
            sPhotoArchiveTwl2->mount();
        }
        PhotoPictureReader::setMaxFileSize(maxFileSize);
        PhotoHeaderReader::setMaxFileSize(maxFileSize);
        sIsPhotoLibraryInitialized = true;
    }
}
