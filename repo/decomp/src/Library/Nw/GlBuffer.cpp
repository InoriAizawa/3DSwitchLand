#include "Library/Nw/GlBuffer.hpp"

#include "Library/Nn/BufferState.hpp"
#include "Library/Nn/NngxFlushCache.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/NngxTextureObject.hpp"
#include "Library/Nn/NngxTextureUnit.hpp"
#include "Library/Nn/VertexStateCollection.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void glBufferData(s32 target, s32 size, void* data, s32 usage)
{
    nngx::Buffer* boundBuffer;
    nngx::ContextState* sContextState2 = sContextState;
    if (size != 0) {
        s32 targetIndex = (u16)target - 0x8892;
        s32 memoryFlags = (u32)target >> 16 << 16;
        nngx::BufferState* sBufferState2 = sBufferState;
        if (targetIndex == 0) {
            boundBuffer = sBufferState2->mBoundArrayBuffer;
        } else {
            if (targetIndex != 1) return;
            boundBuffer = sBufferState2->mBoundElementArrayBuffer;
        }
        if ((memoryFlags & (s32)0xFF000000) == 0) memoryFlags |= 0x1000000;
        nngx::BufferStorage* storage = boundBuffer->mStorage;
        if ((memoryFlags & 0xFF0000) == 0) memoryFlags |= 0x10000;
        if ((s32)storage->mAddress != 0) {
            if (storage->mSize == size && storage->mMemoryFlags == memoryFlags) goto L2E;
            nngx::freeBufferStorage(boundBuffer);
            if ((s32)storage->mAddress != 0) goto L2E;
        }
        storage->mUsage = (u16)usage;
        storage->mMemoryFlags = memoryFlags;
        storage->mSize = size;
        if (!nngx::allocBufferStorage(boundBuffer)) return;
    L2E:;
        if (data) {
            s32 v6 = memoryFlags + (s32)(s32)0xFEFF0000;
            s32 v7 = v6 + 0x10000;
            s32 v8 = 0x10000;
            if (v7 != v8) {
                v7 = v6;
                v8 = 0x10000;
                if (v7 != v8) {
                    v7 = v6;
                    v8 = 0x20000;
                }
            }
            storage->mSource = data;
            if (v7 == v8) {
                memcpy(storage->mMainMemoryBuffer, data, storage->mSize);
            } else if (v6 == 0x1000000) {
                storage->mAddress = (s32)data;
            }
            s32 v11 = memoryFlags + (s32)(s32)0xFEFE0000;
            if (v11 == 0 || v11 == 0x10000) {
                nngx::addDmaRequest(storage->mAddress, (s32)storage->mMainMemoryBuffer, storage->mSize);
            } else if (v11 == 0x1000000 || v11 + (s32)(s32)0xFF000000 == 0x10000) {
                nngx::addDmaRequest(storage->mAddress, (s32)storage->mSource, storage->mSize);
            }
            s32 v16 = memoryFlags + (s32)(s32)0xFEFF0000;
            if (v16 == 0 || v16 == 0x1000000) nngx::flushCache((void*)storage->mAddress, storage->mSize);
        }
        sContextState2->mDirtyFlags |= 2;
    }
}

