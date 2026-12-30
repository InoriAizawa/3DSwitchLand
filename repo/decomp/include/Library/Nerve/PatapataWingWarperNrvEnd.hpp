#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class PatapataWingWarperNrvEnd;
class PlayerPuppet;
struct S_00118C80;
struct S_00118C80_;
namespace al { class Camera; }
namespace al { class NerveKeeper; }

// 0x144 bytes, as far as is known
struct S_00118C80
{
    al::Camera* unk0; // 0
    u8 unk4[0xc];
    sead::Matrix34f* unk10; // 10
    u8 unk14[0x12c];
    s8 unk140; // 140
    u8 unk141[0x3];
};

// 0xc bytes, as far as is known
struct S_00118C80_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
class PatapataWingWarperNrvEnd : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036432C v00

};

namespace rp { void setPuppetVelocity(PlayerPuppet* puppet, const sead::Vector3f& velocity); } // 00118C80
namespace rp { void endJingle(const char* bgmName); } // 001D5924
namespace rp { bool isWipeAlive(); } // 002CCA04
namespace rp { void startSpotlight(); } // 002CDE74
