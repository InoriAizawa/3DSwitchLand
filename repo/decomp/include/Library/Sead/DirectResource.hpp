#pragma once

#include "Library/Sead/Resource.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class DirectResource; }

// A resource that is its file's data; bit 0 of mSettingFlags says that the data has to be freed.
// 0x30 bytes
class sead::DirectResource : public sead::Resource
{
public:
    SEAD_RTTI_OVERRIDE(sead::DirectResource, sead::Resource);
    DirectResource(); // 00222F9C
    ~DirectResource(); // 00222F48
    virtual s32 getLoadDataAlignment(); // 0036E2A4 v10
    virtual void doCreate_(u8* buffer, u32 bufferSize, sead::Heap* heap); // 002DD288 v14

    u8* mRawData; // 20
    u32 mRawSize; // 24
    u32 mBufferSize; // 28
    s32 mSettingFlags; // 2C
};
