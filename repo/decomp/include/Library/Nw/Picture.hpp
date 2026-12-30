#pragma once

#include "Library/Nw/Color8.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/TexCoordAry.hpp"
#include "Types.hpp"

struct S_002B8C30_8;
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class Picture; } }
namespace nw { namespace lyt { class ResBlockSet; } }
namespace nw { namespace lyt { class ResPane; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x10 bytes, as far as is known
struct S_002B8C30_8
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x154 bytes, as far as is known
class nw::lyt::Picture : public nw::lyt::Pane
{
public:
    Picture(nw::lyt::ResPane* resPicture, const nw::lyt::ResBlockSet& blockSet); // 002B8C30
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033DB48 v08
    virtual void setVtxColorElement(s32 index, u8 value); // 002B8C18 v20
    virtual u8 getMaterialNum(); // 0033DB38 v24
    virtual nw::lyt::Material* getMaterial(s32 index); // 0033DB28 v28
    virtual void drawSelf(nw::lyt::DrawInfo* drawInfo, nw::lyt::Drawer* drawer); // 0033DB54 v68

    s32 mTexCoordNum; // D4
    f32 mTexCoords[24]; // D8
    nw::lyt::Material* mMaterial; // 138
    nw::ut::Color8 mVtxColors[4]; // 13C
    nw::lyt::TexCoordAry mTexCoordAry; // 14C
};
