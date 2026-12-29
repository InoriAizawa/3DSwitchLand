#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerCollisionPartsMtxGetter;
struct S_0032E384;
struct S_0032E38C;
struct S_0032E394;
namespace al { class CollisionParts; }

// 0x44 bytes, as far as is known
struct S_0032E384
{
    u8 unk0[0x44];
};

// 0xa4 bytes, as far as is known
struct S_0032E38C
{
    u8 unk0[0xa4];
};

// 0x141 bytes, as far as is known
struct S_0032E394
{
    u8 unk0[0x140];
    s8 unk140; // 140
};

// 0x4 bytes, as far as is known
class PlayerCollisionPartsMtxGetter
{
public:
    virtual bool isValid(al::CollisionParts* parts); // 0032E394 v00
    virtual sead::Matrix34f& getPrevBaseMtx(al::CollisionParts* parts); // 0032E38C v04
    virtual sead::Matrix34f& getBaseMtx(al::CollisionParts* parts); // 0032E384 v08

};
