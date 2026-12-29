#pragma once

#include "Library/Nw/TextureMappingMethod.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class ResReferenceTexture; } }
namespace nw { namespace gfx { class ResShadowTexture; } }
namespace nw { namespace gfx { class ResTextureCoordinator; } }

// 0x58 bytes, as far as is known
class nw::gfx::ResTextureCoordinator
{
public:
    ResTextureCoordinator(const nw::gfx::ResTextureCoordinator& other); // 002AC600

    s32 mSourceCoordinate; // 0
    TextureMappingMethod mMappingMethod; // 4
    s32 unk8; // 8
    s32 mMatrixMode; // C
    f32 mScaleS; // 10
    f32 mScaleT; // 14
    f32 mRotate; // 18
    f32 mTranslateS; // 1C
    f32 mTranslateT; // 20
    bool mIsMatrixDirty; // 24
    bool mIsEnabled; // 25
    u16 unk26; // 26
    sead::Matrix34f mMatrix; // 28
};

namespace nw { namespace gfx { void cleanupShadowTexture(nw::gfx::ResShadowTexture* texture); } } // 002AC3FC
namespace nw { namespace gfx { void setupReferenceTexture(nw::gfx::ResReferenceTexture* texture); } } // 002AC478
