#include "Library/Nw/ShapeSetup.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nw/GfxResourceSetup.hpp"
#include "Library/Nw/MaterialCleanup.hpp"
#include "Library/Nw/ResCubeTexture.hpp"
#include "Library/Nw/ResFogUpdater.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/TextureMapperSetup.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::setupPrimitive(nw::gfx::ResPrimitive** primitive, nw::os::IAllocator* allocator)
{
    nw::os::IAllocator* commandAllocator = allocator;
    s32 streamIndex = 0;
    if (!commandAllocator) commandAllocator = sDefaultAllocator;
    (*primitive)->mCommandAllocator = commandAllocator;
    nw::gfx::ResPrimitive* primitive2 = *primitive;
    s32 indexStreamNum = primitive2->mIndexStreamNum;
    s32 bufferObjectsOffset = primitive2->mBufferObjectsOffset;
    s32 bufferObjects = (s32)(bufferObjectsOffset == 0 ? NULL : (u8*)primitive2 + bufferObjectsOffset + 0xC);
    if (indexStreamNum != 0) {
        do {
            nw::gfx::ResPrimitive* primitive3 = *primitive;
            s32 indexStreamsOffset = primitive3->mIndexStreamsOffset;
            s32 indexStreams = (s32)(indexStreamsOffset == 0 ? NULL : (u8*)primitive3 + indexStreamsOffset + 0x4);
            s32 streamOffset = field<s32>(indexStreams, streamIndex * 4);
            s32 indexStream = streamOffset == 0 ? 0 : streamOffset + (indexStreams + (streamIndex << 2));
            field<s32>(bufferObjects, streamIndex * 4) = indexStream;
            field<s32>(indexStream, 0x18) = vcall<s32>(commandAllocator, 0x8, 0x70, 4);
            field<s32>(indexStream, 0x1C) = 0x70;
            if (field<s32>(indexStream, 0x20) != 0) {
                field<s32>(indexStream, 0x24) = 0;
            } else {
                s32 memoryArea = field<s32>(indexStream, 0x14);
                s32 streamSize = field<s32>(indexStream, 0x8);
                if (memoryArea == 0) memoryArea = 0x2010000;
                s32 dataOffset = field<s32>(indexStream, 0xC);
                s32 bufferObject = field<s32>(bufferObjects, streamIndex * 4);
                s32 memoryKind = (u32)memoryArea >> 16 << 16;
                if (memoryKind == 0x2010000) {
                    void* data = (void*)(indexStream + 0xC);
                    if (dataOffset != 0) data = (u8*)data + dataOffset;
                    if (dataOffset == 0) data = NULL;
                    flushDataCache(data, streamSize);
                } else if (memoryKind > 0x2010000) {
                    if (memoryKind + (s32)(s32)0xFDFF0000 == 0x10000 || memoryKind + (s32)(s32)0xFDFF0000 == 0x20000) {
                        void* vramData = (void*)((s32 (*)(s32, s32, s32, s32))sNngxAllocator)(memoryKind & 0x30000, 0x102, bufferObject, streamSize);
                        s32 vramSourceOffset = field<s32>(indexStream, 0xC);
                        void* sourceData = (void*)(indexStream + 0xC);
                        if (vramSourceOffset != 0) sourceData = (u8*)sourceData + vramSourceOffset;
                        if (vramSourceOffset == 0) sourceData = NULL;
                        nngxAddVramDmaCommand(sourceData, vramData, streamSize);
                        field<s32>(indexStream, 0x20) = (s32)vramData;
                        field<s32>(indexStream, 0x24) = memoryKind & 0x30000;
                    }
                } else if (memoryKind + (s32)(s32)0xFF000000 == 0x10000) {
                    s32 newMemory = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator)(0x10000, 0x102, bufferObject, streamSize);
                    s32 deviceSourceOffset = field<s32>(indexStream, 0xC);
                    void* deviceData = (void*)newMemory;
                    memcpy(deviceData, deviceSourceOffset != 0 ? (void*)(deviceSourceOffset + indexStream + 0xC) : NULL, streamSize);
                    flushDataCache(deviceData, streamSize);
                    field<s32>(indexStream, 0x20) = (s32)deviceData;
                    field<s32>(indexStream, 0x24) = 0x10000;
                }
            }
            streamIndex++;
        } while ((u32)streamIndex < (u32)indexStreamNum);
    }
}

