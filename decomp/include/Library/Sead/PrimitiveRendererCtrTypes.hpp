#pragma once

#include "Library/Nw/Matrix44f.hpp"
#include "Library/Sead/PrimitiveDrawMode.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

struct S_C_003DA3B4_1268;
struct S_C_003DA3B4_1278;
struct S_C_003DA3B4_127C;
struct S_C_003DA3B4_1280;
struct S_C_003DA3B4_38E0;
struct S_C_003DA3B4_38F0;
struct S_C_003DA3B4_3900;
namespace sead { class Color4f; }
namespace sead { class PrimitiveRendererCtr; }
namespace sead { class PrimitiveVertex; }
namespace sead { class Projection; }
namespace sead { class TextureCtr; }
namespace sead { class Viewport; }

// 0xc bytes, as far as is known
struct S_C_003DA3B4_1278
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_C_003DA3B4_127C
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_003DA3B4_1280
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003DA3B4_1268
{
    u16 unk0; // 0
    u16 unk2; // 2
};

// 0xa bytes, as far as is known
struct S_C_003DA3B4_38E0
{
    u16 unk0; // 0
    u16 unk2; // 2
    u16 unk4; // 4
    u16 unk6; // 6
    u16 unk8; // 8
};

// 0x22 bytes, as far as is known
struct S_C_003DA3B4_38F0
{
    u16 unk0; // 0
    u8 unk2[0x1e];
    u16 unk20; // 20
};

// 0x42 bytes, as far as is known
struct S_C_003DA3B4_3900
{
    u16 unk0; // 0
    u8 unk2[0x3e];
    u16 unk40; // 40
};

// Draws simple shapes with a shader of its own: quads, lines, cubes, spheres, disks and cylinders.
// 0x48ec bytes
class sead::PrimitiveRendererCtr
{
public:
    PrimitiveRendererCtr(); // 0010349C
    virtual void prepare(sead::Heap* heap, void* shaderBinary, u32 shaderBinarySize); // 002E0D24 v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void setCamera(const sead::Camera& camera); // 002E0BA4 v08
    virtual void setProjection(sead::Projection& projection); // 002E0D00 v0C
    virtual void setViewport(const sead::Viewport& viewport); // 002E0CCC v10
    virtual void begin(); // 002E153C v14
    virtual void end(); // 0028B338 v18
    virtual void drawQuad(const sead::Matrix34f& model, const sead::Color4f& color0, const sead::Color4f& color1); // 002E09A8 v1C
    virtual void drawTexturedQuad(const sead::Matrix34f& model, sead::TextureCtr* texture, const sead::Color4f& color0, const sead::Color4f& color1, const sead::Vector2f& uvSrc, const sead::Vector2f& uvSize); // 002E0A3C v20
    void setUpMesh_(sead::PrimitiveMesh* mesh, sead::PrimitiveVertex* vertices, u32 vertexNum, u32 indexNum); // 002206D8
    void allocMesh_(sead::Heap* heap, sead::PrimitiveMesh* mesh, u32 vertexNum, u32 indexNum); // 00220EFC
    void drawMesh_(sead::PrimitiveMesh* mesh, const nn::gr::IndexStream& indexStream, s32 a3); // 00220FA0
    void changeDrawMode_(PrimitiveDrawMode mode, sead::TextureCtr* texture); // 0022107C
    void createLine(sead::Heap* heap); // 002E0BB4

    u32* mShaderCommand; // 4
    s32 mShaderCommandNum; // 8
    nn::gr::BindSymbol mWvpSymbol; // C
    nn::gr::BindSymbol mUserSymbol; // 14
    nn::gr::BindSymbol mColor0Symbol; // 1C
    nn::gr::BindSymbol mColor1Symbol; // 24
    nn::gr::BindSymbol mUvSrcSymbol; // 2C
    nn::gr::BindSymbol mUvSizeSymbol; // 34
    nn::gr::BindSymbol mVertexSymbol; // 3C
    nn::gr::BindSymbol mTexCoordSymbol; // 44
    nn::gr::BindSymbol mColorRateSymbol; // 4C
    u32* mLineShaderCommand; // 54
    s32 mLineShaderCommandNum; // 58
    nn::gr::BindSymbol mLineWvpSymbol; // 5C
    nn::gr::BindSymbol mLineUserSymbol; // 64
    nn::gr::BindSymbol mLineColor0Symbol; // 6C
    nn::gr::BindSymbol mLineColor1Symbol; // 74
    nn::gr::BindSymbol mLineUvSrcSymbol; // 7C
    nn::gr::BindSymbol mLineUvSizeSymbol; // 84
    nn::gr::BindSymbol mLineVertexSymbol; // 8C
    nn::gr::BindSymbol mLineTexCoordSymbol; // 94
    nn::gr::BindSymbol mLineColorRateSymbol; // 9C
    nn::gr::BindSymbol mLineWidthSymbol; // A4
    nn::gr::Texture mNoTexture; // AC
    nn::gr::Texture mTexture; // 154
    nn::gr::Combiner mColorCombiner; // 1FC
    nn::gr::Combiner mTextureCombiner; // 290
    PrimitiveDrawMode mDrawMode; // 324
    u8 unk325[0x3];
    sead::TextureCtr* mCurrentTexture; // 328
    sead::PrimitiveMesh mQuadMesh; // 32C
    sead::PrimitiveMesh mLineMesh; // AD8
    sead::PrimitiveMesh mCubeMesh; // 1284
    sead::PrimitiveMesh mSphereSmallMesh; // 1A30
    sead::PrimitiveMesh mSphereLargeMesh; // 21DC
    sead::PrimitiveMesh mDiskSmallMesh; // 2988
    sead::PrimitiveMesh mDiskLargeMesh; // 3134
    u16* mBoxIndices; // 38E0
    nn::gr::IndexStream mBoxIndexStream; // 38E4
    u16* mCircleSmallIndices; // 38F0
    nn::gr::IndexStream mCircleSmallIndexStream; // 38F4
    u16* mCircleLargeIndices; // 3900
    nn::gr::IndexStream mCircleLargeIndexStream; // 3904
    sead::PrimitiveMesh mCylinderSmallMesh; // 3910
    sead::PrimitiveMesh mCylinderLargeMesh; // 40BC
    sead::PrimitiveMesh* mCurrentMesh; // 4868
    u32* mCommand; // 486C
    u32* mCommandStart; // 4870
    sead::Matrix34f mViewMatrix; // 4874
    sead::Matrix44f mProjectionMatrix; // 48A4
    sead::Vector2f mViewportSize; // 48E4
};
