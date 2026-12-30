#include "Library/Nw/AutoStopwatch.hpp"

#include "Library/Crt/StringCompare.hpp"
#include "Library/Layout/LayoutAllocator.hpp"
#include "Library/Layout/LayoutResourceAccessor.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AnimTransform.hpp"
#include "Library/Nw/BinaryFileFormat.hpp"
#include "Library/Nw/Bounding.hpp"
#include "Library/Nw/FontLink.hpp"
#include "Library/Nw/GlTexture.hpp"
#include "Library/Nw/GraphicsResource.hpp"
#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/Layout.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/Picture.hpp"
#include "Library/Nw/ResExtUserDataList.hpp"
#include "Library/Nw/ResFont.hpp"
#include "Library/Nw/ResGroup.hpp"
#include "Library/Nw/ResourceAccessor.hpp"
#include "Library/Nw/TextBox.hpp"
#include "Library/Nw/Window.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003D8820[];
extern s32 sStopwatchMinGroupId;
extern s32 sStopwatchMaxGroupId;
extern s32 sStopwatchListGuard;
extern s32 sCalculateMtxStopwatchGuard;
extern s32 sAnimateStopwatchGuard;
extern nw::ut::internal::LinkListImpl sStopwatchList;
extern nw::dev::Stopwatch sCalculateMtxStopwatch;
extern const char* data_00430D50;
extern s32 data_00430D60;
extern s32 data_00430D64;
extern nw::dev::Stopwatch sAnimateStopwatch;
extern const char* data_00430D88;
extern s32 data_00430D98;
extern s32 data_00430D9C;

void nw::dev::AutoStopwatch::stop()
{
    s32 nowHigh;
    nw::dev::Stopwatch* stopwatch = mStopwatch;
    u32 startTimeLow = stopwatch->mStartTimeLow;
    if (stopwatch->mStartTimeHigh != 0 || (s32)startTimeLow != 0) {
        nw::dev::Stopwatch* stopwatch2 = mStopwatch;
        s32 nowLow = svc<0x28, 0x0>(nowHigh);
        u32 startTimeLow2 = stopwatch2->mStartTimeLow;
        s32 startTimeHigh = stopwatch2->mStartTimeHigh;
        stopwatch2->mStartTimeLow = 0;
        stopwatch2->mStartTimeHigh = 0;
        s32 elapsedHigh = nowHigh - startTimeHigh - (((u32)nowLow >= startTimeLow2) ^ 1);
        s32 minTimeHigh = stopwatch2->mMinTimeHigh;
        u32 v4 = stopwatch2->mMinTimeLow;
        if (elapsedHigh - minTimeHigh - ((nowLow - startTimeLow2 >= v4) ^ 1) < 0) {
            stopwatch2->mMinTimeHigh = elapsedHigh;
            stopwatch2->mMinTimeLow = nowLow - startTimeLow2;
        }
        s32 maxTimeHigh = stopwatch2->mMaxTimeHigh;
        u32 v5 = stopwatch2->mMaxTimeLow;
        if (maxTimeHigh - elapsedHigh - ((v5 >= nowLow - startTimeLow2) ^ 1) < 0) {
            stopwatch2->mMaxTimeHigh = elapsedHigh;
            stopwatch2->mMaxTimeLow = nowLow - startTimeLow2;
        }
        u32 totalTimeLow = stopwatch2->mTotalTimeLow;
        s32 v6 = stopwatch2->mTotalTimeHigh + elapsedHigh + ((u32)(totalTimeLow + (nowLow - startTimeLow2)) < (u32)(nowLow - startTimeLow2));
        stopwatch2->mTotalTimeLow = totalTimeLow + (nowLow - startTimeLow2);
        stopwatch2->mTotalTimeHigh = v6;
        stopwatch2->mCallCount++;
    }
}

void nw::lyt::AnimResource::set(nw::ut::BinaryFileHeader* file)
{
    mFile = NULL;
    mAnimBlock = NULL;
    mTagBlock = NULL;
    mShareBlock = NULL;
    s32 v = nw::ut::isValidBinaryFile(file, 0x4E414C43, 0x2020000, 1);
    if (v != 0) {
        mFile = file;
        s32 i = 0;
        v = (s32)((u8*)file + file->mHeaderSize);
        if (file->mBlockNum > 0) {
            do {
                s32 kind = field<s32>(v, 0x0);
                if (kind + (s32)(s32)0xCE979E90 == 0) {
                    mShareBlock = (nw::ut::BinaryBlockHeader*)v;
                } else if (kind + (s32)(s32)0xCE979E90 == 0x10000) {
                    mAnimBlock = (nw::lyt::ResAnimBlock*)v;
                } else if (kind + (s32)(s32)0xCE979E90 == 0xC0000) {
                    mTagBlock = (nw::ut::BinaryBlockHeader*)v;
                }
                i++;
                v += field<s32>(v, 0x4);
            } while (file->mBlockNum > i);
        }
    }
}

