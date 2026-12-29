#pragma once

#include "Library/Resource/ResourceCategoryName.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00101C8C_;
struct S_00101C8C__0;
struct S_00102270_;
struct S_00102270__;
namespace al { class ByamlIter; }
namespace al { class Resource; }
namespace al { class ResourceCategory; }
namespace al { class ResourceSystem; }

// 0x4 bytes, as far as is known
struct S_00101C8C_
{
    S_00101C8C__0* unk0; // 0
};

// 0x3c bytes, as far as is known
struct S_00101C8C__0
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

// Archives by categories; what belongs to one is loaded and freed together.
// 0xb4 bytes, as far as is known
class al::ResourceSystem
{
public:
    ResourceSystem(); // 001020C0
    void* addCategory(const sead::SafeString& name, s32 num, sead::Heap* heap); // 00290858
    al::Resource* findResourceCore(const sead::SafeString& name, al::ResourceCategoryIter* categoryIter); // 00290690
    al::Resource* createResource(const sead::SafeString& name, al::ResourceCategory* category); // 00290B10
    al::Resource* findOrCreateResource(const sead::SafeString& path); // 00243274
    void removeCategory(const sead::SafeString& name); // 001CADCC
    void loadCategory(const sead::SafeString& category); // 001CAFDC
    bool isEmptyCategory(const sead::SafeString& name); // 001CB1FC
    void createCategoryShader(const sead::SafeString& category); // 001CB284
    const char* findCategoryName(const sead::SafeString& path); // 0024BC5C

    al::ResourceCategoryBuffer mCategories; // 0
    al::ResourceCategory* mCategoryStorage[16]; // 10
    al::ByamlIter* mCategoryTable; // 50
    const char* mCurrentCategoryName; // 54
    u8 unk58[0x5c];
};

// 0x8 bytes, as far as is known
struct S_00102270_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00102270__
{
    s32 unk0; // 0
    s32 unk4; // 4
};

namespace al { void createCategoryResourceAll(const sead::SafeString& categoryName); } // 00101E64
