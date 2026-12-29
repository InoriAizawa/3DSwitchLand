#include "Library/Nn/NngxVertexSource.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/FileLoadState.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/Blend.hpp"
#include "Library/Nn/BufferState.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/ExpHeap.hpp"
#include "Library/Nn/FndExpHeap.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nn/RenderState.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Resource/ArchiveFileEntry.hpp"
#include "Library/Resource/FileLoadEntry.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/Decompressor.hpp"
#include "Library/Sead/DelegateThread.hpp"
#include "Library/Sead/DirectResource.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sead/Resource.hpp"
#include "Library/Sead/ResourceFactory.hpp"
#include "Library/Sead/ResourceLoadArg.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/sead__ArchiveRes.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"
#include <stdarg.h>

// Takes a vertex attribute straight from the memory the game named, without a buffer object; index 12 is the element array.
void nngx::setClientVertexSource(s32 index)
{
    s32 typeSize;
    nngx::ContextState* sContextState2 = sContextState;
    if (index == 0xC) {
        typeSize = 0;
        sContextState2->mElementArrayAddress = typeSize;
        sContextState2->mElementArraySource = (void*)typeSize;
    } else {
        s32 attributeWords = index * 3;
        s32 sources = (s32)((u8*)sContextState2 + index * 4 + 0x5D0);
        s32 pointer = field<s32>(sContextState2, attributeWords * 8 + 0x3E8);
        s32 attribute = (s32)((u8*)sContextState2 + attributeWords * 8 + 0x3E8);
        field<s32>(sources, 0x4) = pointer;
        field<s32>(sources, 0x3C) = pointer;
        s32 type = field<s32>(attribute, 0x8);
        typeSize = type == 0x1400 || type - 0x1400 == 1 ? 1 : (type - 0x1401 == 1 ? 2 : (type - 0x1401 == 5 ? 4 : 0));
        s32 stride = field<s32>(attribute, 0xC);
        if (stride == 0) stride = field<s32>(attribute, 0x4) * typeSize;
        field<s32>(sources, 0x6C) = stride;
    }
}

u32 nngx::getPhysicalAddress(u32 address)
{
    return nn::gxlow::convertToPhysicalAddress(address);
}

void al::FileLoadEntry::waitLoadDone()
{
    mMessageQueue.pop(0);
    mState = cFileLoadState_Done;
}

void al::FileLoaderThread::request(al::FileLoadEntry* entry)
{
    sead::DelegateThread* thread = mThread;
    thread->sendMessage((s32)entry, 1);
}

al::ArchiveEntry* al::ArchiveEntryList::add(const sead::SafeString& path, sead::Heap* heap, sead::FileDevice* device)
{
    s32 entryNum = mEntryNum;
    al::ArchiveEntry* archiveEntry = (u32)mMaxEntryNum > (u32)entryNum ? &mEntries[entryNum] : NULL;
    archiveEntry->request(path, heap, device);
    mEntryNum++;
    return archiveEntry;
}

sead::Resource* sead::ResourceMgr::tryLoad(const sead::ResourceLoadArg& arg, const sead::SafeString& factoryName, sead::Decompressor* decompressor)
{
    const char* stringTop;
    sead::DirectResource* isFound;
    sead::Decompressor* usedDecompressor = decompressor;
    sead::FixedSafeString<32> extension;
    if (!usedDecompressor) {
        isFound = (sead::DirectResource*)sead::Path::getExt(&extension, arg.mPath);
        if (!isFound) return isFound;
        sead::ListNode* node = mDecompressors.mStartEnd.mNext;
        while ((s32)node != (s32)&mDecompressors) {
            if (!((sead::SafeString*)(field<s32>(node, 0x8) + 32))->isEqual(extension)) {
                node = node->mNext;
                continue;
            }
            usedDecompressor = (sead::Decompressor*)field<s32>(node, 0x8);
            if (usedDecompressor) goto L14;
        L3F:;
            stringTop = extension.mStringTop;
            goto L40;
        }
        usedDecompressor = NULL;
        goto L3F;
    }
L14:;
    stringTop = factoryName.mStringTop;
L40:;
    const char* factoryKey = stringTop;
    sead::ResourceFactory* resourceFactory = (sead::ResourceFactory*)field<s32>(&arg, 0x20);
    if (!resourceFactory) resourceFactory = findFactory(factoryKey);
    if (!usedDecompressor) return resourceFactory->tryCreate(arg);
    isFound = resourceFactory->tryCreateWithDecomp(arg, usedDecompressor);
    return isFound;
}

