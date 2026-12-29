#pragma once

#include "Library/Nw/Color8.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class AlphaCompare; } }
namespace nw { namespace lyt { class AnimTransform; } }
namespace nw { namespace lyt { class AnimationLink; } }
namespace nw { namespace lyt { class BlendMode; } }
namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class ResBlockSet; } }
namespace nw { namespace lyt { class ResMaterial; } }
namespace nw { namespace lyt { class TevStage; } }
namespace nw { namespace lyt { class TexCoordGen; } }
namespace nw { namespace lyt { class TexMap; } }
namespace nw { namespace lyt { class TexSrt; } }

// mMemoryCapacity and mMemoryCount hold numbers in bit fields: 2 bits texture maps, 2 texture matrices, 2 texture coordinate generators, 3 combiner stages, 1 alpha compare, 1 blend mode.
// 0x50 bytes
class nw::lyt::Material
{
public:
    Material(nw::lyt::ResMaterial* resMaterial, nw::lyt::ResBlockSet* resBlockSet); // 0022C148
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void unbindAnimation(nw::lyt::AnimTransform* anim); // 002B97A8 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual void animate(); // 002B97F8 v14
    void reserveMemory(u32 texMapNum, u32 texSrtNum, u32 texCoordGenNum, u32 tevStageNum, bool hasAlphaCompare, bool hasBlendMode); // 002B9388
    void setTevStageNum(u32 tevStageNum); // 002B9614
    void init(); // 002B97C4
    nw::lyt::TexSrt* getTexSrts(); // 0033DF88
    nw::lyt::TevStage* getTevStages(); // 0033DF9C
    nw::lyt::BlendMode* getBlendMode(); // 0033DFE8
    nw::lyt::TexCoordGen* getTexCoordGens(); // 0033E028
    nw::lyt::AlphaCompare* getAlphaCompare(); // 0033E050
    void addAnimationLink(nw::lyt::AnimationLink* link); // 002B97B0
    void setColorElement(s32 index, u8 value); // 002B975C
    f32* getTexSrts_002B9600(); // 002B9600

    nw::ut::internal::LinkListImpl mAnimLinks; // 4
    nw::ut::Color8 mColors[7]; // 10
    s32 mMemoryCapacity; // 2C
    s32 mMemoryCount; // 30
    nw::lyt::TexMap* mTexMaps; // 34
    char mName[21]; // 38
    u8 mFlags; // 4D
    u8 unk4E[0x2];
};
