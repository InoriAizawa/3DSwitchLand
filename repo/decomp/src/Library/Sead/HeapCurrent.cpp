#include "Library/Sead/HeapCurrent.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Effect/CommandListCacheBuffer.hpp"
#include "Library/Execute/CommandListCacheUse.hpp"
#include "Library/Execute/CommandListCacheWorkUse.hpp"
#include "Library/Nn/Applet.hpp"
#include "Library/Nn/AppletParameter.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/AppletTransition.hpp"
#include "Library/Nn/CecMessage.hpp"
#include "Library/Nn/CommandListCallback.hpp"
#include "Library/Nn/MessageBoxMessages.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Sead/ExpHeap.hpp"
#include "Library/Sead/FrameBufferCtr.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/Heap.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sead/ResourceFactory.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/TaskBase.hpp"
#include "Library/Sead/Thread.hpp"
#include "Library/Sead/ThreadMgr.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Library/System/SystemKit.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void nn::cec::Message::copyHeaderTo(nn::cec::MessageHeader* outHeader)
{
    memcpy(outHeader, this, 0x70);
}

void copyMemory(void* dst, void* src, u32 size)
{
    s32 restSrc;
    s32 restSize;
    u32 v = size;
    if (v <= 8) {
        if ((s32)v == 8) {
            s32 v77 = field<s32>(src, 0x4);
            field<s32>(dst, 0x0) = field<s32>(src, 0x0);
            field<s32>(dst, 0x4) = v77;
            return;
        }
        u32 v78 = size;
        if (v78 > 4) {
            u32 v79 = size;
            if ((s32)v79 == 6) {
                u16 v80 = field<u16>(src, 0x4);
                field<s32>(dst, 0x0) = field<s32>(src, 0x0);
                field<u16>(dst, 0x4) = v80;
                return;
            }
            if (v79 < 6) {
                u8 v81 = field<u8>(src, 0x4);
                field<s32>(dst, 0x0) = field<s32>(src, 0x0);
                field<u8>(dst, 0x4) = v81;
                return;
            }
            u16 v82 = field<u16>(src, 0x4);
            field<s32>(dst, 0x0) = field<s32>(src, 0x0);
            u8 v83 = field<u8>(src, 0x6);
            field<u16>(dst, 0x4) = v82;
            field<u8>(dst, 0x6) = v83;
            return;
        }
        if ((s32)v78 == 4) {
            field<s32>(dst, 0x0) = field<s32>(src, 0x0);
            return;
        }
        u32 v84 = size;
        if (v84 < 2) {
            if (size >= 1) {
                field<u8>(dst, 0x0) = field<u8>(src, 0x0);
                dst = (u8*)dst + 0x1;
            }
            return;
        }
        if ((s32)v84 == 2) {
            field<u16>(dst, 0x0) = field<u16>(src, 0x0);
            return;
        }
        u8 v85 = field<u8>(src, 0x2);
        field<u16>(dst, 0x0) = field<u16>(src, 0x0);
        field<u8>(dst, 0x2) = v85;
        return;
    }
    s32 v2 = (s32)src & 1;
    if (v2 != 0) {
        size = (s32)size - 1;
        u8 v3 = field<u8>(src, 0x0);
        src = (u8*)src + 0x1;
        field<u8>(dst, 0x0) = v3;
        dst = (u8*)dst + 0x1;
    }
    s32 v4 = (s32)src & 2;
    s32 v5 = ((v >= 8) != 0);
    if (v4 != 0) {
        size = (s32)size - 2;
        u8 v6 = field<u8>(src, 0x0);
        u8 v7 = field<u8>(src, 0x1);
        src = (u8*)src + 0x2;
        field<u8>(dst, 0x0) = v6;
        field<u8>(dst, 0x1) = v7;
        dst = (u8*)dst + 0x2;
    }
    s32 v8 = (s32)dst & 3;
    if (v8 == 0) {
        s32 v57 = (s32)size - 32;
        while ((u32)(v57 + 32) >= 32) {
            s32 v58 = field<s32>(src, 0x0);
            s32 v59 = field<s32>(src, 0x4);
            s32 v60 = field<s32>(src, 0x8);
            s32 v61 = field<s32>(src, 0xC);
            s32 v64 = field<s32>(src, 0x10);
            s32 v65 = field<s32>(src, 0x14);
            s32 v62 = field<s32>(src, 0x18);
            s32 v63 = field<s32>(src, 0x1C);
            src = (u8*)src + 0x20;
            v57 -= 32;
            field<s32>(dst, 0x0) = v58;
            field<s32>(dst, 0x4) = v59;
            field<s32>(dst, 0x8) = v60;
            field<s32>(dst, 0xC) = v61;
            field<s32>(dst, 0x10) = v64;
            field<s32>(dst, 0x14) = v65;
            field<s32>(dst, 0x18) = v62;
            field<s32>(dst, 0x1C) = v63;
            dst = (u8*)dst + 0x20;
        }
        s32 v66 = (u32)v57 >> 4 & 1;
        s32 v67 = v57 << 0x1C;
        if (v66 != 0) {
            v8 = field<s32>(src, 0x0);
            s32 v70 = field<s32>(src, 0x4);
            s32 v68 = field<s32>(src, 0x8);
            s32 v69 = field<s32>(src, 0xC);
            src = (u8*)src + 0x10;
            field<s32>(dst, 0x0) = v8;
            field<s32>(dst, 0x4) = v70;
            field<s32>(dst, 0x8) = v68;
            field<s32>(dst, 0xC) = v69;
            dst = (u8*)dst + 0x10;
        }
        if (v67 < 0) {
            v8 = field<s32>(src, 0x0);
            s32 v71 = field<s32>(src, 0x4);
            src = (u8*)src + 0x8;
            field<s32>(dst, 0x0) = v8;
            field<s32>(dst, 0x4) = v71;
            dst = (u8*)dst + 0x8;
        }
        s32 v72 = (u32)v57 >> 2 & 1;
        s32 v73 = v57 << 0x1E;
        if (v72 != 0) {
            v8 = field<s32>(src, 0x0);
            src = (u8*)src + 0x4;
            field<s32>(dst, 0x0) = v8;
            dst = (u8*)dst + 0x4;
        }
        if (v73 == 0) return;
        s32 v75 = v57 << 0x1F;
        s32 v74 = (u32)v57 >> 1 & 1;
        s32 v76 = v75;
        if (v74 != 0) {
            v8 = field<u16>(src, 0x0);
            src = (u8*)src + 0x2;
        }
        if (v76 < 0) v75 = field<u8>(src, 0x0);
        if (v74 != 0) {
            field<u16>(dst, 0x0) = v8;
            dst = (u8*)dst + 0x2;
        }
        if (v76 < 0) {
            field<u8>(dst, 0x0) = v75;
            dst = (u8*)dst + 0x1;
        }
        return;
    }
    s32 alignedDst = (s32)dst & ~3;
    s32 v10 = v8;
    if (v10 == 2) {
        s32 v11 = (u16)field<s32>(alignedDst, 0x0);
        s32 v12 = (s32)size - 32;
        while (v12 + 32 >= 32) {
            s32 v15 = field<s32>(src, 0x0);
            s32 v16 = field<s32>(src, 0x4);
            s32 v17 = field<s32>(src, 0x8);
            s32 v18 = field<s32>(src, 0xC);
            s32 v19 = field<s32>(src, 0x10);
            s32 v20 = field<s32>(src, 0x14);
            s32 v13 = field<s32>(src, 0x18);
            s32 v14 = field<s32>(src, 0x1C);
            src = (u8*)src + 0x20;
            s32 v21 = v11 | v15 << 16;
            v11 = (u32)v14 >> 16;
            field<s32>(alignedDst, 0x0) = v21;
            field<s32>(alignedDst, 0x4) = (u32)v15 >> 16 | v16 << 16;
            field<s32>(alignedDst, 0x8) = (u32)v16 >> 16 | v17 << 16;
            field<s32>(alignedDst, 0xC) = (u32)v17 >> 16 | v18 << 16;
            field<s32>(alignedDst, 0x10) = (u32)v18 >> 16 | v19 << 16;
            field<s32>(alignedDst, 0x14) = (u32)v19 >> 16 | v20 << 16;
            field<s32>(alignedDst, 0x18) = (u32)v20 >> 16 | v13 << 16;
            field<s32>(alignedDst, 0x1C) = (u32)v13 >> 16 | v14 << 16;
            alignedDst += 32;
            v12 -= 32;
        }
        s32 v22 = v12 + 0x1C;
        while (v22 + 4 >= 4) {
            s32 v23 = field<s32>(src, 0x0);
            src = (u8*)src + 0x4;
            field<s32>(alignedDst, 0x0) = v11 | v23 << 16;
            alignedDst += 4;
            v11 = (u32)v23 >> 16;
            v22 -= 4;
        }
        restSrc = (s32)((u8*)src + -0x2);
        restSize = v22 + 6;
    } else if ((u32)v10 > 2) {
        s32 v26 = field<s32>(alignedDst, 0x0) & 0xFFFFFF;
        s32 v27 = (s32)size - 32;
        while (v27 + 32 >= 32) {
            s32 v30 = field<s32>(src, 0x0);
            s32 v31 = field<s32>(src, 0x4);
            s32 v32 = field<s32>(src, 0x8);
            s32 v33 = field<s32>(src, 0xC);
            s32 v34 = field<s32>(src, 0x10);
            s32 v35 = field<s32>(src, 0x14);
            s32 v28 = field<s32>(src, 0x18);
            s32 v29 = field<s32>(src, 0x1C);
            src = (u8*)src + 0x20;
            s32 v36 = v26 | v30 << 0x18;
            v26 = (u32)v29 >> 8;
            field<s32>(alignedDst, 0x0) = v36;
            field<s32>(alignedDst, 0x4) = (u32)v30 >> 8 | v31 << 0x18;
            field<s32>(alignedDst, 0x8) = (u32)v31 >> 8 | v32 << 0x18;
            field<s32>(alignedDst, 0xC) = (u32)v32 >> 8 | v33 << 0x18;
            field<s32>(alignedDst, 0x10) = (u32)v33 >> 8 | v34 << 0x18;
            field<s32>(alignedDst, 0x14) = (u32)v34 >> 8 | v35 << 0x18;
            field<s32>(alignedDst, 0x18) = (u32)v35 >> 8 | v28 << 0x18;
            field<s32>(alignedDst, 0x1C) = (u32)v28 >> 8 | v29 << 0x18;
            alignedDst += 32;
            v27 -= 32;
        }
        s32 v37 = v27 + 0x1C;
        while (v37 + 4 >= 4) {
            s32 v38 = field<s32>(src, 0x0);
            src = (u8*)src + 0x4;
            field<s32>(alignedDst, 0x0) = v26 | v38 << 0x18;
            alignedDst += 4;
            v26 = (u32)v38 >> 8;
            v37 -= 4;
        }
        restSrc = (s32)((u8*)src + -0x3);
        restSize = v37 + 7;
    } else {
        s32 v39 = (u8)field<s32>(alignedDst, 0x0);
        s32 v40 = (s32)size - 32;
        while (v40 + 32 >= 32) {
            s32 v43 = field<s32>(src, 0x0);
            s32 v44 = field<s32>(src, 0x4);
            s32 v45 = field<s32>(src, 0x8);
            s32 v46 = field<s32>(src, 0xC);
            s32 v47 = field<s32>(src, 0x10);
            s32 v48 = field<s32>(src, 0x14);
            s32 v41 = field<s32>(src, 0x18);
            s32 v42 = field<s32>(src, 0x1C);
            src = (u8*)src + 0x20;
            s32 v49 = v39 | v43 << 8;
            v39 = (u32)v42 >> 0x18;
            field<s32>(alignedDst, 0x0) = v49;
            field<s32>(alignedDst, 0x4) = (u32)v43 >> 0x18 | v44 << 8;
            field<s32>(alignedDst, 0x8) = (u32)v44 >> 0x18 | v45 << 8;
            field<s32>(alignedDst, 0xC) = (u32)v45 >> 0x18 | v46 << 8;
            field<s32>(alignedDst, 0x10) = (u32)v46 >> 0x18 | v47 << 8;
            field<s32>(alignedDst, 0x14) = (u32)v47 >> 0x18 | v48 << 8;
            field<s32>(alignedDst, 0x18) = (u32)v48 >> 0x18 | v41 << 8;
            field<s32>(alignedDst, 0x1C) = (u32)v41 >> 0x18 | v42 << 8;
            alignedDst += 32;
            v40 -= 32;
        }
        s32 v50 = v40 + 0x1C;
        while (v50 + 4 >= 4) {
            s32 v51 = field<s32>(src, 0x0);
            src = (u8*)src + 0x4;
            field<s32>(alignedDst, 0x0) = v39 | v51 << 8;
            alignedDst += 4;
            v39 = (u32)v51 >> 0x18;
            v50 -= 4;
        }
        restSrc = (s32)((u8*)src + -0x1);
        restSize = v50 + 5;
    }
    if ((restSize & 4) != 0) {
        u8 v52 = field<u8>(restSrc, 0x1);
        field<u8>(alignedDst, 0x0) = field<u8>(restSrc, 0x0);
        field<u8>(alignedDst, 0x1) = v52;
        u8 v53 = field<u8>(restSrc, 0x2);
        u8 v54 = field<u8>(restSrc, 0x3);
        restSrc += 4;
        field<u8>(alignedDst, 0x2) = v53;
        field<u8>(alignedDst, 0x3) = v54;
        alignedDst += 4;
    }
    if ((restSize & 2) != 0) {
        u8 v55 = field<u8>(restSrc, 0x0);
        u8 v56 = field<u8>(restSrc, 0x1);
        restSrc += 2;
        field<u8>(alignedDst, 0x0) = v55;
        field<u8>(alignedDst, 0x1) = v56;
        alignedDst += 2;
    }
    if ((restSize & 1) != 0) {
        field<u8>(alignedDst, 0x0) = field<u8>(restSrc, 0x0);
        alignedDst++;
    }
}

