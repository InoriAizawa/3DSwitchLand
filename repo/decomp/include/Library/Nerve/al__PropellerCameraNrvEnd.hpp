#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

struct S_C_003ADE54_10;
struct S_C_003ADE54_4;
namespace al { class NerveKeeper; }
namespace al { class PropellerCameraNrvEnd; }
namespace al { class PropellerCameraNrvStandBy; }
namespace al { class PropellerCameraNrvWait; }

// 0x24 bytes, as far as is known
struct S_C_003ADE54_4
{
    u8 unk0[0x20];
    u8 unk20; // 20
    u8 unk21[0x3];
};

// 0x4 bytes, as far as is known
struct S_C_003ADE54_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
class al::PropellerCameraNrvEnd : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00194558 v00

};

extern al::PropellerCameraNrvWait sPropellerCameraNrvWait;
extern al::PropellerCameraNrvStandBy sPropellerCameraNrvStandBy;
