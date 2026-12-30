#pragma once

#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/EmitterController.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class EmitterSet; } }
namespace nw { namespace eft { class System; } }

// The emitters that belong together as one effect.
// 0x1d0 bytes, as far as is known
class nw::eft::EmitterSet
{
public:
    EmitterSet(); // 002E3C48
    void kill(); // 0024DD44
    void killEndlessEmitters(); // 002E3BF0

    nw::eft::System* mSystem; // 0
    s32 mEmitterNum; // 4
    s32 mCreatedEmitterNum; // 8
    s32 mId; // C
    nw::eft::EmitterInstance* mEmitters[8]; // 10
    nw::eft::EmitterController mControllers[8]; // 30
    s32 mResourceId; // F0
    s32 mEmitterSetId; // F4
    u8 unkF8[0x4];
    sead::Matrix34f mMatrixSRT; // FC
    sead::Matrix34f mMatrixRT; // 12C
    sead::Vector3f mMatrixScale; // 15C
    sead::Vector2f mOwnParticleScale; // 168
    sead::Vector2f mEmissionScale; // 170
    sead::Vector2f mParticleScale; // 178
    sead::Vector3f mVolumeScale; // 180
    sead::Color4f mColor; // 18C
    f32 mOutwardSpeedRatio; // 19C
    f32 mDirectionSpeedRatio; // 1A0
    f32 mRandomSpeedRatio; // 1A4
    sead::Vector3f mAddedVelocity; // 1A8
    sead::Vector3f mDirection; // 1B4
    s32 mStartFrame; // 1C0
    s32 mEmissionPointNum; // 1C4
    sead::Vector3f* mEmissionPoints; // 1C8
    u8 mIsFade; // 1CC
    bool mHasDirection; // 1CD
    u8 mIsStopCalc; // 1CE
    bool mHasEndlessParticles; // 1CF
};

namespace sead { namespace Path { bool getDriveName(sead::BufferedSafeString* driveName, const sead::SafeString& path); } } // 002E3A08
namespace sead { namespace Path { void getPathExceptDrive(sead::BufferedSafeString* pathNoDrive, const sead::SafeString& path); } } // 002E3AC4
