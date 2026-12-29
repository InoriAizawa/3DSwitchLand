#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00335AAC;
namespace al { class JointMtxFinder; }
namespace al { class ModelKeeper; }

// 0x4 bytes, as far as is known
struct S_00335AAC
{
    const char* unk0; // 0
};

// 0x8 bytes
class al::JointMtxFinder
{
public:
    JointMtxFinder(al::ModelKeeper* modelKeeper); // 001E1E78
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual sead::Matrix34f* getJointMtxPtr(const char* jointName); // 00335A40 v08

    al::ModelKeeper* mModelKeeper; // 4
};