nw::lyt::FontLink* nw::lyt::registerFont(nw::ut::internal::LinkListImpl* list, const char* name, nw::font::ResFont* font, bool isOwned)
{
    s32 v4;
    const char* p = name;
    void* p2 = nw::lyt::allocMemory(0x90, 4);
    void* p3 = p2;
    if (p3) {
        field<s32>(p2, 0x0) = 0;
        field<s32>(p2, 0x4) = 0;
        field<s32>(p2, 0x88) = 0;
        field<u8>(p2, 0x8C) = 0;
    }
    void* p4 = p2;
    if (p4) {
        s32 v2 = (s32)((u8*)p4 + 0x8);
        s32 i = 0;
        do {
            s32 v3 = v2;
            v2++;
            field<u8>(v3, 0x0) = *p;
            char p5 = p[1];
            p = &p[1];
            i++;
            if (p5 == 0) break;
            v4 = 0x7F >= 0x7F ? 0x7F : 0x7F;
        } while ((u32)v4 > (u32)i);
        field<u8>(v2, 0x0) = 0;
        field<s32>(p4, 0x88) = (s32)font;
        field<u8>(p4, 0x8C) = isOwned;
        list->insert(&list->mNode, (nw::ut::internal::LinkListNode*)p4);
        p2 = p4;
    }
    return (nw::lyt::FontLink*)p2;
}

nw::font::ResFont* nw::lyt::findFont(nw::ut::internal::LinkListImpl* list, const char* name)
{
    nw::ut::internal::LinkListNode* next = list->mNode.mNext;
    s32 v = next != &list->mNode ? 0 : 1;
    if ((v ^ 1) != 0) {
        for (;;) {
            s32 v2 = strcmp(name, (const char*)((u8*)next + 0x8));
            if (v2 == 0) break;
            next = next->mNext;
            s32 v4 = next != &list->mNode ? 0 : 1;
            if ((v4 ^ 1) == 0) return NULL;
        }
        return (nw::font::ResFont*)field<s32>(next, 0x88);
    }
    return NULL;
}

void nw::lyt::GroupContainer::appendGroup(nw::lyt::Group* group)
{
    ((nw::ut::internal::LinkListImpl*)this)->insert(&mGroups.mNode, &group->mLink);
}

void nw::lyt::Pane::appendChild(nw::lyt::Pane* child)
{
    mChildren.insert(&mChildren.mNode, &child->mLink);
    child->mParent = this;
}

nw::lyt::Group::Group(nw::lyt::ResGroup* resGroup, nw::lyt::Pane* rootPane)
{
    s32 v2;
    field<s32>(this, 0x0) = (s32)data_003D8820;
    mLink.mNext = NULL;
    const char* resNameChar = &resGroup->mName[0];
    mLink.mPrev = NULL;
    mPaneLinks.mCount = 0;
    mPaneLinks.mNode.mNext = &mPaneLinks.mNode;
    mPaneLinks.mNode.mPrev = &mPaneLinks.mNode;
    const char* nameChar = &mName[0];
    s32 nameLength = 0;
    field<u8>(this, 0x29) = 0;
    do {
        const char* p3 = nameChar;
        nameChar = &nameChar[1];
        *((char*)p3) = *resNameChar;
        char p4 = resNameChar[1];
        resNameChar = &resNameChar[1];
        nameLength++;
        if (p4 == 0) break;
        v2 = 16 >= 16 ? 16 : 16;
    } while ((u32)v2 > (u32)nameLength);
    *((char*)nameChar) = 0;
    for (s32 i = 0; resGroup->mPaneNum > i; i++) {
        nw::lyt::Pane* pane = rootPane->findPaneByName((const char*)((u8*)resGroup + i * 16 + 0x1C), true);
        if (pane) {
            void* paneLink = nw::lyt::allocMemory(0xC, 4);
            if (paneLink) {
                field<s32>(paneLink, 0x0) = 0;
                field<s32>(paneLink, 0x4) = 0;
                field<s32>(paneLink, 0x8) = 0;
                field<s32>(paneLink, 0x0) = 0;
                field<s32>(paneLink, 0x4) = 0;
            }
            if (paneLink) {
                field<s32>(paneLink, 0x8) = (s32)pane;
                mPaneLinks.insert(&mPaneLinks.mNode, (nw::ut::internal::LinkListNode*)paneLink);
            }
        }
    }
}