sead::ArchiveRes* al::ArchiveEntry::getResource()
{
    return (sead::ArchiveRes*)mResource;
}

al::ArchiveEntry* al::ArchiveEntryList::find(const sead::SafeString& path)
{
    al::ArchiveEntry* archiveEntry;
    s32 i = 0;
    if (mEntryNum > 0) {
        for (;;) {
            archiveEntry = (u32)mMaxEntryNum > (u32)i ? &mEntries[i] : NULL;
            bool isEqual = al::isEqualString(archiveEntry->mName, path);
            if (isEqual) break;
            i++;
            if (mEntryNum <= i) return NULL;
        }
        return archiveEntry;
    }
    return NULL;
}

void putCharToBuffer(s32 character, const char**output)
{
    const char* position = *output;
    *((char*)position) = character;
    *output = &position[1];
}

s32 readFormatLetter(PrintfState* state)
{
    void* format = state->mFormat;
    state->mFormat = (u8*)format + 0x1;
    return field<u8>(format, 0x0);
}

s32 _printf_char_common(const char* format, void* output, va_list args, void* putLetter)
{
    PrintfState printfState;
    printfState.mPutLetterArg = output;
    printfState.mIsWide = 0;
    printfState.mGetLetter = (void*)&readFormatLetter;
    printfState.mFormat = (void*)format;
    printfState.mPutLetter = putLetter;
    return __printf(&printfState, args);
}

void* nn::fnd::ExpHeap::alloc(u32 size, s32 alignment, s32 groupId, s32 mode, bool usesMarginOfAlignment)
{
    mHead.setGroupId(groupId);
    mHead.setAllocMode(mode);
    mHead.useMarginOfAlignment(usesMarginOfAlignment);
    void* memory = mHead.alloc(size, alignment);
    if (memory) mAllocCount++;
    return memory;
}

void nngx::initializeVertexSources(s32* dirtyFlags)
{
    *dirtyFlags = 0x42;
    nngx::updateVertexSources();
}

// Finds out for each vertex attribute where its values are and how far they are apart.
void nngx::updateVertexSources()
{
    void* source;
    nngx::ContextState* sContextState2 = sContextState;
    if ((sContextState2->mExcludedStateMask & 0x200) != 0) {
        s32 arrayBufferBinding = sContextState2->mArrayBufferBinding;
        if (arrayBufferBinding != 0) arrayBufferBinding = 1;
        sContextState2->mUsesArrayBuffer = arrayBufferBinding;
    }
    sContextState2->mIsBufferMissing = false;
    if (sContextState2->mElementArrayBufferBinding == 0) {
        nngx::setClientVertexSource(0xC);
    } else {
        nngx::Buffer* boundElementArrayBuffer = sBufferState->mBoundElementArrayBuffer;
        if (!boundElementArrayBuffer) {
            sContextState2->mIsBufferMissing = true;
            nngx::setClientVertexSource(0xC);
        } else {
            nngx::BufferStorage* storage = boundElementArrayBuffer->mStorage;
            sContextState2->mElementArrayAddress = nngx::getPhysicalAddress(storage->mAddress);
            sContextState2->mElementArraySource = storage->mSource;
        }
    }
    for (s32 i = 0; i < 0xC; i++) {
        s32 attributeWords = i * 3;
        s32 attribute = (s32)((u8*)sContextState2 + attributeWords * 8 + 0x3E8);
        if (field<u8>(attribute, 0x15) == 0) {
            s32 sources = (s32)((u8*)sContextState2 + i * 4 + 0x5D0);
            field<s32>(sources, 0x3C) = (s32)&sContextState2->mVertexAttributes[i * 4];
            source = (void*)(sources + 0x3C);
            field<s32>(source, 0x30) = 0;
        } else if (field<s32>(attribute, 0x10) == 0) {
            nngx::setClientVertexSource(i);
        } else {
            nngx::Buffer* vertexBuffers = sBufferState->mVertexBuffers[i];
            if (!vertexBuffers) {
                sContextState2->mIsBufferMissing = true;
                nngx::setClientVertexSource(i);
            } else {
                nngx::BufferStorage* storage2 = vertexBuffers->mStorage;
                nngx::ContextState* sContextState3 = sContextState;
                if (i != 0xC) {
                    s32 boundAttribute = (s32)((u8*)sContextState3 + attributeWords * 8 + 0x3E8);
                    s32 boundSources = (s32)((u8*)sContextState3 + i * 4 + 0x5D0);
                    field<s32>(boundSources, 0x4) = nngx::getPhysicalAddress(field<s32>(boundAttribute, 0x0) + storage2->mAddress);
                    field<s32>(boundSources, 0x3C) = (s32)((u8*)storage2->mSource + field<s32>(boundAttribute, 0x0));
                    s32 type = field<s32>(boundAttribute, 0x8);
                    source = type == 0x1400 || type - 0x1400 == 1 ? (void*)1 : type - 0x1401 == 1 ? (void*)2 : type - 0x1401 == 5 ? (void*)4 : NULL;
                    s32 stride = field<s32>(boundAttribute, 0xC);
                    if (stride == 0) stride = field<s32>(boundAttribute, 0x4) * (s32)source;
                    field<s32>(boundSources, 0x6C) = stride;
                } else {
                    sContextState3->mElementArrayAddress = nngx::getPhysicalAddress(storage2->mAddress);
                    source = storage2->mSource;
                    sContextState3->mElementArraySource = source;
                }
            }
        }
    }
}

