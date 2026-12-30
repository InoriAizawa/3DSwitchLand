#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_002670D0;
struct S_0026712C;
struct S_002671CC;
namespace al { class ActorInitInfo; }
namespace al { class ByamlIter; }
namespace al { class LiveActor; }
namespace al { class SceneObjHolder; }

// 0x4 bytes, as far as is known
struct S_002670D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026712C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002671CC
{
    s32 unk0; // 0
};

namespace al { bool tryGetArg2(s32* arg, const al::ByamlIter& iter); } // 002670D0
namespace al { bool tryGetArg1(s32* arg, const al::ByamlIter& iter); } // 0026712C
namespace al { void setTransOffsetLocalDir(al::LiveActor* actor, const sead::Quatf& quat, const sead::Vector3f& trans, s32 axis, f32 distance); } // 00267184
namespace al { bool tryGetArg5(s32* arg, const al::ActorInitInfo& info); } // 002671CC
namespace al { al::SceneObjHolder* getCurrentSceneObjHolder(); } // 00267228
namespace al { al::SceneObjHolder* getSceneObjHolder(); } // 0026722C
