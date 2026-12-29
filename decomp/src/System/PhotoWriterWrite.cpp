#include "System/PhotoWriterWrite.hpp"

#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Nn/AppletSleep.hpp"
#include "Library/Nn/ExpHeap.hpp"
#include "Library/Nn/ExpHeapParts.hpp"
#include "Library/Nn/HeapBase.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoDatabaseInit.hpp"
#include "System/PhotoWriteParam.hpp"
#include "System/PhotoWriteParamBase.hpp"
#include "System/PhotoWriteParamSave.hpp"
#include "System/PhotoWriteState.hpp"
#include "Types.hpp"

extern u8 data_003A8AA8[];

void PhotoWriter::write()
{
    s32 heap[23];
    s32 writer[15];
    mIsSleepDisabled = true;
    nn::applet::disableSleep(false);
    s32 photoIndex = mPhotoIndex;
    s32 v3 = mPhotoNum > photoIndex ? 1 : 0;
    if ((v3 & (photoIndex >> 0x1F) + 1) == 0) {
        mState = cPhotoWriteState_Failure;
    } else {
        u8* workBuffer = mWorkBuffer;
        field<s32>(heap, 0x8) = 0;
        field<s32>(heap, 0x1C) = 0;
        field<s32>(heap, 0xC) = 0;
        field<s32>(heap, 0x10) = 0;
        field<s32>(heap, 0x14) = 0;
        field<s32>(heap, 0x18) = 0;
        field<s32>(heap, 0x58) = 0;
        field<s32>(heap, 0x0) = (s32)data_003A8AA8;
        field<s32>(heap, 0x4) = (s32)data_003D7EE0;
        ((nn::fnd::ExpHeap*)((s32)heap + 4))->initialize((s32)workBuffer, 0x200000, 0);
        PhotoData* photos = mPhotos;
        field<s32>(writer, 0x38) = 0x190;
        void* p = photos[photoIndex].mRight;
        void* left = photos[photoIndex].mLeft;
        rp::initPhotoDatabaseSdmc((nn::fnd::IAllocator*)heap);
        new (writer) PhotoWriteParam();
        ((PhotoWriteParam*)writer)->setImages(left, p, field<s32>(writer, 0x38), 0xF0, cJpegPixelFormat_Rgb888);
        ((PhotoWriteParamBase*)writer)->setUniqueId(0x540);
        ((PhotoWriteParam*)writer)->setStereo(true);
        s32 v12 = rp::savePhotoMpo((PhotoWriteParam*)writer);
        (((PhotoWriteParam*)(PhotoWriteParam*)writer))->PhotoWriteParam::~PhotoWriteParam();
        rp::finalizePhotoDatabase();
        mPhotoIndex = -1;
        mError = v12;
        if (v12 == 0) {
            mState = cPhotoWriteState_Success;
            field<s32>(heap, 0x0) = (s32)data_003A8AA8;
            ((nn::fnd::ExpHeap*)((s32)heap + 4))->finalizeHead();
            field<s32>(heap, 0x4) = (s32)data_003D7E98;
            ((nn::fnd::ExpHeap*)((s32)heap + 4))->finalizeHead();
            (((nn::fnd::HeapBase*)(nn::fnd::HeapBase*)((s32)heap + 4)))->~HeapBase();
            return;
        }
        mState = cPhotoWriteState_Failure;
        field<s32>(heap, 0x0) = (s32)data_003A8AA8;
        ((nn::fnd::ExpHeap*)((s32)heap + 4))->finalizeHead();
        field<s32>(heap, 0x4) = (s32)data_003D7E98;
        ((nn::fnd::ExpHeap*)((s32)heap + 4))->finalizeHead();
        (((nn::fnd::HeapBase*)(nn::fnd::HeapBase*)((s32)heap + 4)))->~HeapBase();
    }
}
