#pragma once

#include "Library/Nn/CombinerUnit.hpp"
#include "Library/Nn/RomFsArchive.hpp"
#include "Library/Nn/TextureSubUnit.hpp"
#include "Library/Nn/TextureUnit.hpp"
#include "Library/Nn/VertexConstant.hpp"
#include "Library/Nn/VertexStream.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_001EEBA0;
struct S_001EEBA0_;
struct S_001EF5B0;
struct S_002204F4_;
struct S_002206D8_7A4;
struct S_00220A64__13C10;
struct S_00220DB8;
struct S_00221044;
struct S_00221514;
struct S_00221514_;
struct S_002219B4;
struct S_002E0A3C;
struct S_002E0A3C_;
namespace nn { namespace gr { class BindSymbol; } }
namespace nn { namespace gr { class Combiner; } }
namespace nn { namespace gr { class IndexStream; } }
namespace nn { namespace gr { class Shader; } }
namespace nn { namespace gr { class ShaderBinary; } }
namespace nn { namespace gr { class Texture; } }
namespace nn { namespace gr { class Vertex; } }
namespace sead { class Camera; }
namespace sead { class Color4f; }
namespace sead { class FrameBufferCtr; }
namespace sead { class Matrix44f; }
namespace sead { class PrimitiveMesh; }
namespace sead { class PrimitiveVertex; }
namespace sead { class Projection; }
namespace sead { class Viewport; }

// 0x40 bytes, as far as is known
struct S_001EEBA0_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
};

// 0x8 bytes, as far as is known
struct S_001EEBA0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001EF5B0
{
    s32 unk0; // 0
};

// 0x790 bytes, as far as is known
class nn::gr::Vertex
{
public:
    Vertex(); // 001EF92C
    void enableAttribute(const nn::gr::BindSymbol& symbol, u32 address, s32 format); // 00220DB8
    void disableAttribute(s32 index); // 001EF824
    u32* makeEnableCommand(u32* command); // 00221514
    u32* makeDisableCommand(u32* command); // 002219B4
    u32* makeDrawCommand(u32* command, const nn::gr::IndexStream& indexStream); // 00221450

    s32 mEnableCommandNum; // 0
    u32 mEnableCommand[84]; // 4
    bool mIsEnabled[12]; // 154
    nn::gr::VertexStream mStreams[12]; // 160
    nn::gr::VertexConstant mConstants[12]; // 6A0
};

// 0x128e8 bytes, as far as is known
class nn::gr::Shader
{
public:
    Shader(); // 00220CDC
    void setupBinary(nn::gr::ShaderBinary* binary, s32 vertexIndex, s32 geometryIndex); // 00220BC8
    bool searchBindSymbol(nn::gr::BindSymbol* symbol, const char* name); // 00220A64
    u32* makeFullCommand(u32* command); // 00220820
    void setupConstantCommands(); // 001EF688
    u32* makeOutputMapCommand(u32* command, s32 vertexIndex, s32 geometryIndex); // 001EEBA0
    u32* writeBurstCommand(u32* command, u32 reg, u32* data, u32 num); // 002166C8

    s32 mVertexIndex; // 0
    s32 mGeometryIndex; // 4
    u8 mInfoNum; // 8
    u8 unk9[0x3];
    u8* mInfos[32]; // C
    u32* mProgram; // 8C
    u32 mProgramSize; // 90
    u32 mSwizzles[128]; // 94
    u32 mSwizzleNum; // 294
    u8 mPrimitiveMode; // 298
    u8 unk299[0x3];
    u32 mVertexBoolFlags; // 29C
    u32 mGeometryBoolFlags; // 2A0
    u32 mOutputMapCommand[48]; // 2A4
    s32 mOutputMapCommandNum; // 364
    u32 mConstantCommands[18752]; // 368
    s32 mConstantCommandNums[32]; // 12868
};

// 0x8 bytes, as far as is known
class nn::gr::ShaderBinary
{
public:
    u32 mMagic; // 0
    s32 mInfoNum; // 4
};

// 0xc bytes, as far as is known
struct S_00220DB8
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00221514
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x3c bytes, as far as is known
struct S_00221514_
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    u8 unk24[0x4];
    s32 unk28; // 28
    u8 unk2C[0x4];
    S_00221514 unk30; // 30
};

// 0xc bytes, as far as is known
class nn::gr::IndexStream
{
public:
    u32 mAddress; // 0
    s32 mCount; // 4
    bool mIsByte; // 8
    u8 unk9[0x3];
};

// 0x7ac bytes, as far as is known
class sead::PrimitiveMesh
{
public:
    PrimitiveMesh(); // 0028E690

