#pragma once

#include "Library/Nw/LinkListImpl.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LayoutResourceAccessor; }
namespace nw { namespace lyt { class AnimResource; } }
namespace nw { namespace lyt { class AnimTransform; } }
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class GroupContainer; } }
namespace nw { namespace lyt { class Layout; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class ResBlockSet; } }
namespace nw { namespace lyt { class ResourceAccessor; } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// 0x20 bytes
class nw::lyt::Layout
{
public:
    Layout(); // 002B8860
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool build(void* resource, al::LayoutResourceAccessor* resourceAccessor); // 002B84E0 v08
    virtual nw::lyt::AnimTransform* createAnimTransform(); // 002B8468 v0C
    virtual void createAnimTransformFromFile(nw::ut::BinaryFileHeader* file, nw::lyt::ResourceAccessor* resourceAccessor); // 002B83E0 v10
    virtual nw::lyt::AnimTransform* createAnimTransformFromResource(nw::lyt::AnimResource* resource, nw::lyt::ResourceAccessor* resourceAccessor); // 002B8418 v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual void bindAnimation(nw::lyt::AnimTransform* animation); // 002B8378 v1C
    virtual void unbindAnimation(nw::lyt::AnimTransform* animation); // 002B839C v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual void animate(s32 options); // 002B8778 v30
    virtual void calculateMtx(nw::lyt::DrawInfo* drawInfo); // 002B827C v34
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C
    virtual nw::lyt::Pane* buildPaneObj(s32 kind, void* block, nw::lyt::ResBlockSet* blockSet); // 002B80D4 v40

    nw::ut::internal::LinkListImpl mAnimTransforms; // 4
    nw::lyt::Pane* mRootPane; // 10
    nw::lyt::GroupContainer* mGroupContainer; // 14
    sead::Vector2f mLayoutSize; // 18
};
