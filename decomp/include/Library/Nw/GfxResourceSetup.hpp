#pragma once

#include "Library/Nw/ShaderSymbolType.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_0021638C_0;
struct S_0021638C_294;
struct S_0021638C__;
struct S_002AB25C;
struct S_002AB304;
struct S_002ACC90;
struct S_002ACC90_;
struct S_002ACC90__0;
struct S_C_003F0738_0;
namespace nw { namespace gfx { class CommandWriter; } }
namespace nw { namespace gfx { class ResImageLookupTable; } }
namespace nw { namespace gfx { class ResImageTexture; } }
namespace nw { namespace gfx { class ResLookupTableSet; } }
namespace nw { namespace gfx { class ResPixelBasedImage; } }
namespace nw { namespace gfx { class ResReferenceLookupTable; } }
namespace nw { namespace gfx { class ResShader; } }
namespace nw { namespace gfx { class ResShaderProgram; } }
namespace nw { namespace gfx { class ResourceSetupTable; } }
namespace nw { namespace gfx { class ShaderBinaryInfo; } }
namespace nw { namespace gfx { class ShaderExe; } }
namespace nw { namespace gfx { class ShaderSymbolInfo; } }
namespace nw { namespace os { class IAllocator; } }

// 0x4 bytes, as far as is known
struct S_0021638C__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0021638C_294
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002AB25C
{
    nw::gfx::ResLookupTableSet* unk0; // 0
};

// 0x20 bytes, as far as is known
class nw::gfx::ResLookupTableSet
{
public:
    u8 unk0[0x18];
    s32 mTableNum; // 18
    s32 mTablesOffset; // 1C
};

// 0x4 bytes, as far as is known
struct S_002AB304
{
    nw::gfx::ResLookupTableSet* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_C_003F0738_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// What a shader binary (a DVLB) holds, and what makes the GPU commands that load it.
// 0x298 bytes, as far as is known
class nw::gfx::ShaderBinaryInfo
{
public:
    void writeRegisterData(nw::gfx::CommandWriter* writer, s32 registerIndex, u32* data, s32 num); // 0021638C
    void analyzeBinary(); // 002A2B98
    s32 makeCommonCommand(void* buffer, s32 bufferSize); // 00339B08
    static void searchSymbol(nw::gfx::ShaderSymbolInfo* outInfo, nw::gfx::ShaderBinaryInfo* binaryInfo, s32 exeIndex, const char* name); // 00339C20
    void writeOutAttributes(nw::gfx::CommandWriter* writer, s32 vertexExeIndex, s32 geometryExeIndex); // 00339D1C
    void writeProgramCode(nw::gfx::CommandWriter* writer); // 0033A0F4
    void writeConstants(nw::gfx::CommandWriter* writer, s32 exeIndex); // 0033A200
    s32 calcCommonCommandSize(); // 0033A388
    s32 makeProgramCommand(s32 vertexExeIndex, s32 geometryExeIndex, void* buffer, s32 bufferSize); // 0033A4A4
    s32 calcProgramCommandSize(s32 vertexExeIndex, s32 geometryExeIndex); // 0033A550

    void* mBinary; // 0
    s32 mExeNum; // 4
    nw::gfx::ShaderExe* mExes[32]; // 8
    u32* mProgramCode; // 88
    s32 mProgramCodeNum; // 8C
    u32 mSwizzles[128]; // 90
    s32 mSwizzleNum; // 290
    s32 mGeometryShaderNum; // 294
};

// 0x20 bytes, as far as is known
class nw::gfx::ResPixelBasedImage
{
public:
    s32 mHeight; // 0
    s32 mWidth; // 4
    s32 mDataSize; // 8
    s32 mDataOffset; // C
    u8 unk10[0x4];
    s32 mBitsPerPixel; // 14
    void* mAddress; // 18
    u32 mMemoryArea; // 1C
};

// 0x4 bytes, as far as is known
struct S_002ACC90
{
    nw::gfx::ResShaderProgram* unk0; // 0
};

// 0x8 bytes, as far as is known
class nw::gfx::ShaderSymbolInfo
{
public:
    s32 mIndex; // 0
    ShaderSymbolType mType; // 4
    u8 unk5[0x3];
};

// 0xc bytes, as far as is known
struct S_002ACC90__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
class nw::gfx::CommandWriter
{
public:
    s32 write(void* data, s32 size); // 002164A0

    u8* mStart; // 0
    u8* mCurrent; // 4
    u8* mEnd; // 8
    bool mIsOverflow; // C
    u8 unkD[0x3];
};

// 0x8 bytes, as far as is known
struct S_0021638C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002ACC90_
{
    S_002ACC90__0* unk0; // 0
};

// No class: a table of the functions that set up and clean up the look-up tables, shaders and textures of a graphics file.
// 0x4 bytes, as far as is known
class nw::gfx::ResourceSetupTable
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00

};

namespace nw { namespace gfx { void loadTextureImage(void* texture, nw::gfx::ResPixelBasedImage* image, u32 memoryArea); } } // 0022E47C
namespace nw { namespace gfx { void cleanupImageLookupTable(nw::gfx::ResImageLookupTable* table); } } // 002A1384
namespace nw { namespace gfx { s32 setupImageLookupTable(nw::gfx::ResImageLookupTable* table); } } // 002AB254
namespace nw { namespace gfx { s32 setupLookupTableSet(nw::gfx::ResLookupTableSet** tableSet); } } // 002AB25C
namespace nw { namespace gfx { void cleanupLookupTableSet(nw::gfx::ResLookupTableSet** tableSet); } } // 002AB304
namespace nw { namespace gfx { s32 setupBinaryShader(nw::os::IAllocator* allocator, nw::gfx::ResShader* shader); } } // 002AB800
namespace nw { namespace gfx { void setupImageTexture(nw::gfx::ResImageTexture* texture); } } // 002ABAB0
namespace nw { namespace gfx { s32 setupReferenceLookupTable(nw::gfx::ResReferenceLookupTable* table); } } // 002ABB2C
namespace nw { namespace gfx { void cleanupReferenceLookupTable(nw::gfx::ResReferenceLookupTable* table); } } // 002ABCE4
namespace nw { namespace gfx { s32 setupReferenceShader(nw::os::IAllocator* allocator, nw::gfx::ResShader* shader); } } // 002AC39C
namespace nw { namespace gfx { s32 setupShaderProgram(nw::gfx::ResShaderProgram** program, nw::os::IAllocator* allocator); } } // 002ACC90

extern nw::os::IAllocator* sDefaultAllocator;
extern void* sSetupImageLookupTableFunc;
extern void* sSetupReferenceLookupTableFunc;
extern void* sCleanupImageLookupTableFunc;
extern void* sCleanupReferenceLookupTableFunc;