    nn::gr::Vertex mVertex; // 0
    u16* mIndices; // 790
    nn::gr::IndexStream mIndexStream; // 794
    sead::Vector3f* mPositions; // 7A0
    sead::Vector2f* mTexCoords; // 7A4
    f32* mColorRates; // 7A8
};

// 0x94 bytes, as far as is known
class nn::gr::Combiner
{
public:
    Combiner(); // 0028E750
    u32* makeCommand(u32* command); // 002204F4
    void setPassColor(); // 001EFA1C
    void setModulateTexture(); // 001EFA6C

    nn::gr::CombinerUnit mUnits[6]; // 0
    u8 mBufferRed; // 90
    u8 mBufferGreen; // 91
    u8 mBufferBlue; // 92
    u8 mBufferAlpha; // 93
};

// 0xa8 bytes, as far as is known
class nn::gr::Texture
{
public:
    Texture(); // 0028E874
    u32* makeEnableCommand(u32* command, bool addsDummy); // 0021662C
    u32* makeUnit0Command(u32* command, bool addsDummy); // 00337A40
    u32* makeCommand(u32* command, bool addsDummy); // 00337EA4

    nn::gr::TextureUnit mUnit0; // 0
    u8 mUnit0Type; // 1C
    u8 unk1D[0x3];
    u32 mCubeFaceAddresses[5]; // 20
    s32 unk34; // 34
    nn::gr::Texture* mTexture; // 38
    nn::gr::TextureSubUnit mUnit1; // 3C
    nn::gr::TextureSubUnit mUnit2; // 60
    nn::gr::TextureSubUnit mUnit3; // 84
};

// 0x8 bytes, as far as is known
struct S_002E0A3C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002E0A3C_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Where the shader keeps an input or a uniform that was looked up by its name.
// 0x8 bytes, as far as is known
class nn::gr::BindSymbol
{
public:
    u8 mShaderType; // 0
    u8 mSymbolType; // 1
    u8 mStart; // 2
    u8 mEnd; // 3
    const char* mName; // 4
};

// 0x300 bytes, as far as is known
struct S_00220A64__13C10
{
    u8 unk0[0x300];
};

// 0x8 bytes, as far as is known
struct S_002206D8_7A4
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x1c8 bytes, as far as is known
struct S_00221044
{
    s32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    nn::fs::RomFsArchive unk10; // 10
    u8 unk128[0xa0];
};

// 0x18 bytes, as far as is known
struct S_002219B4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
};

// 0xb8 bytes, as far as is known
struct S_002204F4_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    u8 unk30[0x20];
    s32 unk50; // 50
    s32 unk54; // 54
    u8 unk58[0x48];
    s32 unkA0; // A0
    s32 unkA4; // A4
    s32 unkA8; // A8
    f32 unkAC; // AC
    f32 unkB0; // B0
    f32 unkB4; // B4
};

// 0x34 bytes, as far as is known
class sead::Camera
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual void doUpdateMatrix(sead::Matrix34f* out) = 0; // v04
    void worldPosToScreenPos(sead::Vector2f* out, const sead::Vector3f& worldPos, const sead::Projection& projection, const sead::Viewport& viewport); // 002281E0
    void worldPosToCameraPos(sead::Vector3f* out, const sead::Vector3f& worldPos); // 0036EB00

    sead::Matrix34f mMatrix; // 4
};

namespace nn { namespace gr { u32* makeShaderModeResetCommand(u32* command); } } // 001EF5A4
namespace nn { namespace gr { u32* makeShaderModeCommand(u32* command, bool usesGeometry, u32 primitiveMode); } } // 001EF5B0
namespace nn { namespace gr { u32* makeTextureOffCommand(u32* command, bool addsDummy); } } // 001EF9D8
namespace nn { namespace gr { void writeUniformMatrix34(u32* command, const sead::Matrix34f& matrix, u32 header); } } // 00220650
namespace nn { namespace gr { void writeUniformMatrix44(u32* command, const sead::Matrix44f& matrix, u32 header); } } // 0022068C
namespace nn { namespace gr { u32* makeUniformColorCommand(u32* command, u8 reg, const sead::Color4f& color); } } // 00221044
namespace sead { void setCubeVertex(sead::PrimitiveVertex* vertices, u16* indices); } // 002E1860
namespace sead { void setDiskVertex(sead::PrimitiveVertex* vertices, u16* indices, s32 division); } // 002E1A80
namespace sead { void setQuadVertex(sead::PrimitiveVertex* vertices, u16* indices); } // 002E1B98
namespace sead { void setSphereVertex(sead::PrimitiveVertex* vertices, u16* indices, s32 xDivision, s32 yDivision); } // 002E1CF0
namespace sead { void setCylinderVertex(sead::PrimitiveVertex* vertices, u16* indices, s32 division); } // 002E2034

extern sead::FrameBufferCtr* sBoundFrameBuffer;
extern u32 sVertexBufferBase;
