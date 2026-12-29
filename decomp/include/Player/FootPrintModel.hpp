#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class FootPrintModel;
struct S_C_003D4B74_60;
namespace al { class ActorInitInfo; }
namespace al { class CollisionParts; }

// 0x74 bytes, as far as is known
struct S_C_003D4B74_60
{
    u8 unk0[0x50];
    s32 unk50; // 50
    u8 unk54[0xc];
    s32 unk60; // 60
    u8 unk64[0xc];
    s32 unk70; // 70
};

// One foot print. On collision that moves it goes along with it.
// 0x70 bytes
class FootPrintModel : public al::MapObjActor
{
public:
    FootPrintModel(const al::ActorInitInfo& info, const char* archiveName, const sead::SafeString& name); // 0031B7F4
    virtual void appear(); // 0026D618 v0C
    virtual void control(); // 0031B778 v4C

    al::CollisionParts* mFollowParts; // 60
    sead::Vector3f mFollowPartsTrans; // 64
};
