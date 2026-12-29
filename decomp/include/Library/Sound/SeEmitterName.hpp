#pragma once

#include "Types.hpp"

struct S_001C21AC;
struct S_003305E4_4;
namespace al { class JointMtxFinder; }
namespace al { class SeEmitter; }
namespace al { class SeEmitterInfo; }
namespace al { class SeEmitterSourceFactory; }

// 0x8 bytes, as far as is known
struct S_003305E4_4
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
class al::SeEmitter
{
public:
    SeEmitter(al::SeEmitterInfo* info, al::JointMtxFinder* jointMtxFinder, S_001C21AC* source, al::SeEmitterSourceFactory* sourceFactory); // 001C21AC
    void update(); // 001C219C
    const char* getName(); // 003305E4

    void* mSource; // 0
    al::SeEmitterInfo* mInfo; // 4
};
