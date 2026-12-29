#pragma once

#include "Library/Sead/TickTime.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00248E1C;
struct S_002E3C8C_8;
struct S_002E3CC4_0;
struct S_002E3CC4_18;
struct S_002E3CC4_C;
struct S_002E4494_;
struct S_002E4494_854;
struct S_002E4494_858;
struct S_002E4494_870;
struct S_002E4BDC_10;
struct S_002E4BDC_41C;
struct S_002E4BDC_420;
struct S_002E4BDC_424;
struct S_002E54A4_0_4;
struct S_002E54A4_4;
struct S_002E597C_118;
struct S_002EA170;
struct S_002EA290_2614;
struct S_002EA290_2614_28;
namespace al { class CommandListPatch; }
namespace al { class CommandListPatcher; }
namespace al { class EffectDrawerParam; }
namespace nn { namespace gr { class Texture; } }
namespace nw { namespace eft { class CompactCombinerCommand; } }
namespace nw { namespace eft { class Config; } }
namespace nw { namespace eft { class Editor; } }
namespace nw { namespace eft { class EmitterData; } }
namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class EmitterSet; } }
namespace nw { namespace eft { class Handle; } }
namespace nw { namespace eft { class PtclInstance; } }
namespace nw { namespace eft { class PtclStripe; } }
namespace nw { namespace eft { class Renderer; } }
namespace nw { namespace eft { class ResHeader; } }
namespace nw { namespace eft { class Resource; } }
namespace nw { namespace eft { class System; } }
namespace sead { class Matrix44f; }

// 0x8 bytes, as far as is known
class al::EffectDrawerParam
{
public:
    s32 mBufferSizeShift; // 0
    s32 mRequestNum; // 4
};

// Emitter sets are used over and over, so the handle only counts while the set still has the number that it had.
// 0x8 bytes, as far as is known
class nw::eft::Handle
{
public:
    nw::eft::EmitterSet* mEmitterSet; // 0
    s32 mEmitterSetId; // 4
};

// 0x8 bytes, as far as is known
struct S_00248E1C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_002E3C8C_8
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_002E3CC4_C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x24 bytes, as far as is known
struct S_002E3CC4_18
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_002E4494_870
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_002E3CC4_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xb4 bytes, as far as is known
struct S_002E4BDC_41C
{
    u8 unk0[0xa4];
    s32 unkA4; // A4
    u8 unkA8[0xc];
};

// 0x124 bytes, as far as is known
struct S_002E4BDC_420
{
    u8 unk0[0x114];
    s32 unk114; // 114
    u8 unk118[0xc];
};

// 0x2688 bytes, as far as is known
struct S_002E4BDC_424
{
    u8 unk0[0x2614];
    s32 unk2614; // 2614
    u8 unk2618[0x70];
};

// 0x10 bytes, as far as is known
struct S_002E4BDC_10
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x8];
};

// 0x4 bytes, as far as is known
struct S_002E54A4_4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002E4494_858
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002E4494_854
{
    u8 unk0[0x4];
};

// 0x8cc bytes, as far as is known
class nw::eft::System
{
public:
    System(nw::eft::Config* config); // 002E5C8C
    u32* beginRender(u32* command, const sead::Matrix44f& projection, const sead::Matrix34f& view, const sead::Matrix34f& billboardView); // 002E4998
    u32* endRender(u32* command); // 002EA918
    void entryResource(sead::Heap* heap, void* resource, s32 resourceIndex, s32 a4); // 002E4AB8
    void reset(); // 002E4BDC
    s32 SearchEmitterSetID(const sead::SafeString& name, s32 resId); // 0036EA60
    u32* renderStripe(u32* command, s32 groupId); // 002E4494
    u32* endCommandList(u32* command, void* commandListTop); // 002E4A78
    void setStripeBuffer(void* vertexBuffer, void* indexBuffer, s32 maxVertexNum); // 002E5434
    nw::eft::PtclStripe* allocStripe(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle); // 002E597C
    u32* renderEmitter(u32* command, s32 groupId); // 002E5AD4
    u32* endRenderParticle(u32* command); // 002E5B94
    u32* beginRenderParticle(u32* command); // 002E5C10
    u32* beginRenderStripe(u32* command); // 002EA6D8
    u32* endRenderStripe(u32* command); // 002EA8D4
    void warn(const char* message); // 002200F4
    void recreateEmitterSets(nw::eft::EmitterData** emitters, s32 emitterNum, s32 resourceId, s32 emitterSetId, bool isKillOnly); // 0021F2A4
    nw::eft::PtclInstance* allocParticle(); // 0021FFC4
    void killEmitter(nw::eft::EmitterInstance* emitter); // 002201BC
    void freeStripe(nw::eft::PtclStripe* stripe); // 002E49F4
    void recreateEmitterSet(nw::eft::EmitterSet* emitterSet, s32 resourceId, s32 emitterSetId, s32 groupId); // 002E4E10
    bool createEmitterSet(nw::eft::Handle* handle, const sead::Matrix34f& mtx, s32 emitterSetId, s32 resourceId, s32 groupId, u32 emitterMask); // 002E54A4