nw::lyt::Pane* nw::lyt::Layout::buildPaneObj(s32 kind, void* block, nw::lyt::ResBlockSet* blockSet)
{
    s32 b301c[4];
    nw::lyt::ResBlockSet resBlockSet3;
    nw::lyt::ResBlockSet resBlockSet2;
    nw::lyt::ResBlockSet resBlockSet;
    nw::os::IAllocator* sLytAllocator2 = sLytAllocator;
    if (kind == 0x31646E77) {
        resBlockSet = *blockSet;
        nw::lyt::Window* window = (nw::lyt::Window*)vcall<s32>(sLytAllocator2, 0x8, 0x16C, 4);
        if (window) {
            new (window) nw::lyt::Window((nw::lyt::ResWindow*)block, &resBlockSet);
            return window;
        }
    } else if (kind > 0x31646E77) {
        if (kind + (s32)(s32)0xCE9B9189 == 0x9F2F9) {
            nw::lyt::Pane* pane = (nw::lyt::Pane*)vcall<s32>(sLytAllocator2, 0x8, 0xD4, 4);
            if (pane) {
                new (pane) nw::lyt::Pane((nw::lyt::ResPane*)block);
                return pane;
            }
        } else if (kind + (s32)(s32)0xCE8B878C == 0) {
            resBlockSet2 = *blockSet;
            nw::lyt::TextBox* textBox = (nw::lyt::TextBox*)vcall<s32>(sLytAllocator2, 0x8, 0x108, 4);
            if (textBox) {
                new (textBox) nw::lyt::TextBox((nw::lyt::ResPane*)block, resBlockSet2);
                return textBox;
            }
        }
    } else if (kind + (s32)(s32)0xCE9C9690 == 0) {
        resBlockSet3 = *blockSet;
        nw::lyt::Picture* picture = (nw::lyt::Picture*)vcall<s32>(sLytAllocator2, 0x8, 0x154, 4);
        if (picture) {
            new (picture) nw::lyt::Picture((nw::lyt::ResPane*)block, resBlockSet3);
            return picture;
        }
    } else if (kind + (s32)(s32)0xCE9B9290 == 0xF2) {
        copy<4>(b301c, blockSet);
        nw::lyt::Bounding* bounding = (nw::lyt::Bounding*)vcall<s32>(sLytAllocator2, 0x8, 0xD4, 4);
        if (bounding) {
            new (bounding) nw::lyt::Bounding((nw::lyt::ResPane*)block);
            return bounding;
        }
    }
    return NULL;
}

void nw::lyt::Layout::calculateMtx(nw::lyt::DrawInfo* drawInfo)
{
    nw::dev::AutoStopwatch autoStopwatch;
    s32 nowHigh;
    if ((sCalculateMtxStopwatchGuard & 1) == 0 && __cxa_guard_acquire(&sCalculateMtxStopwatchGuard)) new ((void*)&sCalculateMtxStopwatch) nw::dev::Stopwatch(-0x262, NULL);
    data_00430D50 = "nw::lyt::Layout::CalculateMtx";
    autoStopwatch.mStopwatch = &sCalculateMtxStopwatch;
    if (sStopwatchMinGroupId <= -0x262 && sStopwatchMaxGroupId >= -0x262) {
        s32 nowLow = svc<0x28, 0x0>(nowHigh);
        data_00430D60 = nowLow;
        data_00430D64 = nowHigh;
    }
    nw::lyt::Pane* rootPane = mRootPane;
    if (!rootPane) {
        autoStopwatch.stop();
        return;
    }
    rootPane->calculateMtx(drawInfo);
    autoStopwatch.stop();
}

void nw::lyt::setAllocator(al::LayoutAllocator* allocator)
{
    sLytAllocator = (nw::os::IAllocator*)allocator;
}

void nw::lyt::Layout::bindAnimation(nw::lyt::AnimTransform* animation)
{
    nw::lyt::Pane* rootPane = mRootPane;
    if (!rootPane) return;
    rootPane->bindAnimation(animation, true, false);
}

void nw::lyt::Layout::unbindAnimation(nw::lyt::AnimTransform* animation)
{
    nw::lyt::Pane* rootPane = mRootPane;
    if (!rootPane) return;
    rootPane->unbindAnimation(animation, true);
}