void moveMemory(void* dst, void* src, u32 size)
{
    if (dst < src || size <= (u32)dst - (u32)src) {
        copyMemory(dst, src, size);
        return;
    }

    // The two overlap: from the end to the start.
    u8* to = (u8*)dst + size;
    const u8* from = (u8*)src + size;
    if (size > 8) {
        if (((u32)from & 2) != 0) {
            *--to = *--from;
            *--to = *--from;
            size -= 2;
        }
        if (((u32)from & 1) != 0) {
            *--to = *--from;
            --size;
        }
        s32 offset = (u32)to & 3;
        if (offset == 0) {
            struct Block {
                u32 mWords[8];
            };
            for (; size >= sizeof(Block); size -= sizeof(Block)) {
                to -= sizeof(Block);
                from -= sizeof(Block);
                Block block = *(const Block*)from;                       // all of it, before any of it is overwritten
                *(Block*)to = block;
            }
        } else {
            // Each word that is written consists of the ends of two that were read.
            s32 shift = offset * 8;
            u32* toWord = (u32*)((u32)to & ~3);
            const u32* fromWord = (const u32*)from;
            u32 last = *toWord >> shift << shift;
            for (; size >= 4; size -= 4) {
                u32 word = *--fromWord;
                *toWord-- = last | word >> (32 - shift);
                last = word << shift;
            }
            to = (u8*)(toWord + 1);
            from = (const u8*)fromWord + (4 - offset);
            size += 4 - offset;
        }
    }
    for (; size != 0; --size) *--to = *--from;
}

