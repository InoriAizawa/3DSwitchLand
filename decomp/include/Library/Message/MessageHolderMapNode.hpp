#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_C_003D94C4_1C;
namespace al { class MessageHolder; }
namespace al { class MessageHolderMapNode; }
namespace sead { class StrTreeMap; }
namespace sead { class StrTreeMapNode; }

// 0x10 bytes, as far as is known
struct S_C_003D94C4_1C
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
};

// A sead::StrTreeMapNode of the map of al::MessageSystem. The first two functions, the destructor, are not in the game.
// 0x44 bytes, as far as is known
class al::MessageHolderMapNode
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void erase_(); // 00399598 v08

    sead::StrTreeMapNode* mLeft; // 4
    sead::StrTreeMapNode* mRight; // 8
    bool mIsRed; // C
    u8 unkD[0x3];
    sead::SafeString mKey; // 10
    al::MessageHolder* mValue; // 18
    sead::StrTreeMap* mMap; // 1C
    char mKeyBuffer[36]; // 20
};