void* nw::lyt::allocFromLayoutAllocator(u32 size, u32 alignment)
{
    al::LayoutAllocator* sLayoutAllocator2 = sLayoutAllocator;
    return sLayoutAllocator2->alloc(size, alignment);
}

void nw::lyt::Layout::createAnimTransformFromFile(nw::ut::BinaryFileHeader* file, nw::lyt::ResourceAccessor* resourceAccessor)
{
    nw::lyt::AnimResource animResource;
    animResource.set(file);
    createAnimTransformFromResource(&animResource, resourceAccessor);
}

nw::lyt::AnimTransform* nw::lyt::Layout::createAnimTransformFromResource(nw::lyt::AnimResource* resource, nw::lyt::ResourceAccessor* resourceAccessor)
{
    nw::lyt::ResAnimBlock* animBlock = resource->mAnimBlock;
    if (!animBlock) return NULL;
    nw::lyt::AnimTransform* animTransform = createAnimTransform();
    if (animTransform) animTransform->setResource(animBlock, resourceAccessor);
    return animTransform;
}

nw::lyt::AnimTransform* nw::lyt::Layout::createAnimTransform()
{
    nw::os::IAllocator* sLytAllocator2 = sLytAllocator;
    nw::lyt::AnimTransform* animTransform = (nw::lyt::AnimTransform*)vcall<s32>(sLytAllocator2, 0x8, 32, 4);
    if (animTransform) new (animTransform) nw::lyt::AnimTransform();
    if (animTransform) mAnimTransforms.insert(&mAnimTransforms.mNode, &animTransform->mLink);
    return animTransform;
}

bool nw::lyt::Layout::build(void* resource, al::LayoutResourceAccessor* resourceAccessor)
{
    nw::lyt::ResBlockSet resBlockSet;
    nw::ut::isValidBinaryFile((nw::ut::BinaryFileHeader*)resource, 0x54594C43, 0x2020000, 1);
    nw::lyt::Pane* pane = NULL;
    resBlockSet.mTextureList = NULL;
    resBlockSet.mFontList = NULL;
    resBlockSet.mMaterialList = NULL;
    resBlockSet.mResourceAccessor = (nw::lyt::ResourceAccessor*)pane;
    nw::lyt::Pane* parent = NULL;
    s32 hasRootGroup = 0;
    resBlockSet.mResourceAccessor = resourceAccessor;
    s32 groupDepth = 0;
    s32 blockIndex = 0;
    nw::lyt::ResGroup* block = (nw::lyt::ResGroup*)((u8*)resource + field<u16>(resource, 0x6));
    if (field<u16>(resource, 0x10) > 0) {
        do {
            u32 kind = block->mKind;
            if ((s32)kind == 0x316C7874) {
                resBlockSet.mTextureList = block;
            } else {
                if ((s32)kind > 0x316C7874) {
                    if ((s32)(kind + (s32)(s32)0xCE93878C) == 0x6F9F3) {
                        groupDepth++;
                        goto L93;
                    }
                    if ((s32)(kind + (s32)(s32)0xCE93878C) > 0x6F9F3) {
                        if ((s32)(kind + (s32)(s32)0xCE8B9E99) == 6) {
                            resBlockSet.mMaterialList = block;
                            goto L93;
                        }
                        if ((s32)(kind + (s32)(s32)0xCE8B8793) != 7) {
                            if ((s32)(kind + (s32)(s32)0xCE8B878C) != 0xF8) goto L93;
                            copy<2>(&mLayoutSize, (void*)&block->mName[4]);
                            goto L93;
                        }
                    } else if ((s32)(kind + (s32)(s32)0xCE919F8C) != 0xFC) {
                        if ((s32)(kind + (s32)(s32)0xCE8F8E90) != 0xF7) {
                            if ((s32)(kind + (s32)(s32)0xCE8C9E90) != 0) goto L93;
                            parent = pane;
                            goto L93;
                        }
                        if (hasRootGroup == 0) {
                            hasRootGroup = 1;
                            nw::os::IAllocator* sLytAllocator3 = sLytAllocator;
                            s32 container = vcall<s32>(sLytAllocator3, 0x8, 0xC, 4);
                            if (container != 0) {
                                field<s32>(container, 0x0) = 0;
                                field<s32>(container, 0x4) = container + 4;
                                field<s32>(container, 0x8) = container + 4;
                            }
                            mGroupContainer = (nw::lyt::GroupContainer*)container;
                            goto L93;
                        }
                        if (!mGroupContainer || groupDepth != 1) goto L93;
                        nw::lyt::Pane* rootPane = mRootPane;
                        nw::os::IAllocator* sLytAllocator2 = sLytAllocator;
                        nw::lyt::Group* group = (nw::lyt::Group*)vcall<s32>(sLytAllocator2, 0x8, 0x2C, 4);
                        nw::lyt::Group* group2 = group;
                        if (group2) new (group) nw::lyt::Group(block, rootPane);
                        nw::lyt::Group* group3 = group;
                        if (!group3) goto L93;
                        mGroupContainer->appendGroup(group3);
                        goto L93;
                    }
                } else {
                    if ((s32)kind == 0x31647375) {
                        pane->mExtUserDataList = (nw::lyt::ResExtUserDataList*)block;
                        goto L93;
                    }
                    if ((s32)kind > 0x31647375) {
                        if ((s32)(kind + (s32)(s32)0xCE9A9F8B) == 0xFB) {
                            pane = parent;
                            parent = parent->mParent;
                            goto L93;
                        }
                        if ((s32)(kind + (s32)(s32)0xCE9A8E90) == 0xF7) {
                            groupDepth--;
                            goto L93;
                        }
                        if ((s32)(kind + (s32)(s32)0xCE93919A) != 0) goto L93;
                        resBlockSet.mFontList = block;
                        goto L93;
                    }
                    if ((s32)(kind + (s32)(s32)0xCE9C9690) != 0 && (s32)(kind + (s32)(s32)0xCE9B9290) != 0xF2 && (s32)(kind + (s32)(s32)0xCE9B919E) != 0x15) goto L93;
                }
                nw::lyt::Pane* newPane = buildPaneObj(kind, block, &resBlockSet);
                if (newPane) {
                    if (!mRootPane) mRootPane = newPane;
                    if (parent) parent->appendChild(newPane);
                    pane = newPane;
                }
            }
        L93:;
            blockIndex++;
            block = (nw::lyt::ResGroup*)((u8*)block + block->mSize);
        } while (field<u16>(resource, 0x10) > blockIndex);
    }
    return true;
}

