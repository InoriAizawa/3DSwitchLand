#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class ButtonGroup;
struct S_0027B924;
struct S_0027B924_;
struct S_0027B924_18;
namespace al { class LayoutActor; }

// 0x4c bytes, as far as is known
struct S_0027B924_
{
    u8 unk0[0x44];
    s32 unk44; // 44
    s32 unk48; // 48
};

// 0x4 bytes, as far as is known
struct S_0027B924_18
{
    S_0027B924* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_0027B924
{
    u8 unk0[0x18];
    S_0027B924_18* unk18; // 18
};

namespace rp { void invalidateButton(ButtonGroup* group, s32 id); } // 0027B914
namespace al { void setPaneMiiTexture(al::LayoutActor* layout, const sead::SafeString& paneName, void* texture); } // 0027B924