void nw::gfx::cleanupPrimitiveSet(nw::gfx::ResPrimitiveSet** primitiveSet)
{
    s32 primitiveEntry;
    s32 isEnd;
    nw::gfx::ResPrimitiveSet* primitiveSet2 = *primitiveSet;
    s32 primitivesOffset = primitiveSet2->mPrimitivesOffset;
    if (primitivesOffset != 0) primitiveEntry = (s32)((u8*)primitiveSet2 + primitivesOffset + 0x10);
    s32 primitiveNum = primitiveSet2->mPrimitiveNum;
    if (primitivesOffset == 0) primitiveEntry = 0;
    s32 primitivesEnd = primitiveEntry + (primitiveNum << 2);
    s32 isEmpty = primitiveEntry != primitivesEnd ? 0 : 1;
    if ((isEmpty ^ 1) != 0) {
        do {
            s32 primitiveOffset = field<s32>(primitiveEntry, 0x0);
            s32 primitive = primitiveOffset == 0 ? 0 : primitiveOffset + primitiveEntry;
            s32 bufferObjectsOffset = field<s32>(primitive, 0xC);
            s32 indexStreamNum = field<s32>(primitive, 0x0);
            void* bufferObjects = bufferObjectsOffset == 0 ? NULL : (void*)(bufferObjectsOffset + primitive + 0xC);
            for (s32 streamIndex = 0; (u32)streamIndex < (u32)indexStreamNum; streamIndex++) {
                s32 indexStreamsOffset = field<s32>(primitive, 0x4);
                s32 indexStreams = indexStreamsOffset == 0 ? 0 : primitive + indexStreamsOffset + 4;
                s32 streamOffset = field<s32>(indexStreams, streamIndex * 4);
                s32 indexStream = streamOffset == 0 ? 0 : streamOffset + (indexStreams + (streamIndex << 2));
                if (indexStream != 0) {
                    s32 commandCache = field<s32>(indexStream, 0x18);
                    if (commandCache != 0) {
                        s32 commandAllocator = field<s32>(primitive, 0x14);
                        vcall<void>(commandAllocator, 0xC, commandCache);
                        field<s32>(indexStream, 0x18) = 0;
                        field<s32>(indexStream, 0x1C) = 0;
                    }
                }
                s32 memoryArea = field<s32>(indexStream, 0x24);
                s32 bufferObject = field<s32>(bufferObjects, streamIndex * 4);
                if (memoryArea != 0) {
                    ((void (*)(s32, s32, s32, s32))sNngxDeallocator)(memoryArea, 0x102, bufferObject, field<s32>(indexStream, 0x20));
                    field<s32>(indexStream, 0x20) = 0;
                }
            }
            __aeabi_memclr(bufferObjects, indexStreamNum << 2);
            field<s32>(primitive, 0x14) = 0;
            primitiveEntry += 4;
            field<s32>(primitive, 0x10) &= ~1;
            isEnd = primitiveEntry != primitivesEnd ? 0 : 1;
        } while ((isEnd ^ 1) != 0);
    }
}

void nw::gfx::setupVertexStream(nw::gfx::ResVertexStream** stream)
{
    nw::gfx::ResVertexStream* stream2 = *stream;
    nw::gfx::ResVertexStream* flags = (nw::gfx::ResVertexStream*)stream2->mFlags;
    if (((s32)flags & 1) == 0) {
        s32 v = (s32)flags & 2;
        flags = (nw::gfx::ResVertexStream*)stream2->mBufferObject;
        if (v == 0) {
            if (flags) return;
            stream2->mBufferObject = (s32)stream2;
            flags = stream2;
            if (stream2->mAddress == 0) {
                s32 requestedMemoryArea = stream2->mRequestedMemoryArea;
                if (requestedMemoryArea == 0) requestedMemoryArea = 0x2010000;
                nw::gfx::placeVertexStream((s32)flags, stream2, requestedMemoryArea);
                return;
            }
        } else {
            if (flags) return;
            stream2->mBufferObject = (s32)stream2;
            flags = stream2;
            if (stream2->mAddress == 0) {
                s32 requestedMemoryArea2 = stream2->mRequestedMemoryArea;
                if (requestedMemoryArea2 == 0) requestedMemoryArea2 = 0x2010000;
                nw::gfx::placeVertexStream((s32)flags, stream2, requestedMemoryArea2);
                return;
            }
        }
        stream2->mMemoryArea = 0;
    }
}