void* operator new[](u32 size)
{
    sead::Heap* current = sead::Heap::getCurrent();
    if (!current) return current;
    return (void*)vcall<s32>(current, 0x14, size, 4);
}

void sead::ResourceMgr::registerFactory(sead::ResourceFactory* factory, const sead::SafeString& extension)
{
    factory->mExtension.copy(extension);
    sead::ListNode* listNode = factory ? &factory->mListNode : NULL;
    s32 oldList = field<s32>(listNode, 0xC);
    if (oldList != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        field<s32>(oldList, 0x8)--;
    }
    field<s32>(listNode, 0xC) = (s32)&mFactories;
    mFactories.mStartEnd.insertFront(listNode);
    mFactories.mCount++;
}

al::CommandListCache::CommandListCache(s32 bufferSize, s32 requestNum, bool isCopyCommand, bool isUseBuffer)
{
    s32 prevCommandList;
    prevCommandList = isCopyCommand;
    mCommandList = 0;
    mPrevCommandList = 0;
    mBufferOffset = 0;
    mBufferSize = 0;
    mRequestIndex = 0;
    mRequestNum = 0;
    mIsCopyCommand = isCopyCommand;
    mIsUseBuffer = isUseBuffer;
    mSection = NULL;
    mBuffer = NULL;
    mWork = NULL;
    sGraphics->lockDrawContext();
    prevCommandList = 0;
    nngxGetCmdlistParameteri(0x207, &prevCommandList);
    nngxGenCmdlists(1, &mCommandList);
    nngxBindCmdlist(mCommandList);
    nngxCmdlistStorage(bufferSize, requestNum);
    nngxSetCmdlistParameteri(0x200, 0x300);
    nngxBindCmdlist(prevCommandList);
    sGraphics->unlockDrawContext();
    void* work = operator new(0x1C);
    if (work) new (work) al::CommandListCacheWork();
    mWork = (al::CommandListCacheWork*)work;
    if (isUseBuffer) {
        void* section = operator new(0x18);
        if (section) new (section) al::CommandListSection();
        mSection = (al::CommandListSection*)section;
        al::CommandListCacheBuffer* buffer = new al::CommandListCacheBuffer();
        bool isCopyCommand2 = mIsCopyCommand;
        mBuffer = buffer;
        if (!isCopyCommand2) (buffer)->allocate(bufferSize);
    }
}

