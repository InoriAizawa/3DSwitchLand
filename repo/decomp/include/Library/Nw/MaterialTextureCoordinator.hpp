#pragma once

#include "Types.hpp"

namespace al { class SeadAudioPlayer; }
namespace nw { namespace gfx { class Camera; } }
namespace nw { namespace gfx { class ResFragmentLighting; } }
namespace nw { namespace gfx { class ResFragmentLightingTable; } }
namespace nw { namespace gfx { class ResMaterialData; } }
namespace nw { namespace gfx { class ShaderContext; } }

// The part of nw::gfx::ResFragmentShader from 0x10 on: which parts of the lighting are on.
// 0x18 bytes, as far as is known
class nw::gfx::ResFragmentLighting
{
public:
    u32 mFlags; // 0
    s32 mLayerConfig; // 4
    s32 mFresnelConfig; // 8
    s32 mBumpTexture; // C
    s32 mBumpMode; // 10
    s32 mIsBumpRenormalize; // 14
};

namespace nw { namespace gfx { void sendTextureCoordinators(nw::gfx::Camera* camera, nw::gfx::ShaderContext* shaderContext, nw::gfx::ResMaterialData* material); } } // 002F49F4
namespace nw { namespace gfx { void sendLightingLookupTables(nw::gfx::ResFragmentLighting* lighting, nw::gfx::ResFragmentLightingTable* tables); } } // 002F4F38
s32 func_002F5410(s32 a0, s32 a1, s32 a2, s32 a3); // 002F5410
s32 func_002F5438(s32 a0, s32 a1, s32 a2, s32 a3); // 002F5438
void func_002F5460(); // 002F5460
namespace nn { namespace dbg { void defaultResultPanicHandler(); } } // 002F5468
namespace rp { bool loadSoundLuigi(al::SeadAudioPlayer* player, s32 soundId, s32 param); } // 002F5470
namespace rp { bool loadSoundPlayerVoice(al::SeadAudioPlayer* player, s32 soundId, s32 param, bool isLuigi); } // 002F5478
