#pragma once

#include "Library/LiveActor/HitSensorType.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class JMapData;
class JMapInfo;
class JMapInfoIter;
struct S_0024EE5C_0;
struct S_0024EEDC_0;
struct S_0024EF9C_0_0;
struct S_0024EFC4_0;
struct S_0024F124_4;
struct S_0024F124_8;
namespace al { class HitSensor; }
namespace al { class HitSensorKeeper; }
namespace al { class LiveActor; }
namespace al { class PadReplayWrapper; }
namespace al { class Triangle; }

// 0xc bytes, as far as is known
struct S_0024EFC4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0024F124_4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0024F124_8
{
    al::HitSensor* unk0; // 0
};

// 0xc bytes, as far as is known
class al::HitSensorKeeper
{
public:
    HitSensorKeeper(s32 maxSensorNum); // 001CCEDC
    void attackSensor(); // 001CCDE0
    void validate(); // 001CCEA4
    void invalidateBySystem(); // 0024AE00
    void validateBySystem(); // 0024B8F8
    al::HitSensor* getSensor(const char* name); // 0024EDEC
    void update(); // 00258734
    al::HitSensor* getSensor(s32 index); // 00332A34
    void invalidate(); // 001CCDA8
    al::HitSensor* addSensor(al::LiveActor* actor, const char* name, HitSensorType type, f32 radius, u16 maxSensorNum, sead::Vector3f* followPos, sead::Matrix34f* followMtx, const sead::Vector3f& offset); // 0024F124

    s32 mMaxSensorNum; // 0
    s32 mSensorNum; // 4
    al::HitSensor** mSensors; // 8
};

// 0x8 bytes, as far as is known
class JMapInfo
{
public:
    JMapInfo(); // 001EB798
    bool attach(void* data); // 001EB784
    bool getValueFast(s32 entryIndex, s32 itemIndex, s32* value); // 0024EE5C
    s32 searchItemInfo(const char* key); // 0024EEDC

    JMapData* mData; // 0
    const char* mName; // 4
};

// 0x4 bytes, as far as is known
struct S_0024EF9C_0_0
{
    S_0024EF9C_0_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_0024EE5C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x14 bytes, as far as is known
struct S_0024EEDC_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x8];
    s32 unk10; // 10
};

// An entry of a table; no table and -1 mean none.
// 0x8 bytes, as far as is known
class JMapInfoIter
{
public:
    JMapInfo* mInfo; // 0
    s32 mIndex; // 4
};

namespace al { void getTriangleAttributes(JMapInfoIter* out, const al::Triangle& triangle); } // 0024EF9C
namespace al { al::PadReplayWrapper* getPadReplayWrapper(s32 port); } // 0024EFC4
namespace al { s32 getSoundPlayerId(s32 soundId); } // 0024F1A8
