#pragma once

#include "Types.hpp"

class KinopioHouseScene;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class KinopioHouseSceneFunctor
{
public:
    virtual void call(); // 0039C3DC v00
    virtual al::FunctorBase* clone(); // 0039C39C v04

    KinopioHouseScene* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5CCC[];
