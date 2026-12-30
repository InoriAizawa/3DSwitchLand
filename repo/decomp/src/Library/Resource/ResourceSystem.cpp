#include "Library/Resource/ResourceSystem.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Resource/ArchiveLoad.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/System/SystemKit.hpp"
#include "Raw.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003A2700[];
extern u8 data_003DAB68[];

void al::ResourceSystem::loadCategory(const sead::SafeString& category)
{
    s32 b100[53];
    al::findResourceCategory((al::ResourceCategoryIter*)((s32)b100 + 8), this, category);
    s32 v3 = field<s32>(b100, 0xC);
    if (field<s32>(b100, 0x8) != mCategories.mSize || (u32)v3 != (u32)(s32)this) {
        s32 i = 0;
        if (mCategoryTable->getSize() > 0) {
            do {
                new ((void*)((s32)b100 + 0xC0)) al::ByamlIter();
                if (mCategoryTable->tryGetIterByIndex((al::ByamlIter*)((s32)b100 + 0xC0), i)) {
                    field<s32>(b100, 0x98) = 0;
                    if (((al::ByamlIter*)((s32)b100 + 0xC0))->tryGetStringByKey((const char**)((s32)b100 + 0x98), "Category") && al::isEqualString((const char*)field<s32>(b100, 0x98), category.cstr())) {
                        new ((void*)((s32)b100 + 0xC8)) al::ByamlIter();
                        if (((al::ByamlIter*)((s32)b100 + 0xC0))->tryGetIterByKey((al::ByamlIter*)((s32)b100 + 0xC8), "Arcs")) {
                            field<u8>(b100, 0xA8) = 0;
                            ((al::ByamlIter*)((s32)b100 + 0xC0))->tryGetBoolByKey((bool*)((s32)b100 + 0xA8), "Localized");
                            s32 j = 0;
                            if (((al::ByamlIter*)((s32)b100 + 0xC8))->getSize() > 0) {
                                do {
                                    field<s32>(b100, 0xBC) = 0;
                                    if (((al::ByamlIter*)((s32)b100 + 0xC8))->tryGetStringByIndex((const char**)((s32)b100 + 0xBC), j)) {
                                        field<s32>(b100, 0x4) = (s32)b100 + 0xC;
                                        field<s32>(b100, 0x8) = 128;
                                        field<u8>(b100, 0x8B) = 0;
                                        u8 v13 = field<u8>(b100, 0xA8);
                                        field<u8>(b100, 0xC) = 0;
                                        field<s32>(b100, 0x0) = (s32)data_003D7ABC;
                                        if (v13 != 0) {
                                            al::makeLocalizedArchivePath((sead::BufferedSafeString*)b100, (const char*)field<s32>(b100, 0xBC));
                                            field<s32>(b100, 0xBC) = (s32)((sead::SafeString*)b100)->cstr();
                                        }
                                        al::loadArchive((const char*)field<s32>(b100, 0xBC));
                                    }
                                    j++;
                                } while (((al::ByamlIter*)((s32)b100 + 0xC8))->getSize() > j);
                            }
                        }
                    }
                }
                i++;
            } while (mCategoryTable->getSize() > i);
        }
    }
}

bool al::isEmptyResourceCategory(const sead::SafeString& name)
{
    return alProjectInterface::getSystemKit()->mResourceSystem->isEmptyCategory(name);
}

bool al::ResourceSystem::isEmptyCategory(const sead::SafeString& name)
{
    al::ResourceCategoryIter resourceCategoryIter;
    s32 isEmpty;
    al::findResourceCategory(&resourceCategoryIter, this, name);
    s32 index = resourceCategoryIter.mIndex;
    al::ResourceCategoryBuffer* buffer = resourceCategoryIter.mBuffer;
    if (index != mCategories.mSize || (s32)buffer != (s32)this) {
        s32 capacity = buffer->mCapacity;
        al::ResourceCategory** buffer2 = buffer->mBuffer;
        s32 categoryIndex = buffer->mHead + index;
        if (capacity <= categoryIndex) categoryIndex -= capacity;
        if (buffer2[categoryIndex]->unk90.mNodeNum != 0) {
            isEmpty = 0;
            return isEmpty;
        }
    }
    isEmpty = 1;
    return isEmpty;
}

void al::createCategoryShader(const sead::SafeString& category)
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mResourceSystem->createCategoryShader(category);
}

void al::ResourceSystem::createCategoryShader(const sead::SafeString& category)
{
    al::ResourceCategoryIter resourceCategoryIter2;
    nw::gfx::ResGraphicsFile* b4c;
    sead::StrTreeMapNodeDelegate delegate;
    s32 b30[2];
    al::ResourceCategoryIter resourceCategoryIter;
    al::findResourceCategory(&resourceCategoryIter2, this, category);
    s32 index = resourceCategoryIter2.mIndex;
    al::ResourceCategoryBuffer* buffer = resourceCategoryIter2.mBuffer;
    if (index != mCategories.mSize || (s32)buffer != (s32)this) {
        al::Resource* resource = findResourceCore("ObjectData/Shader", NULL);
        if (!resource) {
            const char* currentCategoryName = findCategoryName("ObjectData/Shader");
            if (!currentCategoryName) {
                currentCategoryName = mCurrentCategoryName;
                if (!currentCategoryName) currentCategoryName = "\203\126\201\133\203\223" /* シーン */;
            }
            al::findResourceCategory(&resourceCategoryIter, this, currentCategoryName);
            al::ResourceCategoryBuffer* buffer2 = resourceCategoryIter.mBuffer;
            s32 capacity = buffer2->mCapacity;
            al::ResourceCategory** buffer3 = buffer2->mBuffer;
            s32 categoryIndex = resourceCategoryIter.mIndex + buffer2->mHead;
            if (capacity <= categoryIndex) categoryIndex -= capacity;
            resource = createResource("ObjectData/Shader", buffer3[categoryIndex]);
        }
        al::setupResourceGraphicsFile(resource, "Shader.bcsdr", NULL, false);
        s32 capacity2 = buffer->mCapacity;
        nw::gfx::ResGraphicsFile* graphicsFile = resource->mGraphicsFile;
        s32 categoryIndex2 = buffer->mHead + index;
        if (capacity2 <= categoryIndex2) categoryIndex2 -= capacity2;
        al::ResourceCategory* buffer4 = buffer->mBuffer[categoryIndex2];
        b4c = graphicsFile;
        field<s32>(b30, 0x0) = (s32)&b4c;
        copy<2>(&delegate.mFunction, (void*)data_003A2700);
        delegate.unk0 = (s32)data_003DAB68;
        delegate.mObject = b30;
        sead::StrTreeMapNode* root = buffer4->unk90.mRoot;
        if (root) {
            sead::StrTreeMapNode* left = root->mLeft;
            if (left) sead::forEachStrTreeMapNode(left, delegate);
            if (delegate.mObject && (delegate.mFunction != 0 || ((delegate.mFunctionAdjustment & 1) != 0 && delegate.mFunctionAdjustment != 0))) {
                s32 functionAdjustment = delegate.mFunctionAdjustment;
                s32 v14 = (s32)((u8*)delegate.mObject + (functionAdjustment >> 1));
                ((void (*)(s32, s32))((functionAdjustment & 1) == 0 ? delegate.mFunction : field<s32>(field<s32>(v14, 0x0), delegate.mFunction)))(v14, (s32)root);
            }
            sead::StrTreeMapNode* right = root->mRight;
            if (right) sead::forEachStrTreeMapNode(right, delegate);
        }
    }
}
