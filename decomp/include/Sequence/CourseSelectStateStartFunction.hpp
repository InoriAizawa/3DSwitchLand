#pragma once

#include "Types.hpp"

class BrosWeaponHolder;
struct S_002121D0;
struct S_00212488_0;
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_002121D0
{
    u16 unk0; // 0
    u16 unk2; // 2
};

// 0x4 bytes, as far as is known
struct S_00212488_0
{
    s32 unk0; // 0
};

// The two hammers or boomerangs of a brother; it is also the owner of the coins they let out.
// 0x14 bytes, as far as is known
class BrosWeaponHolder
{
public:
    BrosWeaponHolder(); // 00168C20
    void killHeldWeapons(); // 0027ADCC
    void killWeapons(); // 00214194
    void addWeapon(al::LiveActor* weapon); // 0027B0B0
    bool isExistThrownWeapon(); // 00212488

    s32 mWeaponNum; // 0
    s32 mMaxWeaponNum; // 4
    al::LiveActor** mWeapons; // 8
    al::LiveActor* mWeaponBuffer[2]; // C
};

namespace rp { void endKinopioHouse(bool isForceSavePlayer); } // 00212368

extern u8 data_003D5CBC[];
