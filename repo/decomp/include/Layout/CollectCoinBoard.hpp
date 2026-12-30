#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class CollectCoinBoard;
struct S_001B9AF4;
namespace al { class LayoutInitInfo; }

// 0xc bytes, as far as is known
struct S_001B9AF4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// Says how many Star Medals a closed course needs.
// 0x3c bytes
class CollectCoinBoard : public al::LayoutActor
{
public:
    CollectCoinBoard(s32 collectCoinNum, const sead::Vector3f& targetTrans, const al::LayoutInitInfo& info); // 001B9AF4
    void setFadeRate(f32 rate); // 001B9A30
    void startLock(); // 001B9A00
    void startOpen(); // 001B9AE8

    sead::Vector3f mTargetTrans; // 30
};
