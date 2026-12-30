#pragma once

#include "Types.hpp"

class PhotoAlbumScene;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class PhotoAlbumSceneFunctor
{
public:
    virtual void call(); // 0039C034 v00
    virtual al::FunctorBase* clone(); // 0039BFF4 v04

    PhotoAlbumScene* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5C3C[];
