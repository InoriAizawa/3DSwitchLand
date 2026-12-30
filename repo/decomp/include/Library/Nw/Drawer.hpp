#pragma once

#include "Library/Nw/CmdCache.hpp"
#include "Library/Nw/DrawerTypes.hpp"
#include "Library/Nw/TextureMapperSetup.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace font { class DispStringBuffer; } }
namespace nw { namespace font { class WideTextWriter; } }
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class GraphicsResource; } }
namespace nw { namespace lyt { class Layout; } }
namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class TexCoordQuad; } }
namespace nw { namespace lyt { class TextBox; } }
namespace nw { namespace ut { class Color8; } }

// 0x698 bytes
class nw::lyt::Drawer
{
public:
    Drawer(); // 002B8098
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void beginDraw(u32 flags); // 002CB5D0 v0C
    virtual void endDraw(u32 flags, s32 a2, s32 a3); // 002CB590 v10
    void setTextures(nw::lyt::Material* material, bool isReset); // 0022CA3C
    void flush(); // 0022CC0C
    void flushMtx(); // 002CA570
    void clear(); // 002CB690
    u32 calcIndexOffset(s32 indexNum); // 00343878
    void init(nw::lyt::GraphicsResource* resource, void* buffer); // 002B7574
    void initWithBuffer(void* buffer, void* shader, s32 size); // 002CA4A4
    void initWithBuffers(void* vertexBuffer, void* buffer, void* shader, s32 size); // 002CA540
    void addQuad(); // 00214FD0
    void setVtxColors(nw::ut::Color8* colors, s32 alpha); // 00215034
    void setRect(const sead::Vector2f& size, const sead::Vector2f& position); // 00215348
    void setTexCoords(f32* texCoords, s32 num); // 00215394
    s32 calcTexCoords(nw::lyt::Material* material, nw::lyt::TexCoordQuad* quads, f32* outTexCoords); // 0021541C
    void setMaterial(nw::lyt::Material* material); // 0021591C
    void setBlendMode(nw::lyt::Material* material); // 002B7808
    void setTevTwoTextures(nw::lyt::Material* material); // 002B7980
    void setTevThreeTextures(nw::lyt::Material* material); // 002B7AB0
    void setTevStages(nw::lyt::Material* material); // 002B7C04
    void setMtx(const sead::Matrix34f& mtx); // 002B8060
    void buildTextCommand(nw::font::WideTextWriter* writer); // 002CAE14
    void drawTextBox(nw::lyt::TextBox* textBox, nw::lyt::Material* material, nw::lyt::DrawInfo* drawInfo); // 002B75EC
    void buildCommands(void* vertexBuffer, void* commandBuffer, void* shader, s32 shaderSize, bool isInitVertexBuffer); // 002CA5DC
    void resetTextureUnits(); // 002CADB4
    static s32 getCommandBufferSize(void* shader); // 002CB524
    void beginDraw(nw::lyt::DrawInfo* drawInfo); // 002CB4A8
    void flushText(nw::font::DispStringBuffer* buffer, s32 a2, s32 a3); // 0022824C
    void draw(nw::lyt::Layout* layout, nw::lyt::DrawInfo* drawInfo); // 002B8030

    nw::font::internal::CmdCache mBeginCommands; // 4
    nw::font::internal::CmdCache mEndCommands; // 14
    u8 mQuadCount; // 24
    u8 mMtxColorCount; // 25
    u8 mRectTexCoordCount; // 26
    u8 mColorCount; // 27
    u8 unk28[0x60];
    nw::gfx::TextureMapperSetupTable unk88; // 88
    u8 unk8C[0x4];
    s32 unk90; // 90
    s32 unk94; // 94
    u8 unk98[0x1a0];
    nw::gfx::TextureMapperSetupTable unk238; // 238
    u8 unk23C[0x4];
    s32 unk240; // 240
    S_C_003D8830_66C unk244; // 244
    u8 unk43C[0xc];
    nw::gfx::TextureMapperSetupTable unk448; // 448
    u8 unk44C[0x4];
    s32 unk450; // 450
    S_C_003D8830_670 unk454; // 454
    u8 unk464[0x1f4];
    nw::lyt::QuadIndices mIndices; // 658
    nw::lyt::QuadIndices* mQuadIndices; // 668
    S_C_003D8830_66C* mMtxColors; // 66C
    S_C_003D8830_670* mRectTexCoords; // 670
    f32* mVertexColors; // 674
    u32* mCommandBuffer; // 678
    void* mVertexBuffer; // 67C
    u32 mVertexBufferPhysicalAddress; // 680
    bool mIsColorSet; // 684
    u8 unk685[0x3];
    s32 unk688; // 688
    s32 unk68C; // 68C
    s32 mTexCoordNum; // 690
    bool mIsDefaultBlend; // 694
    bool mIsAlphaTest; // 695
    u8 mTevMode; // 696
    u8 unk697[0x1];
};