void nw::lyt::Layout::animate(s32 options)
{
    nw::dev::AutoStopwatch autoStopwatch;
    s32 nowHigh;
    if ((sAnimateStopwatchGuard & 1) == 0 && __cxa_guard_acquire(&sAnimateStopwatchGuard)) new ((void*)&sAnimateStopwatch) nw::dev::Stopwatch(-0x26C, NULL);
    data_00430D88 = "nw::lyt::Layout::Animate";
    autoStopwatch.mStopwatch = &sAnimateStopwatch;
    if (sStopwatchMinGroupId <= -0x26C && sStopwatchMaxGroupId >= -0x26C) {
        s32 nowLow = svc<0x28, 0x0>(nowHigh);
        data_00430D98 = nowLow;
        data_00430D9C = nowHigh;
    }
    nw::lyt::Pane* rootPane = mRootPane;
    if (!rootPane) {
        autoStopwatch.stop();
        return;
    }
    rootPane->animate(options);
    autoStopwatch.stop();
}

nw::lyt::Layout::Layout()
{
    mAnimTransforms.mCount = 0;
    mAnimTransforms.mNode.mNext = &mAnimTransforms.mNode;
    mAnimTransforms.mNode.mPrev = &mAnimTransforms.mNode;
    mRootPane = NULL;
    mGroupContainer = NULL;
    mLayoutSize.x = 0.0f;
    mLayoutSize.y = 0.0f;
}

nw::dev::Stopwatch::Stopwatch(s32 groupId, const char* name)
{
    mLink.mNext = NULL;
    mLink.mPrev = NULL;
    mGroupId = groupId;
    mCallCount = 0;
    mName = name;
    mTotalTimeLow = 0;
    mTotalTimeHigh = 0;
    mStartTimeLow = 0;
    mMinTimeLow = -1;
    mMinTimeHigh = 0x7FFFFFFF;
    mStartTimeHigh = 0;
    mMaxTimeLow = 0;
    mMaxTimeHigh = 0;
    if ((sStopwatchListGuard & 1) == 0 && __cxa_guard_acquire(&sStopwatchListGuard)) {
        sStopwatchList.mCount = 0;
        sStopwatchList.mNode.mNext = &sStopwatchList.mNode;
        sStopwatchList.mNode.mPrev = &sStopwatchList.mNode;
    }
    sStopwatchList.insert(&sStopwatchList.mNode, &mLink);
}