al::SystemKit* alProjectInterface::getSystemKit()
{
    Application* application = al::getApplication();
    return application->mSystemKit;
}

void sead::Color4f::clamp()
{
    f32 r2 = r;
    if (r2 < 0.0f) {
        r2 = 0.0f;
    } else if (r2 > 1.0f) {
        r2 = 1.0f;
    }
    r = r2;
    f32 g2 = g;
    if (g2 < 0.0f) {
        g2 = 0.0f;
    } else if (g2 > 1.0f) {
        g2 = 1.0f;
    }
    g = g2;
    f32 b2 = b;
    if (b2 < 0.0f) {
        b2 = 0.0f;
    } else if (b2 > 1.0f) {
        b2 = 1.0f;
    }
    b = b2;
    f32 a2 = a;
    if (a2 < 0.0f) {
        a2 = 0.0f;
    } else if (a2 > 1.0f) {
        a2 = 1.0f;
    }
    a = a2;
}

sead::TaskCreateArg::TaskCreateArg(const sead::TaskClassID& classID)
{
    mClassID = classID;
    mPrimaryHeapIndex = 0;
    mParent = NULL;
    mParameter = NULL;
    mFader = NULL;
    unk58 = 0;
    mCreatedTask = NULL;
    mCreatedSlot = NULL;
    unk64 = -1;
    mTag = 1;
    mCreatedCallback = NULL;
}