void nngx::writeDataToRegister(s32 address, u32 num, void* data)
{
    u32* destination = sCommandPointer;
    u32* bufferEnd = sCommandBufferEnd;
    if (&destination[(num & ~1) + (num >> 7) * 2 + 2] >= bufferEnd) {
        sCommandPointer = bufferEnd;
    } else {
        for (s32 index = 0; (u32)index < num; index += 128) {
            u32* header = &destination[1];
            void* source = (u8*)data + index * 4 + 0x4;
            s32 chunkNum = num - index;
            *destination = field<s32>(data, index * 4);
            if ((u32)chunkNum > 128) chunkNum = 128;
            s32 restNum = chunkNum & ~1;
            destination = &header[1];
            *header = (chunkNum << 0x14) + (s32)(s32)0xFFF00000 | address | 0xF0000;
            while ((restNum & 0xE) != 0) {
                u32* p3 = &destination[1];
                *destination = field<s32>(source, 0x0);
                destination = &destination[2];
                s32 secondWord = field<s32>(source, 0x4);
                restNum -= 2;
                source = (u8*)source + 0x8;
                *p3 = secondWord;
            }
            if ((u32)restNum <= 0x7FFFFFFF) {
                s32 wordIndex = 0;
                s32 blockIndex = wordIndex;
                s32 negativeBlockNum = (s32)(-0xF - restNum + ((u32)(-0xF - restNum >> 0x1F) >> 0x1C)) >> 4;
                while (-negativeBlockNum > blockIndex) {
                    s32 blockSource = (s32)((u8*)source + wordIndex * 4 - 0x4);
                    u32* blockDestination = &destination[wordIndex - 1];
                    s32 i = 8;
                    do {
                        i--;
                        blockDestination[1] = field<s32>(blockSource, 0x4);
                        s32 blockWord = field<s32>(blockSource, 0x8);
                        blockSource += 8;
                        blockDestination[2] = blockWord;
                        blockDestination = &blockDestination[2];
                    } while (i != 0);
                    wordIndex += 16;
                    blockIndex++;
                }
                destination = &destination[negativeBlockNum * -16];
            } else {
                do {
                    s32 distance = (s32)((u8*)destination + -(s32)source);
                    restNum -= 16;
                    if (distance >> 2 > 0 && 16 > distance >> 2) {
                        s32 copiedNum = 0;
                        do {
                            u32* p5 = &destination[1];
                            *destination = field<s32>(source, 0x0);
                            s32 v12 = field<s32>(source, 0x4);
                            copiedNum += 2;
                            destination = &destination[2];
                            source = (u8*)source + 0x8;
                            *p5 = v12;
                        } while (copiedNum < 16);
                    } else {
                        memcpy(destination, source, 64);
                        source = (u8*)source + 0x40;
                        destination = &destination[16];
                    }
                } while (restNum != 0);
            }
        }
        sCommandPointer = destination;
    }
}

