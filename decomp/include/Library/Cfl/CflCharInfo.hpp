#pragma once

#include "Library/Cfl/CflResourceKind.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class LmsBinary;
struct S_00283E70;
struct S_00285118;
struct S_00285118_;
struct S_00285118__;
namespace cfl { class AuthorID; }
namespace cfl { class CharInfo; }
namespace cfl { class CreateID; }
namespace cfl { class FileAccessor; }
namespace cfl { class MiiDataCore; }
namespace cfl { class Shader; }
namespace cfl { class StoreData; }
namespace cfl { class Texture; }
namespace sead { class Matrix44f; }

// 0x12 bytes, as far as is known
struct S_00285118__
{
    u8 unk0[0x11];
    u8 unk11; // 11
};

// 0x4 bytes, as far as is known
struct S_00283E70
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00285118
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00285118_
{
    s32 unk0; // 0
};

// What a Mii is recognized by; the first byte has flags (0x80: a normal Mii, 0x20: only temporary).
// 0xa bytes, as far as is known
class cfl::CreateID
{
public:
    u16 mValue[5]; // 0
};

namespace nn { namespace fs { s32 createFile(const char16* path, s32 unused, s32 sizeLow, s32 sizeHigh); } } // 00283F24
namespace cfl { void drawQuad(cfl::Shader* shader, bool usesNormals, bool usesTexCoords, f32 left, f32 right, f32 bottom, f32 top, f32 z); } // 00283FA4
namespace cfl { void setDrawState(bool writesColor, bool testsDepth, bool writesDepth, bool isBlending, u32 blendFunc); } // 00284018
namespace cfl { void setIdentityModelMatrix(bool usesCmdlist); } // 002840EC
namespace cfl { void makeOrthoMatrix(sead::Matrix44f* out, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far); } // 002841B8
s32 LMSi_SearchBlockByName(LmsBinary* binary, const char* name); // 00284270
void* LMSi_Malloc(s32 size); // 002842D8
s32 LMS_GetTextIndexByLabel(LmsBinary* message, const char* label); // 002842E8
namespace cfl { void clearCreateID(cfl::CreateID* id); } // 002843C0
namespace cfl { void stepReadFile(cfl::FileAccessor* file); } // 002843D4
namespace cfl { void stepCloseFile(cfl::FileAccessor* file); } // 00284580
namespace cfl { void copyAuthorID(cfl::AuthorID* out, cfl::AuthorID* in); } // 00284678
namespace nn { namespace fs { s32 mountSharedExtSaveData(const char* archiveName); } } // 0028469C
namespace cfl { void loadTexture(cfl::Texture* texture, CflResourceKind kind, s32 index, s32 memoryArea); } // 0028470C
namespace cfl { void deallocate(void* memory); } // 002847B4
void nngxClearCmdlist(); // 002847DC
void nngxWaitCmdlistDone(); // 00284860
void nngxRunCmdlist(); // 0028488C
namespace cfl { void* allocate(s32 size, s32 alignment); } // 002848EC
namespace cfl { bool isCharInfoValid(cfl::CharInfo* charInfo, bool isCheckName); } // 00284928
namespace cfl { bool isTemporaryMii(cfl::CreateID* id); } // 00284C64
namespace cfl { void unpackCharInfo(cfl::CharInfo* charInfo, cfl::MiiDataCore* data, bool isWithBirthday, u16* creatorName); } // 00284C74
namespace cfl { s32 calcCrc16(s32 crc, void* data, s32 size); } // 00285058
void* copy8BytesUnaligned(void* src, void* dst); // 002850C4
void copy8Bytes(void* dst, void* src); // 002850D4
namespace cfl { void* allocateWork(void** work, s32* workSize, s32 size); } // 00285118
s32 strlcpy(const char* dst, const char* src, s32 size); // 00285158
namespace cfl { void initTexture(cfl::Texture* texture, s32 width, s32 height, s32 mipNum, s32 wrapS, s32 wrapT, s32 format, void* image, s32 memoryArea, bool isKeepImage); } // 00285230
namespace cfl { void convertCoordinate(sead::Vector3f* vector); } // 002853F0
namespace nw { namespace math { void SinCosFIdx(f32* sin, f32* cos, f32 angle); } } // 00285450
f32 atan2F(f32 y, f32 x); // 002854E0
namespace cfl { void copyCreateID(cfl::CreateID* out, cfl::CreateID* in); } // 00285750
namespace cfl { void copyString(u16* out, u16* in, s32 num); } // 00285764
namespace nn { namespace fs { s32 deleteFile(const char16* path); } } // 002857E4
namespace nn { namespace fs { s32 checkInitialized(); } } // 00285854
namespace nn { namespace fs { s32 Unmount(const char* archiveName); } } // 00285898
namespace cfl { bool isFileExist(const char* path); } // 00285A18
namespace cfl { CflResult getResult(); } // 00285B08
namespace cfl { void openFile(cfl::FileAccessor* file, s32 callback); } // 00285B80
namespace cfl { bool isCreateIDEmpty(cfl::CreateID* id); } // 00285BE8
namespace cfl { bool findOfficialMii(u16* index, cfl::CreateID* id); } // 00285C30
namespace cfl { bool isNormalMii(cfl::CreateID* id); } // 00285D04
namespace cfl { bool isCreateIDValid(cfl::CreateID* id); } // 00285D14
namespace cfl { void makeStoreData(cfl::StoreData* out, cfl::MiiDataCore* data, bool isWithBirthday, u16* creatorName); } // 00285D7C
namespace cfl { void setCrc16(s32 crc, void* data, s32 size); } // 00285E1C
namespace cfl { void packCharInfo(cfl::MiiDataCore* data, u16* creatorName, cfl::CharInfo* charInfo, bool isWithBirthday); } // 00285EA0

extern u8 sCflQuadIndices[4];
extern f32 sCflQuadTexCoords[8];
