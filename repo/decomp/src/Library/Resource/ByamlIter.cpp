#include "Library/Resource/ByamlIter.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/CommandListCallback.hpp"
#include "Library/Nn/CommandRequest.hpp"
#include "Library/Nn/CommandRequestType.hpp"
#include "Library/Nn/Context.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/DisplayBuffer.hpp"
#include "Library/Nn/GxLowRequest.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nn/NngxTextureObject.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/FrameHeapAlloc.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sead/NarcArchiveRes.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Library/Sead/TreeMapNodeColor.hpp"
#include "Library/System/SystemKit.hpp"
#include "Raw.hpp"
#include "Scene/FileLoader.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Sequence/GfxVramPosition.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

extern u8 data_003D94B0[];
extern s32 sNextDisplayBufferId;
extern nngx::Context* sNngxContext;
extern u8 data_00400004[];
extern u8 data_0040001C[];
extern u8 data_0040002C[];
extern u8 data_00400050[];
extern u8 data_00400054[];
extern u8 data_00400400[];
extern u8 data_00400404[];
extern u8 data_00400408[];
extern u8 data_0040040C[];
extern u8 data_00400410[];
extern u8 data_00400414[];
extern u8 data_00400418[];
extern u8 data_0040041C[];
extern u8 data_00400420[];
extern u8 data_00400424[];
extern u8 data_00400428[];
extern u8 data_0040042C[];
extern u8 data_00400430[];
extern u8 data_00400434[];
extern u8 data_00400438[];
extern u8 data_0040043C[];
extern u8 data_00400440[];
extern u8 data_00400444[];
extern u8 data_00400448[];
extern u8 data_0040045C[];
extern u8 data_00400460[];
extern u8 data_00400464[];
extern u8 data_00400468[];
extern u8 data_0040046C[];
extern u8 data_00400470[];
extern u8 data_00400474[];
extern u8 data_00400478[];
extern u8 data_00400494[];
extern u8 data_00400498[];
extern u8 data_0040049C[];
extern u8 data_00400500[];
extern u8 data_00400504[];
extern u8 data_00400508[];
extern u8 data_0040050C[];
extern u8 data_00400510[];
extern u8 data_00400514[];
extern u8 data_00400518[];
extern u8 data_0040051C[];
extern u8 data_00400520[];
extern u8 data_00400524[];
extern u8 data_00400528[];
extern u8 data_0040052C[];
extern u8 data_00400530[];
extern u8 data_00400534[];
extern u8 data_00400538[];
extern u8 data_0040053C[];
extern u8 data_00400540[];
extern u8 data_00400544[];
extern u8 data_00400548[];
extern u8 data_0040055C[];
extern u8 data_00400560[];
extern u8 data_00400564[];
extern u8 data_00400568[];
extern u8 data_0040056C[];
extern u8 data_00400570[];
extern u8 data_00400574[];
extern u8 data_00400578[];
extern u8 data_0040059C[];
extern u8 data_00400C18[];
extern u8 data_00401000[];
extern u8 data_00401080[];
extern u8 data_004010C0[];
extern u8 data_004010D0[];
extern bool sIsNngxInitialized;
extern nngx::DisplayBuffer* sDisplayBuffers[32];
extern s32 sActiveDisplay;
extern nngx::DisplayBuffer* sBoundDisplayBuffers[2];

void nngxGetDisplaybufferParameteri(s32 name, s32* value)
{
    s32 result;
    nngx::DisplayBuffer* displayBuffer = sBoundDisplayBuffers[sActiveDisplay];
    if (displayBuffer) {
        if (name == 0x600) {
            result = displayBuffer->mAddress;
        } else if (name - 0x600 == 1) {
            result = displayBuffer->mFormat;
        } else if (name - 0x601 == 1) {
            result = displayBuffer->mWidth;
        } else {
            if (name - 0x601 != 2) return;
            result = displayBuffer->mHeight;
        }
        *value = result;
    }
}

void nngxDisplaybufferStorage(s32 format, s32 width, s32 height, s32 area)
{
    s32 pixelSize;
    void* p = (void*)(format - 0x8057);
    nngx::DisplayBuffer* displayBuffer = sBoundDisplayBuffers[sActiveDisplay];
    if (format != 0x8057) {
        if (format > 0x8057) {
            if ((u32)(s32)p == (u32)1) {
                pixelSize = 4;
                goto L1D;
            }
            p = (u8*)p + -0xD0B;
            if ((s32)p != 0) return;
        } else {
            p = (void*)(format - 0x8051);
            if ((s32)p == 0) {
                pixelSize = 3;
                goto L1D;
            }
            if ((u32)(s32)p != (u32)5) return;
        }
    }
    pixelSize = 2;
L1D:;
    if (area == 0x10000 || area == 0x20000 || area == 0x30000) {
        u32 oldAddress = displayBuffer->mAddress;
        if ((s32)oldAddress != 0) {
            void* deallocator = sNngxDeallocator;
            if (deallocator) ((void (*)(s32, s32, s32, s32))deallocator)(displayBuffer->mArea, 0x104, displayBuffer->mId, oldAddress);
        }
        void* allocator = sNngxAllocator;
        p = allocator;
        if (allocator) p = (void*)((s32 (*)(s32, s32, s32, s32))allocator)(area, 0x104, displayBuffer->mId, pixelSize * width * height);
        displayBuffer->mAddress = (s32)p;
        displayBuffer->mFormat = format;
        displayBuffer->mWidth = width;
        displayBuffer->mHeight = height;
        displayBuffer->mArea = area;
    }
}

