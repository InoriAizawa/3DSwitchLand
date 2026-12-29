#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerBindPuppet;
struct S_0026739C;
struct S_0026739C_0;
struct S_00267E04;
struct S_00267E04_0;
namespace al { class AreaObj; }
namespace al { class AreaObjGroup; }
namespace al { class CollisionPartsFilterBase; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class SphereHitInfo; }
namespace al { class TriangleFilterBase; }

// 0x4 bytes, as far as is known
struct S_0026739C
{
    S_0026739C_0* unk0; // 0
};

// 0x124 bytes, as far as is known
struct S_0026739C_0
{
    u8 unk0[0x120];
    al::HitSensor* unk120; // 120
};

// 0x4 bytes, as far as is known
struct S_00267E04
{
    S_00267E04_0* unk0; // 0
};

// 0x50 bytes, as far as is known
struct S_00267E04_0
{
    u8 unk0[0x4c];
    s32 unk4C; // 4C
};

namespace al { al::HitSensor* getConnectedSensor(const al::SphereHitInfo& info); } // 0026739C
namespace al { s32 checkStrikeSphere_002673A8(const sead::Vector3f& position, al::CollisionPartsFilterBase* partsFilter, al::TriangleFilterBase* triangleFilter, f32 radius); } // 002673A8
namespace rp { void turnToDirDegree(al::LiveActor* actor, const sead::Vector3f& dir, f32 degree); } // 002673FC
namespace rp { al::AreaObj* tryFindPlayerAreaObj(al::AreaObjGroup* group); } // 00267704
namespace al { bool makeQuatRotationLimit(sead::Quatf* quat, const sead::Vector3f& from, const sead::Vector3f& to, f32 limitRadian); } // 00267730
namespace al { void calcJointPos(sead::Vector3f* outPos, al::LiveActor* actor, const char* jointName); } // 002677EC
namespace al { bool isActionPlaying(al::LiveActor* actor, const char* actionName); } // 0026792C
namespace al { void setVelocityBlowDir(al::LiveActor* actor, const sead::Vector3f& dir, f32 speedH, f32 speedV); } // 0026796C
namespace al { void calcVelocityBlowDir(sead::Vector3f* velocity, al::LiveActor* actor, const sead::Vector3f& dir, f32 speedH, f32 speedV); } // 002679AC
namespace rp { bool isPlayerInAreaGroup(al::AreaObjGroup* group); } // 00267A60
namespace al { bool isFaceToTargetDegreeH(al::LiveActor* actor, const sead::Vector3f& target, const sead::Vector3f& front, f32 degree); } // 00267B64
namespace al { s32 getAreaObjArg0(al::AreaObj* areaObj); } // 00267C14
namespace al { bool turnVecToVecCos(sead::Vector3f* out, const sead::Vector3f& vec, const sead::Vector3f& target, const sead::Vector3f& up, f32 cosLimit, f32 sideRate); } // 00267C54
namespace al { void normalize(sead::Vector3f* outVec, const sead::Vector3f& vec); } // 00267DE8
namespace rp { void setPuppetAnimRate(PlayerBindPuppet* puppet, f32 rate); } // 00267E04
