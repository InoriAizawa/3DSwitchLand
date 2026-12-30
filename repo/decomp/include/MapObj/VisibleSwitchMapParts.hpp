#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001E332C;
struct S_001E332C_;
class VisibleSwitchMapParts;
namespace al { class ActorInitInfo; }
namespace al { class FunctorBase; }
namespace al { class IUseStageSwitch; }

// 0x10 bytes, as far as is known
struct S_001E332C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_001E332C_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// Map parts that switch A shows and switch B hides, or the other way around.
// 0x60 bytes
class VisibleSwitchMapParts : public al::MapObjActor
{
public:
    VisibleSwitchMapParts(const sead::SafeString& name); // 001A154C
    virtual void init(const al::ActorInitInfo& info); // 001A146C v04
    void onSwitchOn(); // 001A13A4
    void onSwitchOff(); // 001A1418

};

namespace al { bool listenStageSwitchOnOffB(al::IUseStageSwitch* user, const al::FunctorBase& onSwitchOn, const al::FunctorBase& onSwitchOff); } // 001E332C