void nngxBindDisplaybuffer(s32 buffer)
{
    s32 newDisplayBuffer;
    s32* bucket = &sDisplayWidths[(buffer & 0x1F)];
    s32 displayBuffer = bucket[41];
    if (displayBuffer != 0) {
        while (field<s32>(displayBuffer, 0x0) != buffer) {
            displayBuffer = field<s32>(displayBuffer, 0x18);
            if (displayBuffer == 0) break;
        }
    }
    if (buffer != 0 && displayBuffer == 0) {
        void* allocator = sNngxAllocator;
        if (!allocator) {
            newDisplayBuffer = 0;
        } else {
            newDisplayBuffer = ((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x1C);
        }
        field<s32>(newDisplayBuffer, 0x0) = 0;
        field<s32>(newDisplayBuffer, 0x4) = 0;
        field<s32>(newDisplayBuffer, 0x8) = 0;
        field<s32>(newDisplayBuffer, 0xC) = 0;
        field<s32>(newDisplayBuffer, 0x10) = 0;
        field<s32>(newDisplayBuffer, 0x14) = 0;
        field<s32>(newDisplayBuffer, 0x18) = 0;
        field<s32>(newDisplayBuffer, 0x0) = buffer;
        displayBuffer = newDisplayBuffer;
        s32 previous = bucket[41];
        if (previous == 0) {
            bucket[41] = displayBuffer;
        } else if ((u32)field<s32>(previous, 0x0) > (u32)buffer) {
            field<s32>(displayBuffer, 0x18) = previous;
            bucket[41] = displayBuffer;
        } else {
            s32 next = field<s32>(previous, 0x18);
            if (next != 0) {
                while ((u32)field<s32>(next, 0x0) <= (u32)buffer) {
                    previous = next;
                    next = field<s32>(next, 0x18);
                    if (next == 0) goto L3B;
                }
                field<s32>(previous, 0x18) = displayBuffer;
                field<s32>(displayBuffer, 0x18) = next;
                if (next != 0) goto L3C;
            }
        L3B:;
            field<s32>(previous, 0x18) = displayBuffer;
        }
    }
L3C:;
    sBoundDisplayBuffers[sActiveDisplay] = (nngx::DisplayBuffer*)displayBuffer;
}

void nngxActiveDisplay(s32 display)
{
    s32 index;
    if (display == 0x400 || display - 0x400 == 1) {
        index = display - 0x400;
    } else {
        if (display - 0x401 != 0xF) return;
        index = 2;
    }
    sActiveDisplay = index;
}

void nngxGenDisplaybuffers(s32 num, s32* buffers)
{
    s32 displayBuffer;
    s32* bucket;
    s32 previous;
    s32 previousId;
    s32 v4;
    s32 next;
    s32 isUsed;
    s32 i = 0;
    if (num > 0) {
    L8:;
        for (;;) {
            void* allocator = sNngxAllocator;
            if (!allocator) {
                displayBuffer = 0;
            } else {
                displayBuffer = ((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x1C);
            }
            field<s32>(displayBuffer, 0x0) = 0;
            field<s32>(displayBuffer, 0x4) = 0;
            field<s32>(displayBuffer, 0x8) = 0;
            field<s32>(displayBuffer, 0xC) = 0;
            field<s32>(displayBuffer, 0x10) = 0;
            field<s32>(displayBuffer, 0x14) = 0;
            field<s32>(displayBuffer, 0x18) = 0;
            s32 id = sNextDisplayBufferId;
            for (;;) {
                bucket = &sDisplayWidths[(id & 0x1F)];
                previous = bucket[41];
                if (previous != 0) {
                    previousId = field<s32>(previous, 0x0);
                    v4 = id;
                    if (previousId != v4) {
                        if ((u32)previousId > (u32)v4) {
                            buffers[i] = id;
                            field<s32>(displayBuffer, 0x0) = id;
                            field<s32>(displayBuffer, 0x18) = (s32)sDisplayBuffers[(id & 0x1F)];
                            goto L30;
                        }
                        next = field<s32>(previous, 0x18);
                        isUsed = 0;
                        if (next != 0) {
                            do {
                                s32 nextId = field<s32>(next, 0x0);
                                s32 v8 = id;
                                if (nextId == v8) {
                                    isUsed = 1;
                                    break;
                                }
                                if ((u32)nextId > (u32)v8) {
                                    buffers[i] = id;
                                    field<s32>(displayBuffer, 0x0) = id;
                                    field<s32>(previous, 0x18) = displayBuffer;
                                    field<s32>(displayBuffer, 0x18) = next;
                                    goto L50;
                                }
                                previous = next;
                                next = field<s32>(next, 0x18);
                            } while (next != 0);
                            if (0 != 0) goto L50;
                            if (isUsed != 0) goto L56;
                            break;
                        }
                    L4C:;
                        field<s32>(previous, 0x18) = displayBuffer;
                        field<s32>(displayBuffer, 0x0) = id;
                        field<s32>(displayBuffer, 0x18) = 0;
                        buffers[i] = id;
                        goto L50;
                    }
                L56:;
                    id++;
                    continue;
                }
                buffers[i] = id;
                field<s32>(displayBuffer, 0x0) = id;
                bucket = &sDisplayWidths[(id & 0x1F)];
                field<s32>(displayBuffer, 0x18) = 0;
            L30:;
                bucket[41] = displayBuffer;
            L50:;
                i++;
                sNextDisplayBufferId = id + 1;
                if (i < num) goto L8;
                return;
            }
            if (next == 0) goto L4C;
            displayBuffer = ((s64 (*)())&abort)();
            goto L4C;
        }
    }
}

void nngxCmdlistStorage(s32 bufferSize, s32 requestNum)
{
    nngx::CommandList* commandList = sBoundCommandList;
    if (commandList) {
        u8* oldBuffer = commandList->mBuffer;
        if (oldBuffer) {
            void* deallocator = sNngxDeallocator;
            if (deallocator) ((void (*)(s32, s32, s32, s32))deallocator)(0x10000, 0x105, commandList->mId, (s32)oldBuffer);
        }
        commandList->mUsedBufferSize = 0;
        commandList->mBufferSize = bufferSize;
        commandList->mMaxRequestNum = requestNum;
        commandList->mRequestNum = 0;
        commandList->mRunBufferSize = 0;
        commandList->mRunRequestNum = 0;
        commandList->mStartedRequestNum = 0;
        void* allocator = sNngxAllocator;
        void* newBuffer = allocator;
        if (allocator) newBuffer = (void*)((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x105, commandList->mId, bufferSize + (requestNum * 7 << 2));
        commandList->mBuffer = (u8*)newBuffer;
        commandList->mRequests = (nngx::CommandRequest*)((u8*)newBuffer + bufferSize);
        __aeabi_memclr((u8*)newBuffer + bufferSize, requestNum * 7 << 2);
        u8* buffer2 = commandList->mBuffer;
        sCommandPointer = (u32*)buffer2;
        sCommandBufferEnd = (u32*)&buffer2[commandList->mBufferSize];
    }
}

void nngxBindCmdlist(s32 list)
{
    s32 newCommandList;
    s32* bucket = &sDisplayWidths[(list & 0x1F)];
    s32 commandList = bucket[7];
    if (commandList != 0) {
        while (field<s32>(commandList, 0x0) != list) {
            commandList = field<s32>(commandList, 0x38);
            if (commandList == 0) goto L11;
        }
        if (commandList != 0) goto L41;
    }
L11:;
    if (list != 0) {
        void* allocator = sNngxAllocator;
        if (!allocator) {
            newCommandList = 0;
        } else {
            newCommandList = ((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x3C);
        }
        field<s32>(newCommandList, 0x0) = 0;
        field<s32>(newCommandList, 0x4) = 0;
        field<s32>(newCommandList, 0x8) = 0;
        field<s32>(newCommandList, 0xC) = 0;
        field<s32>(newCommandList, 0x10) = 0;
        field<s32>(newCommandList, 0x14) = 0;
        field<s32>(newCommandList, 0x18) = 0;
        field<s32>(newCommandList, 0x1C) = 0;
        field<s32>(newCommandList, 0x20) = 0;
        field<s32>(newCommandList, 0x24) = 0;
        field<s32>(newCommandList, 0x28) = 0;
        field<s32>(newCommandList, 0x2C) = 0;
        field<s32>(newCommandList, 0x30) = 0;
        field<s32>(newCommandList, 0x34) = 0;
        field<s32>(newCommandList, 0x38) = 0;
        field<s32>(newCommandList, 0x2C) = 0x300;
        field<s32>(newCommandList, 0x0) = list;
        commandList = newCommandList;
        s32 previous = bucket[7];
        if (previous == 0) {
            bucket[7] = commandList;
        } else if ((u32)field<s32>(previous, 0x0) > (u32)list) {
            field<s32>(commandList, 0x38) = previous;
            bucket[7] = commandList;
        } else {
            s32 next = field<s32>(previous, 0x38);
            if (next != 0) {
                while ((u32)field<s32>(next, 0x0) <= (u32)list) {
                    previous = next;
                    next = field<s32>(next, 0x38);
                    if (next == 0) goto L40;
                }
                field<s32>(previous, 0x38) = commandList;
                field<s32>(commandList, 0x38) = next;
                if (next != 0) goto L41;
            }
        L40:;
            field<s32>(previous, 0x38) = commandList;
        }
    }
L41:;
    nngx::CommandList* oldCommandList = sBoundCommandList;
    if (oldCommandList) oldCommandList->mUsedBufferSize = (s32)((u8*)sCommandPointer + -(s32)oldCommandList->mBuffer);
    sBoundCommandList = (nngx::CommandList*)commandList;
    if (commandList != 0) {
        s32 buffer = field<s32>(commandList, 0x4);
        if (buffer != 0) {
            sCommandPointer = (u32*)(field<s32>(commandList, 0xC) + buffer);
            sCommandBufferEnd = (u32*)(field<s32>(commandList, 0x8) + buffer);
            return;
        }
    }
    sCommandBufferEnd = NULL;
    sCommandPointer = NULL;
}

void nngxGenCmdlists(s32 num, s32* lists)
{
    s32 v;
    s32* bucket;
    s32 previous;
    s32 previousId;
    s32 v5;
    s32 next;
    s32 isUsed;
    s32 i = 0;
    if (num > 0) {
    L8:;
        for (;;) {
            void* allocator = sNngxAllocator;
            if (!allocator) {
                v = 0;
            } else {
                v = ((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x3C);
            }
            field<s32>(v, 0x0) = 0;
            field<s32>(v, 0x4) = 0;
            field<s32>(v, 0x8) = 0;
            field<s32>(v, 0xC) = 0;
            field<s32>(v, 0x10) = 0;
            field<s32>(v, 0x14) = 0;
            field<s32>(v, 0x18) = 0;
            field<s32>(v, 0x1C) = 0;
            field<s32>(v, 0x20) = 0;
            field<s32>(v, 0x24) = 0;
            field<s32>(v, 0x28) = 0;
            field<s32>(v, 0x2C) = 0;
            field<s32>(v, 0x30) = 0;
            field<s32>(v, 0x34) = 0;
            field<s32>(v, 0x38) = 0;
            s32 commandList = v;
            field<s32>(commandList, 0x2C) = 0x300;
            s32 id = sNextCommandListId;
            for (;;) {
                bucket = &sDisplayWidths[(id & 0x1F)];
                previous = bucket[7];
                if (previous != 0) {
                    previousId = field<s32>(previous, 0x0);
                    v5 = id;
                    if (previousId != v5) {
                        if ((u32)previousId > (u32)v5) {
                            lists[i] = id;
                            field<s32>(commandList, 0x0) = id;
                            field<s32>(commandList, 0x38) = (s32)sCommandLists[(id & 0x1F)];
                            goto L34;
                        }
                        next = field<s32>(previous, 0x38);
                        isUsed = 0;
                        if (next != 0) {
                            do {
                                s32 nextId = field<s32>(next, 0x0);
                                s32 v9 = id;
                                if (nextId == v9) {
                                    isUsed = 1;
                                    break;
                                }
                                if ((u32)nextId > (u32)v9) {
                                    lists[i] = id;
                                    field<s32>(commandList, 0x0) = id;
                                    field<s32>(previous, 0x38) = commandList;
                                    field<s32>(commandList, 0x38) = next;
                                    goto L54;
                                }
                                previous = next;
                                next = field<s32>(next, 0x38);
                            } while (next != 0);
                            if (0 != 0) goto L54;
                            if (isUsed != 0) goto L5A;
                            break;
                        }
                    L50:;
                        field<s32>(previous, 0x38) = commandList;
                        field<s32>(commandList, 0x0) = id;
                        field<s32>(commandList, 0x38) = 0;
                        lists[i] = id;
                        goto L54;
                    }
                L5A:;
                    id++;
                    continue;
                }
                lists[i] = id;
                field<s32>(commandList, 0x0) = id;
                bucket = &sDisplayWidths[(id & 0x1F)];
                field<s32>(commandList, 0x38) = 0;
            L34:;
                bucket[7] = commandList;
            L54:;
                i++;
                sNextCommandListId = id + 1;
                if (i < num) goto L8;
                return;
            }
            if (next == 0) goto L50;
            commandList = ((s64 (*)())&abort)();
            goto L50;
        }
    }
}

s32 nngxInitialize(void* allocator, void* deallocator)
{
    s32 mask[1];
    s32 value[1];
    s32 commandListId;
    s32 newBuffer;
    s32 bufferBegin;
    s32 v24;
    s32 isFirst;
    s32 context;
    s32 v;
    nngx::CommandList* sBoundCommandList2;
    void* sNngxAllocator3;
    nngx::CommandRequest* commandRequest;
    s32 transferBuffer;
    s32 transferFlags;
    nngx::CommandList* sBoundCommandList3;
    s32 commandList;
    void* sNngxDeallocator3;
    nngx::CommandList* sRunningCommandList2;
    s32 oldBuffer;
    void* sNngxDeallocator2;
    void* sNngxAllocator2;
L0_0:;
    if (allocator) goto L5_1;
    goto L6;
L5_1:;
    commandListId = 1;
    if (!deallocator) goto LC;
    goto L8;
L6:;
    commandListId = 1;
    if (!allocator) goto LC;
L8:;
    v = (s32)sDisplayWidths;
    if (field<u8>(v, 0x10) == 0) goto LF;
    goto LC;
LF:;
    __aeabi_memclr((void*)sDisplayWidths, 0x180);
    field<s32>(v, 0x0) = 0xF0;
    field<s32>(v, 0x8) = 0x190;
    field<s32>(v, 0x4) = 0xF0;
    field<s32>(v, 0xC) = 0x140;
    sNngxAllocator = allocator;
    sNngxDeallocator = deallocator;
    sNextDisplayBufferId = 1;
    sNextCommandListId = 1;
    field<s32>(v, 0x164) = 0x700;
    context = ((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x2FDC);
    sNngxContext = (nngx::Context*)context;
    if (context == 0 || nngx::initializeContextState((void*)context) < 0 || nngx::initializeFrameBufferState((nngx::FrameBufferState*)(context + 0x758)) < 0 || nngx::initializeBufferState((void*)(context + 0x768)) < 0 || nngx::initializeProgramState((void*)(context + 0xFAC)) < 0 || nngx::initializeTextureState((void*)(context + 0x2720)) < 0) goto L2FF;
L49:;
    glGetError();
    nngxBindCmdlist(commandListId);
    commandList = field<s32>(v, 0x9C);
    if (commandList == 0) goto L79;
L52:;
    oldBuffer = field<s32>(commandList, 0x4);
    if (oldBuffer != 0) goto L55_1;
    goto L5C;
L55_1:;
    sNngxDeallocator2 = sNngxDeallocator;
    if (!sNngxDeallocator2) goto L5C;
L58:;
    ((void (*)(s32, s32, s32, s32))sNngxDeallocator2)(0x10000, 0x105, field<s32>(commandList, 0x0), oldBuffer);
L5C:;
    field<s32>(commandList, 0x1C) = 16;
    field<s32>(commandList, 0xC) = 0;
    field<s32>(commandList, 0x8) = 0x10000;
    field<s32>(commandList, 0x20) = 0;
    field<s32>(commandList, 0x10) = 0;
    field<s32>(commandList, 0x28) = 0;
    field<s32>(commandList, 0x24) = 0;
    sNngxAllocator2 = sNngxAllocator;
    if (!sNngxAllocator2) goto L66_1;
    goto L68;
L66_1:;
    newBuffer = 0;
    goto L6D;
L68:;
    newBuffer = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x105, field<s32>(commandList, 0x0), 0x101C0);
L6D:;
    field<s32>(commandList, 0x4) = newBuffer;
    field<s32>(commandList, 0x18) = newBuffer + 0x10000;
    __aeabi_memclr((void*)(newBuffer + 0x10000), 0x1C0);
    bufferBegin = field<s32>(commandList, 0x4);
    sCommandPointer = (u32*)bufferBegin;
    sCommandBufferEnd = (u32*)(bufferBegin + field<s32>(commandList, 0x8));
L79:;
    v24 = field<s32>(v, 0x9C);
    if (v24 != 0) goto L7B_1;
    goto L7D;
L7B_1:;
    field<s32>(v24, 0x2C) = 0x300;
L7D:;
    if (glGetError() != 0 || nngx::initializeDirtyFlags((s32*)(context + 0x2FCC)) < 0) goto L2FF;
L87:;
    nn::gxlow::initialize();
    isFirst = nn::gxlow::isFirstInitialized();
    sMaxPendingRequestNum = func_00107C0C();
    nn::gxlow::setInterruptCallback((void*)&nngx::onMemoryFill0Done, 0);
    nn::gxlow::setInterruptCallback((void*)&nngx::onMemoryFill1Done, 1);
    nn::gxlow::setInterruptCallback((void*)&nngx::onUpperVBlank, 2);
    nn::gxlow::setInterruptCallback((void*)&nngx::onLowerVBlank, 3);
    nn::gxlow::setInterruptCallback((void*)&nngx::onDisplayTransferDone, 4);
    nn::gxlow::setInterruptCallback((void*)&nngx::onDrawDone, 5);
    nn::gxlow::setInterruptCallback((void*)&nngx::onDmaDone, 6);
    if (isFirst == 0) goto L229;
LA8:;
    field<s32>(value, 0x0) = 0;
    nngx::writeHwRegs((s32)data_00401000, value, 4);
    field<s32>(value, 0x0) = 0x12345678;
    nngx::writeHwRegs((s32)data_00401080, value, 4);
    field<s32>(value, 0x0) = -0x10;
    nngx::writeHwRegs((s32)data_004010C0, value, 4);
    field<s32>(value, 0x0) = 1;
    nngx::writeHwRegs((s32)data_004010D0, value, 4);
    field<s32>(value, 0x0) = 0x1C2;
    nngx::writeHwRegs((s32)data_00400400, value, 4);
    field<s32>(value, 0x0) = 0xD1;
    nngx::writeHwRegs((s32)data_00400404, value, 4);
    field<s32>(value, 0x0) = 0x1C1;
    nngx::writeHwRegs((s32)data_00400408, value, 4);
    field<s32>(value, 0x0) = 0x1C1;
    nngx::writeHwRegs((s32)data_0040040C, value, 4);
    field<s32>(value, 0x0) = 0;
    nngx::writeHwRegs((s32)data_00400410, value, 4);
    field<s32>(value, 0x0) = 0xCF;
    nngx::writeHwRegs((s32)data_00400414, value, 4);
    field<s32>(value, 0x0) = 0xD1;
    nngx::writeHwRegs((s32)data_00400418, value, 4);
    field<s32>(value, 0x0) = 0x1C501C1;
    nngx::writeHwRegs((s32)data_0040041C, value, 4);
    field<s32>(value, 0x0) = 0x10000;
    nngx::writeHwRegs((s32)data_00400420, value, 4);
    field<s32>(value, 0x0) = 0x19D;
    nngx::writeHwRegs((s32)data_00400424, value, 4);
    field<s32>(value, 0x0) = 2;
    nngx::writeHwRegs((s32)data_00400428, value, 4);
    field<s32>(value, 0x0) = 0x192;
    nngx::writeHwRegs((s32)data_0040042C, value, 4);
    field<s32>(value, 0x0) = 0x192;
    nngx::writeHwRegs((s32)data_00400430, value, 4);
    field<s32>(value, 0x0) = 0x192;
    nngx::writeHwRegs((s32)data_00400434, value, 4);
    field<s32>(value, 0x0) = 1;
    nngx::writeHwRegs((s32)data_00400438, value, 4);
    field<s32>(value, 0x0) = 2;
    nngx::writeHwRegs((s32)data_0040043C, value, 4);
    field<s32>(value, 0x0) = 0x1960192;
    nngx::writeHwRegs((s32)data_00400440, value, 4);
    field<s32>(value, 0x0) = 0;
    nngx::writeHwRegs((s32)data_00400444, value, 4);
    field<s32>(value, 0x0) = 0;
    nngx::writeHwRegs((s32)data_00400448, value, 4);
    field<s32>(value, 0x0) = 0x19000F0;
    nngx::writeHwRegs((s32)data_0040045C, value, 4);
    field<s32>(value, 0x0) = 0x1C100D1;
    nngx::writeHwRegs((s32)data_00400460, value, 4);
    field<s32>(value, 0x0) = 0x1920002;
    nngx::writeHwRegs((s32)data_00400464, value, 4);
    field<s32>(value, 0x0) = 0x80340;
    nngx::writeHwRegs((s32)data_00400470, value, 4);
    field<s32>(value, 0x0) = 0;
    nngx::writeHwRegs((s32)data_0040049C, value, 4);
    field<s32>(value, 0x0) = 0x1C2;
    nngx::writeHwRegs((s32)data_00400500, value, 4);
    field<s32>(value, 0x0) = 0xD1;
    nngx::writeHwRegs((s32)data_00400504, value, 4);
    field<s32>(value, 0x0) = 0x1C1;
    nngx::writeHwRegs((s32)data_00400508, value, 4);
    field<s32>(value, 0x0) = 0x1C1;
    nngx::writeHwRegs((s32)data_0040050C, value, 4);
    field<s32>(value, 0x0) = 0xCD;
    nngx::writeHwRegs((s32)data_00400510, value, 4);
    field<s32>(value, 0x0) = 0xCF;
    nngx::writeHwRegs((s32)data_00400514, value, 4);
    field<s32>(value, 0x0) = 0xD1;
    nngx::writeHwRegs((s32)data_00400518, value, 4);
    field<s32>(value, 0x0) = 0x1C501C1;
    nngx::writeHwRegs((s32)data_0040051C, value, 4);
    field<s32>(value, 0x0) = 0x10000;
    nngx::writeHwRegs((s32)data_00400520, value, 4);
    field<s32>(value, 0x0) = 0x19D;
    nngx::writeHwRegs((s32)data_00400524, value, 4);
    v = 0x52;
    field<s32>(value, 0x0) = v;
    nngx::writeHwRegs((s32)data_00400528, value, 4);
    field<s32>(value, 0x0) = 0x192;
    nngx::writeHwRegs((s32)data_0040052C, value, 4);
    field<s32>(value, 0x0) = 0x192;
    nngx::writeHwRegs((s32)data_00400530, value, 4);
    field<s32>(value, 0x0) = 0x4F;
    nngx::writeHwRegs((s32)data_00400534, value, 4);
    field<s32>(value, 0x0) = 0x50;
    nngx::writeHwRegs((s32)data_00400538, value, 4);
    field<s32>(value, 0x0) = v;
    nngx::writeHwRegs((s32)data_0040053C, value, 4);
    field<s32>(value, 0x0) = 0x1980194;
    nngx::writeHwRegs((s32)data_00400540, value, 4);
    field<s32>(value, 0x0) = 0;
    nngx::writeHwRegs((s32)data_00400544, value, 4);
    field<s32>(value, 0x0) = 0x11;
    nngx::writeHwRegs((s32)data_00400548, value, 4);
    field<s32>(value, 0x0) = 0x14000F0;
    nngx::writeHwRegs((s32)data_0040055C, value, 4);
    field<s32>(value, 0x0) = 0x1C100D1;
    nngx::writeHwRegs((s32)data_00400560, value, 4);
    field<s32>(value, 0x0) = v | 0x1920000;
    nngx::writeHwRegs((s32)data_00400564, value, 4);
    field<s32>(value, 0x0) = 0x80300;
    nngx::writeHwRegs((s32)data_00400570, value, 4);
    field<s32>(value, 0x0) = 0;
    nngx::writeHwRegs((s32)data_0040059C, value, 4);
    field<s32>(value, 0x0) = 0x18300000;
    nngx::writeHwRegs((s32)data_00400468, value, 4);
    field<s32>(value, 0x0) = 0x18300000;
    nngx::writeHwRegs((s32)data_0040046C, value, 4);
    field<s32>(value, 0x0) = 0x18300000;
    nngx::writeHwRegs((s32)data_00400568, value, 4);
    field<s32>(value, 0x0) = 0x18300000;
    nngx::writeHwRegs((s32)data_0040056C, value, 4);
    field<s32>(value, 0x0) = 0x18300000;
    nngx::writeHwRegs((s32)data_00400494, value, 4);
    field<s32>(value, 0x0) = 0x18300000;
    nngx::writeHwRegs((s32)data_00400498, value, 4);
    field<s32>(value, 0x0) = 1;
    nngx::writeHwRegs((s32)data_00400478, value, 4);
    field<s32>(value, 0x0) = 1;
    nngx::writeHwRegs((s32)data_00400578, value, 4);
    field<s32>(mask, 0x0) = 0xFF00;
    field<s32>(value, 0x0) = 0;
    nn::gxlow::writeHwRegsWithMask((s32)data_00400C18, value, mask, 4);
    field<s32>(value, 0x0) = 0x70100;
    nngx::writeHwRegs((s32)data_00400004, value, 4);
    field<s32>(value, 0x0) = 0;
    field<s32>(mask, 0x0) = 0xFF;
    nn::gxlow::writeHwRegsWithMask((s32)data_0040001C, value, mask, 4);
    field<s32>(value, 0x0) = 0;
    field<s32>(mask, 0x0) = 0xFF;
    nn::gxlow::writeHwRegsWithMask((s32)data_0040002C, value, mask, 4);
    field<s32>(value, 0x0) = 0x22221200;
    nngx::writeHwRegs((s32)data_00400050, value, 4);
    field<s32>(value, 0x0) = v | 0xFF0;
    field<s32>(mask, 0x0) = 0xFF | (v | 0xFF0) << 4;
    nn::gxlow::writeHwRegsWithMask((s32)data_00400054, value, mask, 4);
    field<s32>(value, 0x0) = 0x10501;
    nngx::writeHwRegs((s32)data_00400474, value, 4);
    field<s32>(value, 0x0) = 0x10501;
    nngx::writeHwRegs((s32)data_00400574, value, 4);
L229:;
    nngxSplitDrawCmdlist();
    sBoundCommandList2 = sBoundCommandList;
    if (isFirst == 0) goto L25D;
L22F:;
    commandRequest = &sBoundCommandList2->mRequests[sBoundCommandList2->mRequestNum];
    commandRequest->mType = cCommandRequestType_DisplayTransfer;
    commandRequest->mArgs[4] = commandRequest->mArgs[4] & ~7 | 4;
    commandRequest->mArgs[0] = (s32)nn::gxlow::getVramEndAddress(0x30000) - 0x7FFF;
    sNngxAllocator3 = sNngxAllocator;
    if (!sNngxAllocator3) goto L240_1;
    goto L242;
L240_1:;
    transferBuffer = 0;
    goto L247;
L242:;
    transferBuffer = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator3)(0x10000, 0x100, 0, 0x8010);
L247:;
    v = transferBuffer;
    if (v == 0) goto L2FF;
    goto L249;
L2FF:;
    nngxDeleteCmdlists(1, &commandListId);
    return 0;
L249:;
    commandRequest->mArgs[1] = v;
    if ((v & 0xF) == 0) goto L250;
L24C:;
    commandRequest->mArgs[1] = v + (16 - (v & 0xF));
L250:;
    transferFlags = commandRequest->mArgs[4];
    field<u16>(commandRequest, 0xC) = 128;
    field<u16>(commandRequest, 0xE) = 128;
    field<u16>(commandRequest, 0x10) = 128;
    field<u16>(commandRequest, 0x12) = 128;
    commandRequest->mArgs[4] = transferFlags & (-0xFF9) | 32;
    sBoundCommandList2->mRequestNum++;
L25D:;
    sBoundCommandList3 = sBoundCommandList;
    if (!sBoundCommandList3) goto L274;
L260:;
    if (sIsCommandListBusy) goto L277;
L263:;
    sRunningCommandList = sBoundCommandList3;
    sIsCommandListRunning = true;
    if (sBoundCommandList3->mRunRequestNum >= sBoundCommandList3->mRequestNum) goto L2DC;
L269:;
    sIsCommandListBusy = true;
    if (sBoundCommandList3->mRunMode != 0x300) goto L277;
L26D:;
    nn::gxlow::disableInterrupts();
    nngx::runNextRequest();
    nn::gxlow::enableInterrupts();
L274:;
    if (!sIsCommandListBusy) goto L2DC;
    goto L277;
L2DC:;
    if (isFirst != 0) goto L2DD_1;
    goto L2E5;
L2DD_1:;
    sNngxDeallocator3 = sNngxDeallocator;
    if (!sNngxDeallocator3) goto L2E5;
L2E0:;
    ((void (*)(s32, s32, s32, s32))sNngxDeallocator3)(0x10000, 0x100, 0, v);
L2E5:;
    sRunningCommandList2 = sRunningCommandList;
    if (!sRunningCommandList2) goto L2F6;
L2E8:;
    nn::gxlow::disableInterrupts();
    if (!sIsCommandListBusy) goto L2EB_1;
    goto L2ED;
L2EB_1:;
    sIsCommandListRunning = false;
    goto L2F4;
L2ED:;
    field<u8>(sRunningCommandList2->mRequests, sRunningCommandList2->mStartedRequestNum * 28 - 0x1A) = 1;
    sIsCommandListStopped = true;
L2F4:;
    nn::gxlow::enableInterrupts();
L2F6:;
    nngxBindCmdlist(0);
    nngxDeleteCmdlists(1, &commandListId);
    sIsNngxInitialized = true;
    return 1;
L277:;
    nn::gxlow::waitInterrupt();
    goto L274;
LC:;
    return 0;
}

al::ByamlIter::ByamlIter(u8* data)
{
    mHeader = (al::ByamlHeader*)data;
    mRootNode = NULL;
    if (data) {
        if (!al::isValidByaml(data)) {
            mHeader = NULL;
            mRootNode = NULL;
            return;
        }
        al::ByamlHeader* header = mHeader;
        s32 rootOffset = header->mRootOffset;
        if (rootOffset != 0) mRootNode = (u8*)((u8*)header + rootOffset);
    }
}

u8* al::Resource::getByml(const sead::SafeString& name)
{
    sead::FormatFixedSafeString<128> fileName("%s.byml", name.cstr());
    sead::NarcArchiveRes* archive = mArchive;
    return (u8*)archive->getFileImpl_(fileName, NULL);
}

al::Resource* al::ResourceSystem::findResourceCore(const sead::SafeString& name, al::ResourceCategoryIter* categoryIter)
{
    s32 nameLetter;
    s32 keyLetter;
    void** value;
    s32 i = 0;
    if (mCategories.mSize != 0) {
        for (;;) {
            s32 capacity = mCategories.mCapacity;
            s32 bufferIndex = mCategories.mHead + i;
            if (capacity <= bufferIndex) bufferIndex -= capacity;
            sead::StrTreeMapNode* root = mCategories.mBuffer[bufferIndex]->unk90.mRoot;
            if (root) {
            L12:;
                for (;;) {
                    vcall<void>(&name, 0x8);
                    const char* nameString = name.cstr();
                    const char* keyString = root->mKey.cstr();
                    if (nameString == keyString) break;
                    const char* stringTop = name.mStringTop;
                    s32 j = 0;
                    for (;;) {
                        nameLetter = (s8)stringTop[j];
                        if (nameLetter == 0 && keyString[j] == 0) goto L35;
                        if (nameLetter == 0) break;
                        keyLetter = (s8)keyString[j];
                        if (keyLetter != 0) {
                            if (nameLetter < keyLetter) break;
                            if (nameLetter <= keyLetter) {
                                j++;
                                if (0xFFFF > j) continue;
                                goto L35;
                            }
                        }
                        root = root->mRight;
                    L3C:;
                        if (root) goto L12;
                        goto L3E;
                    }
                    root = root->mLeft;
                    goto L3C;
                }
            L35:;
                if (!root) goto L48;
                value = &root->mValue;
                goto L3F;
            }
        L3E:;
            value = NULL;
        L3F:;
            if (value) break;
        L48:;
            s32 size = mCategories.mSize;
            i++;
            if (this == this && i == size) return NULL;
        }
        if (categoryIter) {
            categoryIter->mBuffer = &mCategories;
            categoryIter->mIndex = i;
        }
        return (al::Resource*)*value;
    }
    return NULL;
}

bool al::isExistArchive(const sead::SafeString& path)
{
    sead::FormatFixedSafeString<256> archivePath("%s.szs", path.cstr());
    return alProjectInterface::getSystemKit()->mFileLoader->isExistFile(archivePath, NULL);
}

void al::addResourceCategory(const sead::SafeString& name, s32 num, sead::Heap* heap)
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mResourceSystem->addCategory(name, num, heap);
}

void* al::ResourceSystem::addCategory(const sead::SafeString& name, s32 num, sead::Heap* heap)
{
    al::ResourceCategoryIter resourceCategoryIter;
    s32 heapValue;
    void* category;
    al::findResourceCategory(&resourceCategoryIter, this, name);
    s32 index = resourceCategoryIter.mIndex;
    al::ResourceCategoryBuffer* buffer = resourceCategoryIter.mBuffer;
    if (index != mCategories.mSize || (s32)buffer != (s32)this) {
        s32 capacity2 = buffer->mCapacity;
        al::ResourceCategory** buffer2 = buffer->mBuffer;
        s32 categoryIndex = buffer->mHead + index;
        if (capacity2 <= categoryIndex) categoryIndex -= capacity2;
        return buffer2[categoryIndex];
    }
    if (!heap) {
        heapValue = 1;
    } else {
        heapValue = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    sead::Heap* previousHeap = (sead::Heap*)heapValue;
    void* memory = operator new(0xA4);
    if (!memory) {
        category = NULL;
    } else {
        field<s32>(memory, 0x4) = (s32)((u8*)memory + 0xC);
        field<s32>(memory, 0x8) = 128;
        category = memory;
        field<u8>(field<s32>(memory, 0x4), 0x7F) = 0;
        field<u8>(field<s32>(memory, 0x4), 0x0) = 0;
        field<s32>(memory, 0x90) = 0;
        field<s32>(memory, 0x0) = (s32)data_003D9CBC;
        field<s32>(memory, 0x94) = 0;
        field<s32>(memory, 0x98) = 0;
        field<s32>(memory, 0x9C) = 0;
        field<s32>(memory, 0xA0) = 0;
    }
    ((sead::BufferedSafeString*)category)->copy(name);
    field<s32>(category, 0x8C) = (s32)heap;
    s32 resourceMap = (s32)((u8*)category + 0x90);
    if (num > 0) {
        void* nodes = allocFromHeap(num * 0xA4, NULL, 4);
        if (nodes) {
            field<s32>(resourceMap, 0x10) = num;
            field<s32>(resourceMap, 0x4) = (s32)nodes;
            if (num - 1 > 0) {
                s32 nodeOffset = 0;
                s32 restNum = num - 1;
                do {
                    restNum--;
                    field<s32>(nodes, nodeOffset * 4) = (s32)((u8*)nodes + nodeOffset * 4 + 0xA4);
                    nodeOffset += 0x29;
                } while (restNum != 0);
            }
            field<s32>(nodes, num * 164 - 0xA4) = 0;
            field<s32>(resourceMap, 0x8) = (s32)nodes;
        }
    }
    s32 size = mCategories.mSize;
    s32 capacity = mCategories.mCapacity;
    if (size < capacity) {
        mCategories.mSize = size + 1;
        s32 bufferIndex = size + mCategories.mHead;
        if (bufferIndex >= capacity) bufferIndex -= capacity;
        mCategories.mBuffer[bufferIndex] = (al::ResourceCategory*)category;
    }
    if ((u32)(s32)previousHeap != (u32)1) sHeapMgr->setCurrentHeap(previousHeap);
    return category;
}

al::Resource* al::ResourceSystem::createResource(const sead::SafeString& name, al::ResourceCategory* category)
{
    sead::Heap* previousHeap = category->mHeap ? sHeapMgr->setCurrentHeap(category->mHeap) : (sead::Heap*)1; // 1: nothing to put back
    al::Resource* resource = new al::Resource(name);
    sead::StrTreeMap* map = &category->unk90;
    if (map->mNodeNum >= map->mMaxNodeNum) {
        sead::StrTreeMapNode* existingNode = map->findNode_(map->mRoot, name);
        void** value = existingNode ? &existingNode->mValue : NULL;
        if (value) *value = resource;
    } else {
        sead::StrTreeMapNode* node = map->mFreeNodes;
        if (node) {
            map->mFreeNodes = (sead::StrTreeMapNode*)node->unk0;
            node->mLeft = NULL;
            new (&node->mKey) sead::SafeString(&cEmptyString[0]);
            node->mRight = NULL;
            node->mColor = cTreeMapNodeColor_Red;
            node->unk0 = (S_001072F0__0*)data_003D94B0;
            node->mMap = map;
            node->mValue = resource;
            sead::BufferedSafeString key((char*)node->mKeyBuffer, 0x81);
            key.copy(name);
            node->mKey.mStringTop = key.mStringTop;
        }
        map->mNodeNum++;
        map->mRoot = map->insert(map->mRoot, node);
        map->mRoot->mColor = cTreeMapNodeColor_Black;
    }
    al::ByamlIter graphicsInfo;
    if (mCategoryTable) {
        for (s32 i = 0; i < mCategoryTable->getSize(); i++) {
            al::ByamlIter categoryIter;
            if (!mCategoryTable->tryGetIterByIndex(&categoryIter, i)) continue;
            al::ByamlIter infoList;
            if (!categoryIter.tryGetIterByKey(&infoList, "GraphicsInfo")) continue;
            for (s32 j = 0; j < infoList.getSize(); j++) {
                infoList.tryGetIterByIndex(&graphicsInfo, j);
                const char* archiveName = NULL;
                graphicsInfo.tryGetStringByKey(&archiveName, "Arc");
                if (al::isEqualString(name, sead::SafeString(archiveName))) {
                    resource->setGraphicsInfo(graphicsInfo);
                    goto found;
                }
            }
        }
    }
found:
    if ((s32)previousHeap != 1) sHeapMgr->setCurrentHeap(previousHeap);
    return resource;
}

void al::makeLocalizedArchivePath(sead::BufferedSafeString* out, const sead::SafeString& archiveName)
{
    const char* p = archiveName.cstr();
    out->format("LocalizedData/%s/%s", al::getLanguageName(), p);
}

bool al::ByamlIter::tryGetStringByIndex(const char**out, s32 index)
{
    al::ByamlData byamlData;
    al::ByamlStringTableIter byamlStringTableIter;
    bool isFound = getByamlDataByIndex(&byamlData, index);
    if (isFound) {
        if (byamlData.mType != 0xA0) {
            isFound = false;
        } else {
            al::ByamlHeader* header = mHeader;
            byamlStringTableIter.mTable = (u32*)((u8*)header + header->mStringTableOffset);
            *out = byamlStringTableIter.getString(byamlData.mValue);
            isFound = true;
        }
    }
    return isFound;
}

bool al::ByamlIter::tryGetBoolByKey(bool* out, const char* key)
{
    al::ByamlData byamlData;
    if (!getByamlDataByKey(&byamlData, key)) return false;
    if (byamlData.mType != 0xD1 && byamlData.mType != 0xD0) return false;
    *out = byamlData.mValue != 0;
    return true;
}

bool al::ByamlIter::tryGetIterByKey(al::ByamlIter* out, const char* key)
{
    al::ByamlData byamlData;
    s32 header;
    s32 node;
    if (getByamlDataByKey(&byamlData, key)) {
        u8 type = byamlData.mType;
        if (type == 0xC0 || type == 0xC1) {
            header = (s32)mHeader;
            node = byamlData.mValue + header;
            goto L12;
        }
        if (type == 0xFF) {
            header = (s32)mHeader;
            node = 0;
            goto L12;
        }
    }
    header = 0;
    node = header;
L12:;
    out->mHeader = (al::ByamlHeader*)header;
    out->mRootNode = (u8*)node;
    if (header != 0) header = 1;
    return header;
}

bool al::ByamlIter::tryGetStringByKey(const char**out, const char* key)
{
    al::ByamlData byamlData;
    al::ByamlStringTableIter byamlStringTableIter;
    bool isFound = getByamlDataByKey(&byamlData, key);
    if (isFound) {
        if (byamlData.mType != 0xA0) {
            isFound = false;
        } else {
            al::ByamlHeader* header = mHeader;
            byamlStringTableIter.mTable = (u32*)((u8*)header + header->mStringTableOffset);
            *out = byamlStringTableIter.getString(byamlData.mValue);
            isFound = true;
        }
    }
    return isFound;
}

bool al::ByamlIter::tryGetIterByIndex(al::ByamlIter* out, s32 index)
{
    al::ByamlData byamlData;
    s32 header;
    s32 node;
    if (getByamlDataByIndex(&byamlData, index)) {
        u8 type = byamlData.mType;
        if (type == 0xC0 || type == 0xC1) {
            header = (s32)mHeader;
            node = byamlData.mValue + header;
            goto L12;
        }
        if (type == 0xFF) {
            header = (s32)mHeader;
            node = 0;
            goto L12;
        }
    }
    header = 0;
    node = header;
L12:;
    out->mHeader = (al::ByamlHeader*)header;
    out->mRootNode = (u8*)node;
    if (header != 0) header = 1;
    return header;
}

al::ByamlIter::ByamlIter()
{
    mHeader = NULL;
    mRootNode = NULL;
}

s32 al::ByamlIter::getSize()
{
    s32 size;
    u8* rootNode = mRootNode;
    if (rootNode) {
        u8 nodeType = *rootNode;
        if (nodeType == 0xC0 || nodeType == 0xC1) {
            size = (u32)field<s32>(rootNode, 0x0) >> 8;
            return size;
        }
    }
    size = 0;
    return size;
}

void al::findResourceCategory(al::ResourceCategoryIter* out, al::ResourceSystem* system, const sead::SafeString& name)
{
    s32 i = 0;
    if (system->mCategories.mSize != 0) {
        for (;;) {
            s32 capacity = system->mCategories.mCapacity;
            s32 bufferIndex = system->mCategories.mHead + i;
            if (capacity <= bufferIndex) bufferIndex -= capacity;
            al::ResourceCategory** category = &system->mCategories.mBuffer[bufferIndex];
            const char* nameString = name.cstr();
            if (al::isEqualString((*category)->mName.cstr(), nameString)) break;
            s32 size = system->mCategories.mSize;
            i++;
            if (system == system && i == size) goto L29;
        }
        out->mBuffer = &system->mCategories;
        out->mIndex = i;
        return;
    }
L29:;
    out->mIndex = system->mCategories.mSize;
    out->mBuffer = &system->mCategories;
}

al::GfxVramPosition::GfxVramPosition()
{
    mVramAAddress = 0;
    mVramBAddress = 0;
    mIsSaved = false;
}

void al::createHeap(sead::Heap** out, u32 size, const char* name, sead::Heap* parent, bool isLockEnabled, s32 direction)
{
    *out = sead::FrameHeap::create(size, name, parent, direction, isLockEnabled);
    field<s32>(*out, 0x6C) &= ~4;
}
