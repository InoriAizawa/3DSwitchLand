#pragma once

#include "Types.hpp"

class KuriboTowerChild;
class KuriboTowerChildNrvAttack;
class KuriboTowerChildNrvChase;
class KuriboTowerChildNrvFall;
class KuriboTowerChildNrvFindPlayer;
class KuriboTowerChildNrvStacked;
class KuriboTowerChildNrvWander;
class KuriboTowerStack;
struct S_00131660;
struct S_0032691C;
struct S_0032691C_0;
class WalkerStateParam;
namespace al { class MapObjActor; }

// 0x2c bytes, as far as is known
struct S_00131660
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_0032691C
{
    S_0032691C_0* unk0; // 0
};

// 0x55 bytes, as far as is known
struct S_0032691C_0
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// The Goombas that still stand on each other, from the lowest up.
// 0x2c bytes, as far as is known
class KuriboTowerStack
{
public:
    KuriboTowerChild* mChildren[10]; // 0
    s32 mTopIndex; // 28
};

void func_00131660(S_00131660* a0, al::MapObjActor* a1); // 00131660

extern KuriboTowerChildNrvWander sKuriboTowerChildNrvWander;
extern KuriboTowerChildNrvStacked sKuriboTowerChildNrvStacked;
extern KuriboTowerChildNrvFindPlayer sKuriboTowerChildNrvFindPlayer;
extern KuriboTowerChildNrvChase sKuriboTowerChildNrvChase;
extern KuriboTowerChildNrvAttack sKuriboTowerChildNrvAttack;
extern KuriboTowerChildNrvFall sKuriboTowerChildNrvFall;
extern WalkerStateParam sKuriboTowerChildWalkerStateParam;
