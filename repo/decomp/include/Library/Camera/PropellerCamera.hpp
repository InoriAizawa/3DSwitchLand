#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_C_003CED1C_10;
namespace al { class PropellerCamera; }
namespace sead { class LookAtCamera; }

// 0x34 bytes, as far as is known
struct S_C_003CED1C_10
{
    s32 unk0; // 0
    sead::Matrix34f unk4; // 4
};

// Looks at the player from farther away during a flight with the propeller box.
// 0x14 bytes
class al::PropellerCamera : public al::NerveExecutor
{
public:
    PropellerCamera(); // 00194988
    void reset(); // 001941E8
    void update(sead::LookAtCamera* lookAtCamera, bool* isEnable); // 00194828
    void exeFallStart(); // 001941FC
    void exeFly(); // 001946EC
    void calcLookAt(sead::Vector3f* pos, sead::Vector3f* at, f32 angleV); // 00253D00

    bool* mIsEnable; // 8
    sead::LookAtCamera* mLookAtCamera; // C
    sead::LookAtCamera* mStartLookAtCamera; // 10
};

extern u8 data_003D9628[];
extern u8 data_003DA854[];