void nw::gfx::cleanupVertexStream(nw::gfx::ResVertexStream** stream)
{
    s32 memoryArea;
    nw::gfx::ResVertexStream* stream2 = *stream;
    u32 flags = stream2->mFlags;
    if ((s32)(flags & 1) == 0) {
        s32 bufferObject = stream2->mBufferObject;
        void* sNngxDeallocator2 = sNngxDeallocator;
        if ((s32)(flags & 2) == 0) {
            if (bufferObject == 0) return;
            memoryArea = stream2->mMemoryArea;
            if (memoryArea == 0) goto L12;
        } else {
            if (bufferObject == 0) return;
            memoryArea = stream2->mMemoryArea;
            if (memoryArea == 0) goto L12;
        }
        ((void (*)(s32, s32, s32, s32))sNngxDeallocator2)(memoryArea, 0x102, bufferObject, stream2->mAddress);
        stream2->mAddress = 0;
    L12:;
        stream2->mBufferObject = 0;
    }
}

void nw::gfx::setupCubeTexture(nw::gfx::ResCubeTexture* texture)
{
    nw::gfx::ResCubeTexture* resCubeTexture = texture && (s32)(0x20000009 & ~texture->mTypeInfo) == 0 ? texture : NULL;
    if (!resCubeTexture->mTextureObject) {
        resCubeTexture->mTextureObject = texture;
        u32 memoryArea = resCubeTexture->mMemoryArea;
        for (s32 faceIndex = 0; faceIndex < 6; faceIndex++) {
            u32 faceMemoryArea = memoryArea;
            s32 faceEntry = (s32)((u8*)resCubeTexture + (u8)faceIndex * 4);
            s32 imageOffset = field<s32>(faceEntry, 0x38);
            s32 image = imageOffset == 0 ? 0 : imageOffset + faceEntry + 0x38;
            if (field<s32>(image, 0x18) != 0) {
                field<s32>(image, 0x1C) = 0;
            } else {
                if ((s32)faceMemoryArea == 0) faceMemoryArea = 0x2010000;
                s32 imageSize = field<s32>(image, 0x8);
                s32 memoryKind = faceMemoryArea >> 16 << 16;
                if (imageSize == 0) imageSize = (u32)(field<s32>(image, 0x4) * field<s32>(image, 0x0) * field<s32>(image, 0x14)) >> 3;
                if (memoryKind == 0x2010000) {
                    s32 pixelsOffset = field<s32>(image, 0xC);
                    flushDataCache(pixelsOffset != 0 ? (void*)(image + pixelsOffset + 0xC) : NULL, imageSize);
                } else if (memoryKind > 0x2010000) {
                    if (memoryKind + (s32)(s32)0xFDFF0000 == 0x10000 || memoryKind + (s32)(s32)0xFDFF0000 == 0x20000) {
                        s32 vramMemory = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator)(memoryKind & 0x30000, 0x101, (s32)texture, imageSize);
                        s32 vramSourceOffset = field<s32>(image, 0xC);
                        void* vramPixels = (void*)vramMemory;
                        s32 vramSource = vramSourceOffset == 0 ? 0 : image + vramSourceOffset + 0xC;
                        if (vramSource != 0) nngxAddVramDmaCommand(vramSourceOffset != 0 ? (void*)(image + vramSourceOffset + 0xC) : NULL, vramPixels, imageSize);
                        field<s32>(image, 0x18) = (s32)vramPixels;
                        field<s32>(image, 0x1C) = memoryKind & 0x30000;
                    }
                } else if (memoryKind + (s32)(s32)0xFF000000 == 0x10000) {
                    s32 newMemory = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator)(0x10000, 0x101, (s32)texture, imageSize);
                    s32 deviceSourceOffset = field<s32>(image, 0xC);
                    void* devicePixels = (void*)newMemory;
                    s32 deviceSource = deviceSourceOffset == 0 ? 0 : image + deviceSourceOffset + 0xC;
                    if (deviceSource != 0) {
                        memcpy(devicePixels, deviceSourceOffset != 0 ? (void*)(deviceSourceOffset + image + 0xC) : NULL, imageSize);
                        flushDataCache(devicePixels, imageSize);
                    }
                    field<s32>(image, 0x18) = (s32)devicePixels;
                    field<s32>(image, 0x1C) = 0x10000;
                }
            }
        }
    }
}

