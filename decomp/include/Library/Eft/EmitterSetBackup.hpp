#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

struct S_002EB680__14;
namespace nn { namespace gr { class Texture; } }
namespace nw { namespace eft { class EmitterSetBackup; } }
namespace nw { namespace eft { class ResEmitter; } }
namespace nw { namespace eft { class ResEmitterSetData; } }
namespace nw { namespace eft { class ResTexture; } }

// What an emitter set of a resource was before the effect editor's data replaced it.
// 0x1c bytes, as far as is known
class nw::eft::EmitterSetBackup
{
public:
    nw::eft::ResEmitterSetData* mData; // 0
    s32 mResourceId; // 4
    s32 mEmitterSetId; // 8
    const char* mName; // C
    s32 mEmitterNum; // 10
    nw::eft::ResEmitter* mEmitters; // 14
    s32 mUserData; // 18
};

// 0x10 bytes, as far as is known
class nw::eft::ResTexture
{
public:
    u16 mWidth; // 0
    u16 mHeight; // 2
    u16 mFormat; // 4
    u8 mMipmapNum; // 6
    u8 mWrapModes; // 7
    u8 mFilterType; // 8
    u8 unk9[0x7];
};

// 0x10 bytes, as far as is known
struct S_002EB680__14
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
};

namespace nw { namespace eft { nn::gr::Texture* createTexture(sead::Heap* heap, void* image, nw::eft::ResTexture* info); } } // 002EB55C
