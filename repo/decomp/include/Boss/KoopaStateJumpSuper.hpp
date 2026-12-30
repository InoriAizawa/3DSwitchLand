#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class Koopa;
class KoopaStateJumpSuper;
class KoopaStateJumpSuperNrvStart;
namespace al { class IUseNerve; }

// The long jump back to the next place; he changes his size on the way.
// 0x18 bytes
class KoopaStateJumpSuper : public al::NerveStateBase
{
public:
    KoopaStateJumpSuper(Koopa* koopa); // 0018DE8C
    virtual void appear(); // 0018DE38 v10

    Koopa* mKoopa; // C
    f32 mStartScale; // 10
    f32 mEndScale; // 14
};

namespace al { f32 calcNerveValue(al::IUseNerve* user, s32 startStep, s32 endStep, f32 start, f32 end); } // 00277998

extern KoopaStateJumpSuperNrvStart sKoopaStateJumpSuperNrvStart;