void nngx::fillRegisters(s32 address, u32 num, u32 value)
{
    u32* pointer = sCommandPointer;
    u32* bufferEnd = sCommandBufferEnd;
    if (&pointer[(num & ~1) + (num >> 7) * 2 + 2] >= bufferEnd) {
        sCommandPointer = bufferEnd;
        return;
    }
    s32 index = 0;
    if ((s32)num != 0) {
        s32 headerBase = index + (s32)(s32)0xFFF00000;
        do {
            s32 chunkNum = num - index;
            if ((u32)chunkNum > 128) chunkNum = 128;
            *pointer = value;
            s32 pairNum = (u32)chunkNum >> 1;
            pointer[1] = address + index | headerBase + (chunkNum << 0x14) | (s32)0x800F0000;
            pointer = &pointer[2];
            if ((u32)pairNum <= 0x7FFFFFFF) {
                s32 evenNum = pairNum << 1;
                if (evenNum > 0) {
                    u32* destination = &pointer[-1];
                    s32 restPairNum = evenNum >> 1;
                    do {
                        destination[1] = value;
                        restPairNum--;
                        destination[2] = value;
                        destination = &destination[2];
                    } while (restPairNum != 0);
                    pointer = &pointer[pairNum * 2];
                }
            } else {
                do {
                    *pointer = value;
                    pointer[1] = value;
                    pairNum--;
                    pointer = &pointer[2];
                } while (pairNum != 0);
            }
            index += 128;
        } while ((u32)index < num);
    }
    sCommandPointer = pointer;
}

// Finds the innermost child heap that holds the address; a member of sead::Heap.
sead::Heap* sead::findContainHeap(sead::Heap* heap, void* address)
{
    sead::Heap* result = (sead::Heap*)vcall<s32>(heap, 0x3C, (s32)address);
    sead::Heap* containing = result;
    if (containing) {
        sead::CriticalSection* criticalSection = NULL;
        s32 isLockEnabled = field<s32>(heap, 0x6C) & 1;
        if (isLockEnabled != 0) isLockEnabled = 1;
        if (isLockEnabled != 0) {
            criticalSection = (sead::CriticalSection*)((u8*)heap + 0x50);
            ((sead::CriticalSection*)((u8*)heap + 0x50))->lock();
        }
        s32 node = field<s32>(heap, 0x28);
        s32 nodeOffset = field<s32>(heap, 0x30);
        for (;;) {
            sead::Heap* child = (sead::Heap*)(node - nodeOffset);
            if (child == &heap[field<s32>(heap, 0x30) * -1 + 36]) break;
            if (vcall<s32>(child, 0x3C, (s32)address) != 0) {
                sead::Heap* found = sead::findContainHeap(child, address);
                if (criticalSection) criticalSection->unlock();
                result = found;
                return result;
            }
            node = field<s32>(child, nodeOffset + 0x4);
        }
        if (criticalSection) criticalSection->unlock();
        return heap;
    }
    return result;
}

u32* nn::gr::FrameBufferAccess::makeCommand(u32* command, bool addsFlush)
{
    u32* lastCommand;
    if (addsFlush) {
        *command = 1;
        command[2] = 1;
        command[1] = 0xF0111;
        command[3] = 0xF0111 & ~1;
        command = &command[4];
    }
    nn::gr::RenderState* renderState = mRenderState;
    s32 accessHeader = 0x10112 | 0x10112 >> 8;
    if (!renderState->mShadowMap.mIsEnabled) {
        u8 colorMask = renderState->mColorMask;
        *command = colorMask != 0 && (colorMask != 0xF || renderState->mBlend.mIsEnabled || renderState->mLogicOp.mIsEnabled) ? 0xF : 0;
        command[1] = 0x10112;
        u32* accessCommand = &command[2];
        s32 colorWriteMask = mRenderState->mColorMask;
        if (colorWriteMask != 0) colorWriteMask = 0xF;
        *accessCommand = colorWriteMask;
        accessCommand[1] = accessHeader;
        nn::gr::RenderState* state = mRenderState;
        s32 depthReadMask = 0;
        s32 depthWriteMask = depthReadMask;
        if (state->mDepthTest.mIsEnabled) {
            if (state->mDepthTest.mIsWriteEnabled) {
                depthReadMask = 2;
                depthWriteMask = depthReadMask;
            } else if (state->mColorMask != 0) {
                depthReadMask = 2;
            }
        }
        if (state->mStencilTest.mIsEnabled) {
            if (state->mStencilTest.mWriteMask != 0) {
                depthReadMask |= 1;
                depthWriteMask |= 1;
            } else if (state->mColorMask != 0) {
                depthReadMask |= 1;
            }
        }
        accessCommand[2] = depthReadMask;
        accessCommand[3] = accessHeader + 1;
        lastCommand = &accessCommand[5];
        accessCommand[4] = depthWriteMask;
        accessCommand[5] = accessHeader + 2;
    } else {
        *command = 0xF;
        command[1] = 0x10112;
        command[2] = 0xF;
        command[3] = accessHeader;
        command[4] = 0;
        command[5] = accessHeader + 1;
        command[6] = 0;
        command[7] = accessHeader + 2;
        lastCommand = &command[7];
    }
    return &lastCommand[1];
}

