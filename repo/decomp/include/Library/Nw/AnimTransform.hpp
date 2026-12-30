#pragma once

#include "Library/Nw/LinkListNode.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class AnimTransform; } }
namespace nw { namespace lyt { class AnimationLink; } }
namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class ResAnimBlock; } }
namespace nw { namespace lyt { class ResourceAccessor; } }
namespace nw { namespace lyt { class TextureInfo; } }

// An animation of a layout, linked to the panes and materials that it moves.
// 0x20 bytes, as far as is known
class nw::lyt::AnimTransform
{
public:
    AnimTransform(); // 002B66E4
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void animatePane(s32 index, nw::lyt::Pane* pane); // 002B6098 v08
    virtual void animateMaterial(s32 index, nw::lyt::Material* material); // 002B6358 v0C
    virtual void setResource(nw::lyt::ResAnimBlock* resource, nw::lyt::ResourceAccessor* resourceAccessor); // 002B5DB0 v10
    virtual void setResourceWithLinkNum(nw::lyt::ResAnimBlock* resource, nw::lyt::ResourceAccessor* resourceAccessor, u16 animLinkNum); // 002B5DC0 v14
    virtual void bind(nw::lyt::Pane* pane, bool isRecursive, bool isDisabled); // 002B5F14 v18
    bool isLoopData(); // 0033CB28
    u16 getFrameSize(); // 00249CD0

    nw::ut::internal::LinkListNode mLink; // 4
    nw::lyt::ResAnimBlock* mResource; // C
    f32 mFrame; // 10
    nw::lyt::TextureInfo* mTextures; // 14
    nw::lyt::AnimationLink* mAnimLinks; // 18
    u16 mAnimLinkNum; // 1C
    u8 unk1E[0x2];
};