void glBindBuffer(s32 target, s32 buffer)
{
    s32 b28;
    s32 newStorage;
    s32 v10;
    f32* p2;
    f32* p3;
    void* sBufferState5;
    s32 newNode;
    s32 newNodeStorage;
    nngx::Buffer* bufferNode = NULL;
    nngx::Buffer* buffer2 = bufferNode;
    nngx::ContextState* sContextState2 = sContextState;
    if (buffer != 0) {
        bufferNode = sBufferState->mNodes[(buffer & 0x1FF)];
        void* sNngxAllocator2 = sNngxAllocator;
        if (bufferNode) {
            while (bufferNode->mId != buffer) {
                bufferNode = bufferNode->mNext;
                if (!bufferNode) goto L1B;
            }
            if (bufferNode) {
                if (bufferNode->mStorage) goto L7E;
                if (target == 0x6800) {
                    bufferNode->mStorage = (nngx::BufferStorage*)nngx::createVertexStateCollection();
                    bufferNode->mType = 1;
                    goto L7E;
                }
                if (!sNngxAllocator2) {
                    newStorage = 0;
                } else {
                    newStorage = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 0x1C);
                }
                if (newStorage != 0) {
                    field<s32>(newStorage, 0x0) = 0;
                    field<s32>(newStorage, 0x4) = 0;
                    field<s32>(newStorage, 0x8) = 0;
                    field<s32>(newStorage, 0xC) = 0;
                    field<s32>(newStorage, 0x10) = 0;
                    field<s32>(newStorage, 0x14) = 0;
                    field<s32>(newStorage, 0x18) = 0;
                    field<s32>(newStorage, 0x10) = 0x88E4;
                }
                bufferNode->mStorage = (nngx::BufferStorage*)newStorage;
                bufferNode->mType = (s32)buffer2;
                goto L7E;
            }
        }
    L1B:;
        if (!sNngxAllocator2) {
            newNode = 0;
        } else {
            newNode = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 16);
        }
        bufferNode = (nngx::Buffer*)newNode;
        field<s32>(newNode, 0x0) = buffer;
        field<s32>(newNode, 0xC) = (s32)buffer2;
        if (target != 0x6800) {
            void* sNngxAllocator3 = sNngxAllocator;
            if (!sNngxAllocator3) {
                newNodeStorage = 0;
            } else {
                newNodeStorage = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator3)(0x10000, 0x100, 0, 0x1C);
            }
            if (newNodeStorage != 0) {
                field<s32>(newNodeStorage, 0x0) = 0;
                field<s32>(newNodeStorage, 0x4) = 0;
                field<s32>(newNodeStorage, 0x8) = 0;
                field<s32>(newNodeStorage, 0xC) = 0;
                field<s32>(newNodeStorage, 0x10) = 0;
                field<s32>(newNodeStorage, 0x14) = 0;
                field<s32>(newNodeStorage, 0x18) = 0;
                field<s32>(newNodeStorage, 0x10) = 0x88E4;
            }
            bufferNode->mStorage = (nngx::BufferStorage*)newNodeStorage;
            bufferNode->mType = (s32)buffer2;
        } else {
            bufferNode->mStorage = (nngx::BufferStorage*)nngx::createVertexStateCollection();
            bufferNode->mType = 1;
        }
        nngx::BufferState* sBufferState2 = sBufferState;
        nngx::Buffer* nodes2 = sBufferState2->mNodes[(buffer & 0x1FF)];
        if (!nodes2) {
            sBufferState2->mNodes[(buffer & 0x1FF)] = bufferNode;
        } else if ((u32)nodes2->mId > (u32)buffer) {
            bufferNode->mNext = nodes2;
            sBufferState2->mNodes[(buffer & 0x1FF)] = bufferNode;
        } else {
            nngx::Buffer* next = nodes2->mNext;
            if (next) {
                while ((u32)next->mId <= (u32)buffer) {
                    nodes2 = next;
                    next = next->mNext;
                    if (!next) goto L5D;
                }
                nodes2->mNext = bufferNode;
                bufferNode->mNext = next;
                if (next) goto L7E;
            }
        L5D:;
            nodes2->mNext = bufferNode;
        }
    }