u32* nn::gr::Blend::makeCommand(u32* command, bool updatesAccess)
{
    u32* nextCommand;
    bool isEnabled = mIsEnabled;
    command[1] = 0x30100;
    *command = 0xE40100;
    if (!isEnabled) {
        command[2] = 0x1010000;
        command[3] = 0xF0101;
        nextCommand = &command[4];
    } else {
        command[2] = field<s32>(this, 0x1) & 0xFFFFFF | mDstFactorRgb << 0x14 | mSrcFactorAlpha << 0x18 | mDstFactorAlpha << 0x1C;
        command[3] = 0xF0101;
        command[4] = 6;
        command[5] = 0xF0101 ^ 6 >> 1;
        command[6] = field<s32>(this, 0x7) & 0xFFFFFF | mConstantAlpha << 0x18;
        command[7] = 0xF0103;
        nextCommand = &command[8];
    }
    if (!updatesAccess) return nextCommand;
    return mRenderState->mFrameBufferAccess.makeCommand(nextCommand, true);
}

bool nn::fnd::isValidDate(s32* year, s32* month, s32* day)
{
    s32 shiftedMonth = *month;
    s32 shiftedYear = *year;
    s32 day2 = *day;
    if (shiftedMonth < 3) {
        shiftedYear--;
        shiftedMonth += 0xC;
    }
    s32 v = (s32)(((s64)0x51EB851F * shiftedYear) >> 32);
    s32 v2 = (s32)(((s64)0x66666667 * (shiftedMonth * 0x1A + 16)) >> 32);
    s32 dayNum = shiftedYear + ((s32)(shiftedYear + ((u32)(shiftedYear >> 0x1F) >> 0x1E)) >> 2) - ((v >> 5) - (v >> 0x1F)) + ((v >> 7) - (v >> 0x1F)) + ((v2 >> 2) - (v2 >> 0x1F)) + day2;
    s32 v4 = (s32)((join(0, dayNum) + (s64)(s32)(s32)0x92492493 * dayNum) >> 32);
    s32 weekNum = (v4 >> 2) - (v4 >> 0x1F);
    return (u8)(dayNum + (weekNum - (weekNum << 3)));
}

void nn::os::Thread::join()
{
    s32 b10;
    nn::Handle handle;
    if (!mCanFinalize) {
        handle.mValue = mHandle;
        s32 result = nn::svc::WaitSynchronizationN(&b10, &handle, 1, false, -1, -1);
        if ((s32)((u32)result >> 0x1F) != 0) nn::err::handleFailedResult(result);
        mCanFinalize = true;
    }
}

void nn::gxlow::enableInterrupts()
{
    nn::gxlow::unlock();
}

s32 nn::gxlow::unlock()
{
    s32 isStoreFailed;
    s32 lockCount = sGxlowLockCount - 1;
    sGxlowLockCount = lockCount;
    if (lockCount == 0) {
        sGxlowLock.mOwner = 0;
        do {
            s32 counter = ldrex((s32)&sGxlowLock);
            lockCount = -counter;
            isStoreFailed = strex(lockCount, (s32)&sGxlowLock);
        } while (isStoreFailed != 0);
        if (lockCount > 1) return nn::os::arbitrateAddress(sAddressArbiter, (void*)&sGxlowLock, 0, 1);
    }
    return lockCount;
}

void nn::gxlow::disableInterrupts()
{
    nn::gxlow::lock();
}

void nn::gxlow::lock()
{
    s32 counter;
    if (tls() != sGxlowLock.mOwner) {
        s32 isLocked = 0;
        for (;;) {
            counter = ldrex((s32)&sGxlowLock);
            if (counter > 0) {
                s32 isStoreFailed = strex(-counter, (s32)&sGxlowLock);
                if (isStoreFailed != 0) continue;
                break;
            }
            clrex();
        L11:;
            if (isLocked != 0) {
                sGxlowLock.mOwner = tls();
                goto L17;
            }
            sGxlowLock.enterImplWithoutBarrier();
            goto L17;
        }
        isLocked = 1;
        goto L11;
    }
L17:;
    sGxlowLockCount++;
}

nn::fnd::DateTime* nn::fnd::DateTime::fromParameters(nn::fnd::DateTime* dateTime, s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second, s32 millisecond)
{
    nn::fnd::DateTime newDateTime;
    newDateTime.setDate(year, month, day, hour, minute, second, millisecond);
    *dateTime = newDateTime;
    return dateTime;
}

s32 nn::dsp::ipcUnloadComponent(s32* session)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x120000;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}
