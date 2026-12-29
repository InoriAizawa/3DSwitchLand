#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class LayoutInitInfo; }
namespace nw { namespace gfx { class TextureMapperSetupTable; } }

// The balloon with a Mii's face over a present; it fades out where it would cover another part of the screen.
// 0x50 bytes
class GuideMiiPresent : public al::LayoutActor
{
public:
    GuideMiiPresent(const al::LayoutInitInfo& info, nw::gfx::TextureMapperSetupTable* miiData, const sead::Vector3f& targetTrans); // 0015DB00
    void setFadeRate(f32 rate); // 0015D8A4
    void setOffset(const sead::Vector3f& offset); // 0015DAEC
    void exeWait(); // 0015D914
    F2 getRootPaneTrans2D(); // 0032FA80
    F3 getRootPaneTrans(); // 0032FA84

    nw::gfx::TextureMapperSetupTable* mMiiData; // 30
    sead::Vector3f mTargetTrans; // 34
    sead::Vector3f mOffset; // 40
    f32 mShowRate; // 4C
};
