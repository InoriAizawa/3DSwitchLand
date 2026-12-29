#include "Library/Resource/ResourceFind.hpp"

#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/System/SystemKit.hpp"
#include "Raw.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003A26F8[];
extern u8 data_003DAB74[];

al::Resource* al::findResource(const sead::SafeString& path)
{
    return alProjectInterface::getSystemKit()->mResourceSystem->findResourceCore(path, NULL);
}

void al::removeResourceCategory(const sead::SafeString& name)
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mResourceSystem->removeCategory(name);
}

void al::ResourceSystem::removeCategory(const sead::SafeString& name)
{
    sead::StrTreeMapNodeDelegate strTreeMapNodeDelegate;
    al::ResourceCategoryIter resourceCategoryIter;
    al::findResourceCategory(&resourceCategoryIter, this, name);
    s32 index = resourceCategoryIter.mIndex;
    al::ResourceCategoryBuffer* buffer = resourceCategoryIter.mBuffer;
    if (index != mCategories.mSize || (s32)buffer != (s32)this) {
        s32 capacity = buffer->mCapacity;
        al::ResourceCategory** buffer2 = buffer->mBuffer;
        s32 categoryIndex = buffer->mHead + index;
        if (capacity <= categoryIndex) categoryIndex -= capacity;
        sead::StrTreeMap* resources = &buffer2[categoryIndex]->unk90;
        copy<2>(&strTreeMapNodeDelegate.mFunction, (void*)data_003A26F8);
        strTreeMapNodeDelegate.unk0 = (s32)data_003DAB74;
        strTreeMapNodeDelegate.mObject = resources;
        sead::StrTreeMapNode* root = resources->mRoot;
        if (root) {
            sead::StrTreeMapNode* left = root->mLeft;
            if (left) sead::forEachStrTreeMapNodeToRemove(left, strTreeMapNodeDelegate);
            if (strTreeMapNodeDelegate.mObject && (strTreeMapNodeDelegate.mFunction != 0 || ((strTreeMapNodeDelegate.mFunctionAdjustment & 1) != 0 && strTreeMapNodeDelegate.mFunctionAdjustment != 0))) {
                s32 functionAdjustment = strTreeMapNodeDelegate.mFunctionAdjustment;
                s32 v6 = (s32)((u8*)strTreeMapNodeDelegate.mObject + (functionAdjustment >> 1));
                ((void (*)(s32, s32))((functionAdjustment & 1) == 0 ? strTreeMapNodeDelegate.mFunction : field<s32>(field<s32>(v6, 0x0), strTreeMapNodeDelegate.mFunction)))(v6, (s32)root);
            }
            sead::StrTreeMapNode* right = root->mRight;
            if (right) sead::forEachStrTreeMapNodeToRemove(right, strTreeMapNodeDelegate);
        }
        resources->mNodeNum = 0;
        void* work = resources->mWork;
        resources->mRoot = NULL;
        s32 maxNodeNum = resources->mMaxNodeNum;
        resources->mFreeNodes = (sead::StrTreeMapNode*)work;
        if (maxNodeNum - 1 > 0) {
            s32 v11 = 0;
            s32 restNodeNum = maxNodeNum - 1;
            do {
                restNodeNum--;
                field<s32>(work, v11 * 4) = (s32)((u8*)work + v11 * 4 + 0xA4);
                v11 += 0x29;
            } while (restNodeNum != 0);
        }
        field<s32>(work, maxNodeNum * 164 - 0xA4) = 0;
        resources->mWork = work;
        s32 size = mCategories.mSize;
        if (size > 0 && index >= 0 && size > index) {
            if (size - 1 > index) {
                do {
                    s32 capacity2 = mCategories.mCapacity;
                    s32 head = mCategories.mHead;
                    s32 v13 = index + 1;
                    s32 dstIndex = head + index;
                    if (capacity2 <= dstIndex) dstIndex -= capacity2;
                    s32 srcIndex = v13 + head;
                    if (capacity2 <= srcIndex) srcIndex -= capacity2;
                    al::ResourceCategory** buffer3 = mCategories.mBuffer;
                    index++;
                    buffer3[dstIndex] = buffer3[srcIndex];
                } while (mCategories.mSize - 1 > index);
            }
            mCategories.mSize--;
        }
    }
}

void al::setCurrentCategoryName(const char* name)
{
    alProjectInterface::getSystemKit()->mResourceSystem->mCurrentCategoryName = name;
}
