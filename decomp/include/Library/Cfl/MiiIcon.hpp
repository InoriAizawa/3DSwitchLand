#pragma once

#include "Library/Cfl/CflDataSource.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/MiiIconBase.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class MiiIconDefault;
struct S_0010DE1C_124;
struct S_001119EC;
struct S_00286574;
struct S_00286574_;
struct S_00286574__;
struct S_C_003D6450_0;
namespace cfl { class AuthorID; }
namespace cfl { class CharInfo; }
namespace cfl { class CharModel; }
namespace cfl { class CharModelWork; }
namespace cfl { class CreateID; }
namespace cfl { class IconDesc; }
namespace cfl { class MiiDataCore; }
namespace cfl { class Shader; }
namespace cfl { class StoreData; }
namespace cfl { class Texture; }
namespace cfl { class UnwrapWork; }
namespace cfl { class WrappedPack; }
namespace sead { class Matrix44f; }

// Miis received from other consoles, decrypted: 0x60 bytes each, behind a head of 0x18 bytes for each pack.
// 0x28 bytes, as far as is known
class cfl::UnwrapWork
{
public:
    u8 mNumPerPack; // 0
    u8 mPackNum; // 1
    u16 mOwnIndex; // 2
    u32 mReceivedFlags[4]; // 4
    u32 mFinishedFlags[4]; // 14
    s32 mBuffer; // 24
};

// 0xb0 bytes, as far as is known
class cfl::CharModel
{
public:
    sead::Matrix34f mModelMatrix; // 0
    sead::Matrix34f mNormalMatrix; // 30
    s32 mExpression; // 60
    s32 unk64; // 64
    s32 mTextureFilter; // 68
    cfl::CharModelWork* mWork; // 6C
    cfl::Texture* mMaskTextures[16]; // 70
};

// 0x24 bytes, as far as is known
struct S_001119EC
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x18 bytes, as far as is known
struct S_0010DE1C_124
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0xc];
    s32 unk14; // 14
};

// 0x20 bytes, as far as is known
struct S_C_003D6450_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_00286574
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00286574_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00286574__
{
    s32 unk0; // 0
};

// How a Mii's picture is made. Background type 0 is the Mii's favorite color, 1 the given color, 2 none.
// 0x1c bytes, as far as is known
class cfl::IconDesc
{
public:
    u16 mWidth; // 0
    u16 mHeight; // 2
    s32 mFormat; // 4
    s32 mBackgroundType; // 8
    s32 mBackgroundColor; // C
    u8 unk10[0x1];
    bool mIsOnlyTranslucent; // 11
    u8 unk12[0x2];
    s32 mCallback; // 14
    s32 mCallbackArg; // 18
};

// Encrypted Miis for sending to other consoles, 0x70 bytes each behind the head.
// 0x70 bytes, as far as is known
class cfl::WrappedPack
{
public:
    u32 mMagic; // 0
    u32 mValidFlags[4]; // 4
    u16 mNum; // 14
    u16 unk16; // 16
    u8 unk18[0x58];
};

// One of the six Miis that every console has.
// 0x6c bytes, as far as is known
class MiiIconDefault : public MiiIcon
{
public:
    MiiIconDefault(s32 index); // 001CAB6C
    virtual bool isLoadable(); // 00332824 v18
    virtual CflDataSource getSource(); // 001CAB64 v1C

    s16 mIndex; // 68
    u8 unk6A[0x2];
};

namespace cfl { void deleteCharModel(cfl::CharModel* model); } // 0010CB08
namespace cfl { bool isResourceOnMemory(); } // 0010D380
namespace cfl { CflResult loadResource(void* buffer); } // 0010D3B8
namespace cfl { CflResult makeIcon(s32 texture, CflDataSource source, void* data, s32 index, s32 expression, cfl::IconDesc* desc); } // 0010D52C
namespace cfl { CflResult drawIcon(s32 texture, cfl::CharModel* model, s32 expression, cfl::IconDesc* desc); } // 0010D5B4
namespace cfl { CflResult getUnwrappedStoreData(cfl::StoreData* data, cfl::UnwrapWork* work, s32 packIndex, s32 index); } // 0010D960
namespace cfl { sead::Matrix34f* setModelMatrix(cfl::CharModel* model, sead::Matrix34f* modelMatrix, sead::Matrix34f* normalMatrix); } // 0010DA50
namespace cfl { s32 setShader(s32 program, s32 projectionUniform, s32 positionUniform, s32 normalUniform, s32 textureUniform, s32 a5, s32 positionAttribute, s32 normalAttribute, s32 texCoordAttribute, s32 textureUnit); } // 0010DB50
namespace cfl { CflResult unwrap(cfl::UnwrapWork* work, cfl::WrappedPack* pack, s32 packIndex); } // 0010DCE0
namespace cfl { CflResult wrap(cfl::WrappedPack* pack, s32 index, CflDataSource source, void* data, s32 dataIndex); } // 0010DD00
namespace cfl { void addRecentMii(cfl::CharInfo* charInfo); } // 0010DE1C
namespace cfl { bool addRecentMiiData(cfl::MiiDataCore* data); } // 0010DE48
namespace cfl { void getDefaultMiiCreateID(cfl::CreateID* id, s32 index, s32 a2, s32 a3); } // 0010E98C
namespace cfl { s32 countBits16(s32 bits); } // 0010EA30
namespace cfl { void makeIconCamera(sead::Matrix44f* projection, sead::Matrix34f* view, s32 width, s32 height); } // 0010EBAC
namespace cfl { void initCharModel(cfl::CharModel* model, cfl::CharInfo* charInfo, s32 memoryArea, cfl::CharModelWork* work, s32 resolution, s32 expressionFlags, s32 modelFlags); } // 0010EE24
namespace cfl { bool isOwnAuthorID(cfl::AuthorID* id); } // 0010F2DC
namespace cfl { bool isAuthorIDEmpty(cfl::AuthorID* id); } // 0010F364
namespace cfl { void renderIcon(s32 texture, cfl::CharInfo* charInfo, s32 expression, cfl::IconDesc* desc); } // 0010F7BC
namespace cfl { CflResult mountDatabase(); } // 0010F998
namespace cfl { bool replaceRestrictedMii(cfl::CharInfo* charInfo); } // 0010F9EC
namespace cfl { void drawMaskTextures(u8* usage, cfl::CharInfo* charInfo, cfl::CharModel* model, s32 resolution); } // 001119EC
namespace cfl { bool isLargeIcon(); } // 00114134
namespace cfl { void makeDrawCommands(cfl::CharModel* model); } // 001141CC
namespace cfl { void initShapes(cfl::CharModelWork* work, u8* maskUsage); } // 00115B1C
namespace nn { namespace ubl { bool isInBlockList(s32 idLow, s32 idHigh); } } // 001FBAB4
s32 getVertexAttributeRegister(s32 program, s32 location); // 0028652C
void getUniformRegister(s32 location, s32* shaderType, s32* type, s32* registerIndex, s32* registerNum, s32* mask); // 00286574

extern u8 data_003A7E30[];
extern s32 cCflDisableTextureCommand[4];
extern u8 data_003A7E50[];
extern u8 data_003A7E80[];
extern s32 cCflRenderTargetCommand[8];
extern s32 sCflSkinColors[6];
extern cfl::Shader sCflShader;
extern s32 sCflPositionRegister;
extern s32 sCflNormalRegister;
