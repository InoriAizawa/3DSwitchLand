#pragma once

#include "Library/Scene/ISceneObjTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class BlockRail;
class BlockRailHolder;
struct S_0013E948_0;
struct S_C_003CCD78_4;
namespace al { class ActorInitInfo; }

// 0x74 bytes, as far as is known
struct S_0013E948_0
{
    u8 unk0[0x68];
    s32 unk68; // 68
    u8 unk6C[0x4];
    s32 unk70; // 70
};

// 0x8 bytes, as far as is known
struct S_C_003CCD78_4
{
    BlockRail* unk0; // 0
    s32 unk4; // 4
};

// Connects the block rails of a stage whose ends meet and closes the open ends.
// 0x10 bytes
class BlockRailHolder : public al::ISceneObj
{
public:
    BlockRailHolder(); // 00178B14
    virtual void initAfterPlacementSceneObj(const al::ActorInitInfo& info); // 00178A80 v04

    BlockRail** mRails; // 4
    s32 mRailNum; // 8
    s32 mMaxRailNum; // C
};

namespace rp { void tryConnectBlockRail(BlockRail* rail1, BlockRail* rail2); } // 0013E948
namespace rp { void createBlockRailTerminater(BlockRail* rail, const al::ActorInitInfo& info, const sead::Vector3f& trans, const sead::Vector3f& front); } // 0013EC24
namespace rp { void createBlockRailTerminaters(BlockRail* rail, const al::ActorInitInfo& info); } // 0013ED20
