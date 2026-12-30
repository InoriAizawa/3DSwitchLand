#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Types.hpp"

struct S_002DC614;
namespace nn { namespace ulcd { class StereoCamera; } }
namespace sead { class Camera; }
namespace sead { class DirectCamera; }
namespace sead { class DirectProjection; }
namespace sead { class Projection; }

// 0x34 bytes, as far as is known
struct S_002DC614
{
    u8 unk0[0x4];
    S_0010C378 unk4; // 4
};

namespace sead { void calcStereoMatrices(nn::ulcd::StereoCamera* stereoCamera, sead::DirectProjection* leftProjection, sead::DirectCamera* leftCamera, sead::DirectProjection* rightProjection, f32 depthLevel, f32 factor, sead::DirectCamera* rightCamera, sead::Projection* baseProjection, sead::Camera* baseCamera, bool isReal); } // 002DC614