    sead::Heap* mHeap; // 0
    nw::eft::Resource** mResources; // 4
    s32 mResourceNum; // 8
    nw::eft::Editor* mEditor; // C
    nw::eft::EmitterSet* mEmitterSets; // 10
    s32 mMaxEmitterSetNum; // 14
    s32 mEmitterSetNumMask; // 18
    nw::eft::EmitterInstance* mEmitterGroups[256]; // 1C
    nw::eft::EmitterInstance* mEmitters; // 41C
    nw::eft::PtclInstance* mParticles; // 420
    nw::eft::PtclStripe* mStripes; // 424
    nw::eft::PtclStripe* mStripeGroups[256]; // 428
    u8 unk828; // 828
    u8 unk829[0x3];
    s32 mLastEmitterIndex; // 82C
    s32 mLastParticleIndex; // 830
    s32 mLastEmitterSetIndex; // 834
    s32 mLastStripeIndex; // 838
    s32 mMaxEmitterNum; // 83C
    s32 mMaxParticleNum; // 840
    s32 mMaxStripeNum; // 844
    s32 mEmitterNumMask; // 848
    s32 mParticleNumMask; // 84C
    s32 mStripeNumMask; // 850
    s32 mRenderedEmitterNum; // 854
    s32 mRenderedStripeEmitterNum; // 858
    s32 mRenderedParticleNum; // 85C
    s32 mRenderedStripeParticleNum; // 860
    s32 mCreatedEmitterSetNum; // 864
    s32 mFreeEmitterNum; // 868
    s32 mCreatedParticleNum; // 86C
    s32 mRenderedStripeNum; // 870
    s32 mRenderedStripeVertexNum; // 874
    nw::eft::Renderer* mRenderer; // 878
    sead::Matrix34f mTransMtx; // 87C
    s32 mCreateId; // 8AC
    u8 unk8B0[0x8];
    sead::TickTime mLastWarnTime; // 8B8
    void* mEmitterCalcs[3]; // 8C0
};

// 0x2c bytes, as far as is known
struct S_002EA170
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    u8 unkC[0x4];
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    u8 unk1C[0x4];
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
};

// 0x1c bytes, as far as is known
class nw::eft::ResHeader
{
public:
    u8 unk0[0x8];
    s32 mEmitterSetNum; // 8
    u8 unkC[0x4];
    s32 mNameTableOffset; // 10
    s32 mTextureTableOffset; // 14
    s32 mTextureTableSize; // 18
};

// 0x120 bytes, as far as is known
struct S_002E597C_118
{
    u8 unk0[0x11c];
    nw::eft::PtclInstance* unk11C; // 11C
};

// Fills in how long the parts of a command list are once that is known, and flushes the memory of commands.
// 0x18 bytes, as far as is known
class al::CommandListPatcher
{
public:
    CommandListPatcher(s32 maxPatchNum); // 00102960
    void flush(); // 001DC530
    void addFlushRange(void* address, u32 size); // 001DC56C
    void apply(s32 commandList); // 001DC6AC
    bool isPatching(); // 0033518C
    bool tryAddCall(void* commands, s32 size); // 001DC5C8

    al::CommandListPatch* mPatches; // 0
    s32 mMaxPatchNum; // 4
    s32 mPatchNum; // 8
    u8* mFlushStart; // C
    u8* mFlushEnd; // 10
    bool mIsPatching; // 14
    bool mIsPatchingNext; // 15
    u8 unk16[0x2];
};

// 0x10 bytes, as far as is known
struct S_002E4494_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_002E54A4_0_4
{
    u8 unk0[0x4];
};

// 0x204 bytes, as far as is known
struct S_002EA290_2614
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x20];
    S_002EA290_2614_28* unk28; // 28
    u8 unk2C[0x64];
    s32 unk90; // 90
    u8 unk94[0x4];
    s32 unk98; // 98
    u8 unk9C[0xc];
    f32 unkA8; // A8
    f32 unkAC; // AC
    f32 unkB0; // B0
    u8 unkB4[0x24];
    f32 unkD8; // D8
    f32 unkDC; // DC
    f32 unkE0; // E0
    u8 unkE4[0x50];
    s32 unk134; // 134
    u8 unk138[0xca];
    u16 unk202; // 202
};

// 0xb4 bytes, as far as is known
struct S_002EA290_2614_28
{
    s32 unk0; // 0
    u8 unk4[0x4];
    u8 unk8; // 8
    u8 unk9[0x9f];
    f32 unkA8; // A8
    f32 unkAC; // AC
    f32 unkB0; // B0
};

namespace al { bool isCommandListPatched(); } // 00248CBC
s32 getGfxMemoryAlignment(s32 aim); // 00248D38
namespace al { void flushCommandList(void* address, s32 size); } // 00248DD8
u32* writeCommandJump(u32* commands, bool isSecondBuffer); // 00248E1C
namespace nw { namespace eft { void initStripeIndexBuffer(u16* indexBuffer, s32 num); } } // 002E5B9C

extern bool sIsFlushGathered;
extern sead::Random* sGlobalRandom;
extern s32 sEmitterFogMode;
extern nn::gr::Texture* sEmitterLastTexture;
extern u8 sEmitterLastCombinerType;
extern u8 sEmitterLastBlendType;
extern u8 sEmitterLastDepthTestType;
extern nw::eft::CompactCombinerCommand sCompactCombinerCommands[28];