// sead::ExpHeap::create.
sead::Heap* create(u32 size, const sead::SafeString& name, sead::Heap* parent, s32 direction, bool isLockEnabled)
{
    sead::Heap* current;
    sead::Heap* newHeap;
    sead::Heap* parentHeap = parent;
    u32 heapSize = size;
    if (!parentHeap) {
        current = sead::Heap::getCurrent();
        parentHeap = current;
        if (!parentHeap) return current;
    }
    if ((s32)heapSize == 0) heapSize = vcall<s32>(parentHeap, 0x38, 4);
    s32 alignedSize = (s32)heapSize + 3 & ~3;
    if ((u32)alignedSize <= 0xA4) {
        current = NULL;
    } else {
        current = (sead::Heap*)vcall<s32>(parentHeap, 0x14, alignedSize, direction << 2);
        sead::Heap* memory = current;
        if (memory) {
            if (direction != 1) {
                current = &memory[alignedSize - 148];
                if (!&memory[alignedSize - 148]) {
                    newHeap = NULL;
                    goto L2F;
                }
            }
            new (current) sead::ExpHeap(name, (C_003DA754*)parentHeap, memory, alignedSize, direction, isLockEnabled);
            newHeap = current;
        L2F:;
            ((sead::ExpHeap*)newHeap)->createMaxSizeFreeMemBlock_();
            current = newHeap;
        }
    }
    return current;
}