void nw::gfx::setupParticleShape()
{

}

void nw::gfx::cleanupParticleShape()
{

}

void nw::gfx::setupSeparateDataShape(nw::os::IAllocator* allocator, nw::gfx::ResSeparateDataShape* shape)
{
    nw::gfx::ResVertexStream* vertexStreamHandle;
    nw::gfx::ResPrimitive* primitiveHandle;
    s32 primitiveEntry;
    s32 isEnd;
    s32 setIndex = 0;
    s32 primitiveSetNum = shape->mPrimitiveSetNum;
    s32 v = setIndex;
    if (primitiveSetNum > 0) {
        do {
            s32 primitiveSetsOffset = shape->mPrimitiveSetsOffset;
            s32 primitiveSets = (s32)(primitiveSetsOffset == 0 ? (u8*)(void*)v : (u8*)shape + primitiveSetsOffset + 0x30);
            s32 primitiveSetOffset = field<s32>(primitiveSets, setIndex * 4);
            s32 primitiveSet = primitiveSetOffset == 0 ? v : primitiveSetOffset + (primitiveSets + (setIndex << 2));
            s32 primitivesOffset = field<s32>(primitiveSet, 0x10);
            if (primitivesOffset != 0) primitiveEntry = primitivesOffset + primitiveSet + 16;
            s32 primitiveNum = field<s32>(primitiveSet, 0xC);
            if (primitivesOffset == 0) primitiveEntry = v;
            s32 primitivesEnd = primitiveEntry + (primitiveNum << 2);
            s32 isEmpty = primitiveEntry != primitivesEnd ? 0 : 1;
            if ((isEmpty ^ 1) != 0) {
                do {
                    s32 primitiveOffset = field<s32>(primitiveEntry, 0x0);
                    primitiveHandle = primitiveOffset == 0 ? (nw::gfx::ResPrimitive*)v : (nw::gfx::ResPrimitive*)(primitiveOffset + primitiveEntry);
                    nw::gfx::setupPrimitive(&primitiveHandle, allocator);
                    primitiveEntry += 4;
                    isEnd = primitiveEntry != primitivesEnd ? 0 : 1;
                } while ((isEnd ^ 1) != 0);
            }
            setIndex++;
        } while (setIndex < primitiveSetNum);
    }
    s32 vertexAttributeNum = shape->mVertexAttributeNum;
    for (s32 attributeIndex = 0; attributeIndex < vertexAttributeNum; attributeIndex++) {
        s32 vertexAttributesOffset = shape->mVertexAttributesOffset;
        s32 vertexAttributes = (s32)(vertexAttributesOffset == 0 ? (u8*)(void*)v : (u8*)shape + vertexAttributesOffset + 0x3C);
        s32 attributeOffset = field<s32>(vertexAttributes, attributeIndex * 4);
        vertexStreamHandle = attributeOffset == 0 ? (nw::gfx::ResVertexStream*)v : (nw::gfx::ResVertexStream*)(vertexAttributes + (attributeIndex << 2) + attributeOffset);
        nw::gfx::setupVertexStream(&vertexStreamHandle);
    }
}

void nw::gfx::cleanupReferenceTexture(nw::gfx::ResReferenceTexture* texture)
{
    texture->mTargetOffset = 0;
}

