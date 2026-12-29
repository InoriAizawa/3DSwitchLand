#pragma once

#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class Decompressor; }
namespace sead { class Resource; }
namespace sead { class ResourceFactory; }
namespace sead { class ResourceLoadArg; }
namespace sead { class ResourceMgr; }

// 0x44 bytes, as far as is known
class sead::ResourceMgr
{
public:
    ResourceMgr(); // 0010488C
    static sead::ResourceMgr* createInstance(sead::Heap* heap); // 00103168
    void registerDecompressor(sead::Decompressor* decompressor, const sead::SafeString& extension); // 001031C4
    void registerFactory(sead::ResourceFactory* factory, const sead::SafeString& extension); // 00292AAC
    void postCreate(); // 002DA254
    void removePostCreateResource_(sead::Resource* resource); // 002DA2E4
    void addResource_(sead::Resource* resource); // 00222D18
    void removeResource_(sead::Resource* resource); // 00222CDC
    sead::Resource* tryLoad(const sead::ResourceLoadArg& arg, const sead::SafeString& factoryName, sead::Decompressor* decompressor); // 00289C98
    sead::ResourceFactory* findFactory(const sead::SafeString& extension); // 0010B2F8
    void unregisterFactory(sead::ResourceFactory* factory); // 00222840
    void unregisterDecompressor(sead::Decompressor* decompressor); // 00223B50

    u8 unk0[0x10];
    sead::ListImpl mFactories; // 10
    sead::ListImpl mResources; // 1C
    sead::ListImpl mPostCreateResources; // 28
    sead::ListImpl mDecompressors; // 34
    sead::ResourceFactory* mDefaultFactory; // 40
};