s32 nn::srv::initialize()
{
    s32 lock[1];
    s32 isStoreFailed;
    s32 result;
    field<s32>(lock, 0x0) = (s32)&sSrvLock;
    s32 isLocked = 1;
    if (tls() != sSrvLock.mOwner) {
        do {
            s32 lockValue = ldrex((s32)&sSrvLock);
            if (lockValue <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            isStoreFailed = strex(-lockValue, (s32)&sSrvLock);
        } while (isStoreFailed != 0);
        if (isLocked != 0) {
            sSrvLock.mOwner = tls();
        } else {
            sSrvLock.enterImplWithoutBarrier();
        }
    }
    sSrvLockCount++;
    s32 initializeCount = sSrvInitializeCount;
    if (initializeCount > 0) {
        sSrvInitializeCount = initializeCount + 1;
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
        return 0x82067F9;
    }
    for (;;) {
        result = nn::svc::ConnectToPort((nn::Handle*)&sSrvSession, "srv:");
        s32 level = (result & (s32)0x80000000) == 0 ? (s32)((u32)result >> 0x1B) : (s32)((s32)((u32)result >> 0x1B) - 32);
        if (level != -5 || (s32)((u32)(result & 0x7E00000) >> 0x15) != 4 || (result & 0x3FF) != 0x3FA) break;
        nn::os::sleep(0x7A120, 0);
    }
    if ((result >> 0x1F) + 1 != 0) {
        result = nn::srv::ipcRegisterClient();
        sSrvInitializeCount++;
    }
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    return result;
}

s32 nn::svc::ControlMemory(u32* outAddress, u32 address, u32 sourceAddress, u32 size, u32 operation, u32 permission)
{
    s32 newAddress;
    s32 result = ::svc<0x1, 0x1f>(newAddress, operation, address, sourceAddress, size, permission);
    *outAddress = newAddress;
    return result;
}

u32 nn::os::getDeviceMemorySize()
{
    return sDeviceMemorySize;
}

sead::Heap* sead::Heap::getCurrent()
{
    void* thread = sThreadMgr->mThreadPtrTLS.getValue();
    return (sead::Heap*)field<s32>(thread, 0x64);
}

void sead::Viewport::setByFrameBuffer(const sead::FrameBufferCtr& frameBuffer)
{
    f32 x;
    f32 y;
    f32 x2;
    f32 y2;
    f32 x3;
    switch (mDevicePosture) {
    case 0: case 3: case 4: case 5:
        x = frameBuffer.mVirtualSize.x;
        y = frameBuffer.mVirtualSize.y;
        x2 = y;
        if (0.0f < x) {
            mMinX = 0.0f;
        } else {
            mMinX = x;
            x = 0.0f;
        }
        mMaxX = x;
        if (0.0f < x2) goto L17;
        break;
    case 1: case 2:
        y2 = frameBuffer.mVirtualSize.y;
        y = frameBuffer.mVirtualSize.x;
        x3 = y;
        if (0.0f < y2) {
            mMinX = 0.0f;
        } else {
            mMinX = y2;
            y2 = 0.0f;
        }
        mMaxX = y2;
        if (0.0f < x3) goto L17;
        break;
    default:
        return;
    }
    mMinY = y;
    mMaxY = 0.0f;
    return;
L17:;
    mMinY = 0.0f;
    mMaxY = y;
}

void nn::applet::enableSleep(bool checksShell)
{
    sIsSleepEnabled = true;
    if (!checksShell) return;
    nn::applet::sleepIfShellClosed();
}

s32 nn::applet::closeApplication(void* parameter, u32 parameterSize, s32 handle)
{
    s32 closeHandle;
    s32 v16;
    closeHandle = handle;
    if (sTransitionState != 9) {
        nn::applet::cancelLibraryApplet(false, NULL);
        sTransitionState = 9;
        sCancelsPreload = true;
        s32 prepareResult = nn::applet::callWithSession((void*)&nn::applet::prepareToCloseApplicationThread, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
        if ((s32)((u32)prepareResult >> 0x1F) != 0) nn::err::throwFatalResult(prepareResult);
    }
    nn::applet::callCloseCallbacks();
    nn::applet::releaseGraphicsRight();
    sCloseHandle = &closeHandle;
    sCloseParameterSize = parameterSize;
    sCloseParameter = parameter;
    s32 result = nn::applet::callWithSession((void*)&nn::applet::closeApplicationThread, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    sCloseHandle = NULL;
    sIsAppletActive = false;
    s32 v15 = ::svc<0x3, 0x0>(v16);
    return result;
}

bool nn::applet::isOrderedToClose()
{
    return sIsOrderedToClose;
}

bool nn::applet::isExpectedToCloseApplication()
{
    return sIsExpectedToCloseApplication;
}

void al::createPlayerResourceCategory(const sead::SafeString& name)
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    al::addResourceCategory((const char*)&name, 0x14, systemKit->mMemorySystem->mPlayerHeap);
    al::createCategoryResourceAll((const char*)&name);
}

sead::Heap* al::getStationed2ndHeap()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    return systemKit->mMemorySystem->mStationed2ndHeap;
}

sead::Heap* al::getStationedHeap()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    return systemKit->mMemorySystem->mStationedHeap;
}

void* operator new(u32 size)
{
    sead::Heap* current = sead::Heap::getCurrent();
    if (!current) return current;
    return (void*)vcall<s32>(current, 0x14, size, 4);
}

sead::Heap* sead::HeapMgr::setCurrentHeap(sead::Heap* heap)
{
    void* thread = sThreadMgr->mThreadPtrTLS.getValue();
    s32 previousHeap = field<s32>(thread, 0x64);
    field<s32>(thread, 0x64) = (s32)heap;
    return (sead::Heap*)previousHeap;
}
