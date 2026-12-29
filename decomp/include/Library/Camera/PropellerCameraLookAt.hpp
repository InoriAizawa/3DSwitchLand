#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00253C34_8;
struct S_00253C34_8_0;
struct S_00253C54;
namespace al { class ActorInitInfo; }
namespace al { class AreaObj; }
namespace al { class ByamlIter; }

// 0xc bytes, as far as is known
struct S_00253C34_8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00253C54
{
    sead::SafeString* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00253C34_8
{
    S_00253C34_8_0* unk0; // 0
};

namespace al { bool checkAreaObjArrowCollision(sead::Vector3f* outHitPos, al::AreaObj* areaObj, const sead::Vector3f& start, const sead::Vector3f& end); } // 00253C34
namespace al { bool tryGetStringArg(const char**out, const al::ByamlIter& iter, const char* key); } // 00253C54
namespace rp { bool isPlayerWearPropeller(); } // 00253CD4
namespace al { bool normalizeOrFront(sead::Vector3f* outVec, const sead::Vector3f& vec); } // 00253E58
namespace al { void tryGetChildTrans(sead::Vector3f* trans, const al::ActorInitInfo& info, s32 index); } // 00253E9C
namespace al { bool turnQuatFrontToDir(sead::Quatf* outQuat, const sead::Quatf& quat, const sead::Vector3f& dir, f32 maxRadian); } // 00253F8C

extern char sEmptyArg[1];
extern char sHyphenArg[2];
