#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ButtonBase;
class ButtonGroupEntry;
class ButtonGroupNrvActive;
class ButtonIdSet;
struct S_0025EBAC_0;
struct S_0025ED20_18;
struct S_0025ED40_0;
struct S_00328AFC;
namespace al { class NerveKeeper; }

// 0x8 bytes, as far as is known
class ButtonGroupEntry
{
public:
    ButtonGroupEntry(ButtonBase* button, s32 id); // 00170F18

    ButtonBase* mButton; // 0
    ButtonIdSet* mIdSet; // 4
};

// 0xc bytes, as far as is known
struct S_0025EBAC_0
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

// 0x14 bytes, as far as is known
struct S_0025ED20_18
{
    u8 unk0[0x14];
};

// 0x8 bytes, as far as is known
struct S_0025ED40_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00328AFC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
class ButtonGroupNrvActive : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035FC8C v00

};

namespace al { sead::Vector3f* isPadTriggerLeftStickDown(s32 a1); } // 0025ECD8
namespace al { sead::Vector3f* isPadTriggerLeftStickUp(s32 a1); } // 0025ECE0
