#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class KickStoneStateHoleNrvFall;
struct S_C_003C0EF8_1C;
namespace al { class IUseNerve; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_C_003C0EF8_1C
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
class KickStoneStateHoleNrvFall : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00186790 v00

};

namespace al { f32 calcNerveEaseInValue(al::IUseNerve* user, s32 startStep, s32 endStep, f32 start, f32 end); } // 001DE3A0
