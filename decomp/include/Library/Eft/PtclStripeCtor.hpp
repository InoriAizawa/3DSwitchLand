#pragma once

#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/StripeHistory.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace eft { class EmitterData; } }
namespace nw { namespace eft { class PtclInstance; } }
namespace nw { namespace eft { class PtclStripe; } }

// The ribbon that a particle draws behind it.
// 0x2688 bytes, as far as is known
class nw::eft::PtclStripe
{
public:
    PtclStripe(); // 002E4438

    nw::eft::PtclInstance* mParticle; // 0
    s32 mFront; // 4
    s32 mRear; // 8
    nw::eft::StripeHistory mHistory[128]; // C
    s32 mHistoryNum; // 260C
    s32 mGroupId; // 2610
    nw::eft::EmitterData* mData; // 2614
    s32 mCounter; // 2618
    sead::Color4f mColor; // 261C
    sead::Vector2f mTextureOffset; // 262C
    sead::Vector2f mTextureScale; // 2634
    f32 unk263C; // 263C
    f32 unk2640; // 2640
    sead::Matrix34f mEmitterMatrixSRT; // 2644
    sead::Vector3f mSmoothedDirection; // 2674
    nw::eft::PtclStripe* mPrev; // 2680
    nw::eft::PtclStripe* mNext; // 2684
};
