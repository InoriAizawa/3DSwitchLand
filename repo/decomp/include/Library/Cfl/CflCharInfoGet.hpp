#pragma once

#include "Library/Cfl/CflDataSource.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_002874C8;
struct S_002874C8_18;
struct S_002874C8_1C;
struct S_002874C8_70;
struct S_002876EC;
struct S_00287C44;
struct S_00287C44_0;
struct S_00287C5C;
struct S_00287D44;
struct S_002881E0;
struct S_0028F9D4;
namespace cfl { class CharInfo; }
namespace cfl { class CreateID; }
namespace cfl { class FileAccessor; }
namespace cfl { class Manager; }
namespace cfl { class MiiDataOfficial; }
namespace cfl { class Texture; }
namespace sead { class Matrix44f; }

// 0x8 bytes, as far as is known
struct S_00287C5C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002876EC
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00287C44
{
    S_00287C44_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_00287C44_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_002881E0
{
    S_0028F9D4* unk0; // 0
};

// 0xb4 bytes, as far as is known
struct S_002874C8
{
    s32 unk0; // 0
    cfl::CharModel unk4; // 4
};

// 0xe bytes, as far as is known
struct S_002874C8_18
{
    u8 unk0[0x8];
    u16 unk8; // 8
    u16 unkA; // A
    u8 unkC; // C
    u8 unkD; // D
};

// 0x4 bytes, as far as is known
struct S_002874C8_1C
{
    s32 unk0; // 0
};

// 0x738 bytes, as far as is known
struct S_002874C8_70
{
    u8 unk0[0x734];
    s32* unk734; // 734
};

// 0x4 bytes, as far as is known
struct S_00287D44
{
    u8 unk0[0x4];
};

namespace cfl { bool isCreateIDEqual(cfl::CreateID* a, cfl::CreateID* b); } // 00286768
void nngxUseSavedCmdlist(s32 list, s32 bufferOffset, s32 bufferSize, s32 requestIndex, s32 requestNum, s32 stateMask, bool isCopy); // 00286868
namespace cfl { void setModelViewMatrix(sead::Matrix34f* positionMatrix, sead::Matrix34f* normalMatrix, bool usesCmdlist); } // 00286D24
namespace cfl { void setTextureMatrix(sead::Matrix34f* matrix, bool usesCmdlist); } // 0028709C
namespace nn { namespace math { void MTX34Transpose(sead::Matrix34f* out, sead::Matrix34f* in); } } // 00287240
namespace nn { namespace math { bool MTX34Inverse(sead::Matrix34f* out, sead::Matrix34f* in); } } // 0028727C
namespace cfl { void setProjectionMatrix(sead::Matrix44f* matrix); } // 00287398
void glGetTexParameteriv(s32 target, s32 name, s32* params); // 002874C8
namespace cfl { CflResult waitAsync(); } // 00287770
namespace cfl { void finalizeAfterClose(cfl::FileAccessor* file); } // 002877E8
namespace cfl { void finalize(); } // 002877EC
namespace cfl { bool isHighResolution(); } // 002877F4
namespace cfl { cfl::MiiDataOfficial* getOfficialData(s32 index, bool isCheckSpecial); } // 00287804
f32 sinF(f32 angle); // 00287900
f32 cosF(f32 angle); // 00287AC8
namespace nn { namespace fs { void closeFile(void* file); } } // 00287C44
s32 mbstowcs(const char16* dst, const char* src, u32 num); // 00287D44
namespace cfl { CflResult mountResource(); } // 00287DD0
namespace cfl { bool isSuspended(s32 kind); } // 00287EA0
namespace cfl { CflResult getCharInfo(cfl::CharInfo* charInfo, CflDataSource source, void* data, s32 index); } // 00287ED0
namespace cfl { cfl::Manager* getManager(); } // 0028819C
namespace cfl { bool isBusy(); } // 002881AC
namespace cfl { bool isInitialized(); } // 002881C8
void nngxGetAllocator(void** allocator, void** deallocator); // 002881E0
namespace cfl { void deleteTexture(cfl::Texture* texture); } // 00288204

extern bool sIsSpecialMiiAllowed;
extern bool sIsCflResourceMounted;
extern bool sIsCflHighResolution;
extern CflResult sCflLastResult;
extern s32 sCflLastSuspendFlags;
extern cfl::Manager* sCflManager;
extern s32 sDefaultMiiNum;
extern bool sIsCflUniformReversed;
extern s32 sCflProjectionRegister;
extern s32 sCflTextureRegister;