L7E:;
    if (target == 0x6800) {
        s32 vertexStateCollectionBinding = sContextState2->mVertexStateCollectionBinding;
        if (vertexStateCollectionBinding != buffer) {
            nngx::BufferState* sBufferState3 = sBufferState;
            if (vertexStateCollectionBinding != 0) {
                nngx::BufferStorage* storage = sBufferState3->mBoundCollection->mStorage;
                memcpy(storage, (void*)sContextState2->mAttributeArrays, 0x120);
                s32 arrayBufferBinding = sContextState2->mArrayBufferBinding;
                v10 = 0x150;
                field<s32>(storage, 0x120) = sContextState2->mElementArrayBufferBinding;
                field<s32>(storage, 0x124) = arrayBufferBinding;
                p2 = &sContextState2->mVertexAttributes[0];
                p3 = (f32*)((u8*)storage + 0x128);
            } else {
                memcpy(sBufferState3->mDefaultCollection, (void*)sContextState2->mAttributeArrays, 0x120);
                nngx::BufferState* sBufferState4 = sBufferState;
                s32 arrayBufferBinding2 = sContextState2->mArrayBufferBinding;
                nngx::VertexStateCollection* defaultCollection = sBufferState4->mDefaultCollection;
                defaultCollection->mElementArrayBufferBinding = sContextState2->mElementArrayBufferBinding;
                defaultCollection->mArrayBufferBinding = arrayBufferBinding2;
                v10 = 0x150;
                p2 = &sContextState2->mVertexAttributes[0];
                p3 = &sBufferState4->mDefaultCollection->mVertexAttributes[0];
            }
            memcpy(p3, p2, v10);
            if (buffer == 0) sBufferState5 = sBufferState;
            nngx::BufferStorage* bufferStorage = buffer != 0 ? bufferNode->mStorage : (nngx::BufferStorage*)field<s32>(sBufferState5, 0x800);
            memcpy((void*)sContextState2->mAttributeArrays, bufferStorage, 0x120);
            s32 v14 = field<s32>(bufferStorage, 0x124);
            sContextState2->mElementArrayBufferBinding = field<s32>(bufferStorage, 0x120);
            sContextState2->mArrayBufferBinding = v14;
            memcpy((void*)sContextState2->mVertexAttributes, (u8*)bufferStorage + 0x128, 0x150);
            sContextState2->mVertexStateCollectionBinding = buffer;
            nngx::BufferState* sBufferState6 = sBufferState;
            sBufferState6->mBoundCollection = bufferNode;
            for (s32 i = 0; i < 0xC; i++) {
                s32 buffer3 = sContextState2->mAttributeArrays[i].mBuffer;
                if (buffer3 == 0) {
                    sBufferState6->mVertexBuffers[i] = buffer2;
                } else {
                    nngx::Buffer* nodes3 = sBufferState6->mNodes[(buffer3 & 0x1FF)];
                    if (nodes3) {
                        while (nodes3->mId != buffer3) {
                            nodes3 = nodes3->mNext;
                            if (!nodes3) break;
                        }
                    }
                    sBufferState6->mVertexBuffers[i] = nodes3;
                }
            }
            s32 arrayBufferBinding3 = sContextState2->mArrayBufferBinding;
            if (arrayBufferBinding3 == 0) {
                sBufferState6->mBoundArrayBuffer = buffer2;
            } else {
                nngx::Buffer* nodes4 = sBufferState6->mNodes[(arrayBufferBinding3 & 0x1FF)];
                if (nodes4) {
                    while (nodes4->mId != arrayBufferBinding3) {
                        nodes4 = nodes4->mNext;
                        if (!nodes4) break;
                    }
                }
                sBufferState6->mBoundArrayBuffer = nodes4;
            }
            s32 elementArrayBufferBinding = sContextState2->mElementArrayBufferBinding;
            if (elementArrayBufferBinding == 0) {
                sBufferState6->mBoundElementArrayBuffer = buffer2;
            } else {
                nngx::Buffer* nodes5 = sBufferState6->mNodes[(elementArrayBufferBinding & 0x1FF)];
                if (nodes5) {
                    while (nodes5->mId != elementArrayBufferBinding) {
                        nodes5 = nodes5->mNext;
                        if (!nodes5) break;
                    }
                }
                sBufferState6->mBoundElementArrayBuffer = nodes5;
            }
            sContextState2->mDirtyFlags |= 0xC0;
            nngx::Buffer* deletedCollection = sBufferState6->mDeletedCollection;
            if (deletedCollection) {
                b28 = (s32)deletedCollection;
                glDeleteBuffers(1, &b28);
                sBufferState->mDeletedCollection = buffer2;
            }
        }
    } else if (target - 0x8800 == 0x92) {
        sContextState2->mArrayBufferBinding = buffer;
        sBufferState->mBoundArrayBuffer = bufferNode;
    } else if (target - 0x8892 == 1) {
        sContextState2->mElementArrayBufferBinding = buffer;
        sBufferState->mBoundElementArrayBuffer = bufferNode;
    }
    sContextState2->mDirtyFlags |= 2;
}