void nw::gfx::cleanupProceduralTexture(void* texture)
{
    nw::gfx::ResLookupTable* b6018;
    nw::gfx::ResLookupTable* b5018;
    nw::gfx::ResLookupTable* b4018;
    nw::gfx::ResLookupTable* b3018;
    nw::gfx::ResLookupTable* b2018;
    nw::gfx::ResLookupTable* b1018;
    nw::gfx::ResLookupTable* b18;
    s32 v = 0;
    void* proceduralTexture = texture && (0x20000002 & ~field<s32>(texture, 0x0)) == 0 ? (void*)texture : (void*)v;
    s32 v2 = field<s32>(proceduralTexture, 0x34);
    s32 v3 = (s32)(v2 == 0 ? (u8*)(void*)v : (u8*)proceduralTexture + v2 + 0x34);
    b18 = (nw::gfx::ResLookupTable*)v3;
    if (v3 != 0) nw::gfx::cleanupLookupTable(&b18);
    s32 v6 = field<s32>(proceduralTexture, 0x54);
    s32 v7 = (s32)(v6 == 0 ? (u8*)(void*)v : (u8*)proceduralTexture + v6 + 0x54);
    b1018 = (nw::gfx::ResLookupTable*)v7;
    if (v7 != 0) nw::gfx::cleanupLookupTable(&b1018);
    s32 v10 = field<s32>(proceduralTexture, 0x58);
    s32 v11 = (s32)(v10 == 0 ? (u8*)(void*)v : (u8*)proceduralTexture + v10 + 0x58);
    b2018 = (nw::gfx::ResLookupTable*)v11;
    if (v11 != 0) nw::gfx::cleanupLookupTable(&b2018);
    s32 v14 = field<s32>(proceduralTexture, 0x6C);
    s32 v15 = (s32)(v14 == 0 ? (u8*)(void*)v : (u8*)proceduralTexture + v14 + 0x6C);
    b3018 = (nw::gfx::ResLookupTable*)v15;
    if (v15 != 0) nw::gfx::cleanupLookupTable(&b3018);
    s32 v18 = field<s32>(proceduralTexture, 0x70);
    s32 v19 = (s32)(v18 == 0 ? (u8*)(void*)v : (u8*)proceduralTexture + v18 + 0x70);
    b4018 = (nw::gfx::ResLookupTable*)v19;
    if (v19 != 0) nw::gfx::cleanupLookupTable(&b4018);
    s32 v22 = field<s32>(proceduralTexture, 0x74);
    s32 v23 = (s32)(v22 == 0 ? (u8*)(void*)v : (u8*)proceduralTexture + v22 + 0x74);
    b5018 = (nw::gfx::ResLookupTable*)v23;
    if (v23 != 0) nw::gfx::cleanupLookupTable(&b5018);
    s32 v26 = field<s32>(proceduralTexture, 0x78);
    if (v26 != 0) v = (s32)((u8*)proceduralTexture + v26 + 0x78);
    b6018 = (nw::gfx::ResLookupTable*)v;
    if (v != 0) nw::gfx::cleanupLookupTable(&b6018);
}

void nw::gfx::cleanupSeparateDataShape(nw::gfx::ResSeparateDataShape* shape)
{
    nw::gfx::ResPrimitiveSet* primitiveSetHandle;
    nw::gfx::ResVertexStream* vertexStreamHandle;
    s32 attributeIndex = 0;
    s32 vertexAttributeNum = shape->mVertexAttributeNum;
    s32 v = attributeIndex;
    if (vertexAttributeNum > 0) {
        do {
            s32 vertexAttributesOffset = shape->mVertexAttributesOffset;
            s32 attributeEntry = (s32)(vertexAttributesOffset == 0 ? (u8*)(void*)v : (u8*)shape + vertexAttributesOffset + 0x3C) + (attributeIndex << 2);
            s32 attributeOffset = field<s32>(attributeEntry, 0x0);
            vertexStreamHandle = attributeOffset == 0 ? (nw::gfx::ResVertexStream*)v : (nw::gfx::ResVertexStream*)(attributeOffset + attributeEntry);
            nw::gfx::cleanupVertexStream(&vertexStreamHandle);
            attributeIndex++;
        } while (attributeIndex < vertexAttributeNum);
    }
    s32 primitiveSetNum = shape->mPrimitiveSetNum;
    for (s32 setIndex = 0; setIndex < primitiveSetNum; setIndex++) {
        s32 primitiveSetsOffset = shape->mPrimitiveSetsOffset;
        s32 primitiveSets = (s32)(primitiveSetsOffset == 0 ? (u8*)(void*)v : (u8*)shape + primitiveSetsOffset + 0x30);
        s32 primitiveSetOffset = field<s32>(primitiveSets, setIndex * 4);
        primitiveSetHandle = primitiveSetOffset == 0 ? (nw::gfx::ResPrimitiveSet*)v : (nw::gfx::ResPrimitiveSet*)(primitiveSets + (setIndex << 2) + primitiveSetOffset);
        nw::gfx::cleanupPrimitiveSet(&primitiveSetHandle);
    }
}
