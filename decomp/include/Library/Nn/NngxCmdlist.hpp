#pragma once

#include "Types.hpp"

struct S_0028C378;
struct S_0028C4F8;
struct S_0028CA28_0;
struct S_0028CA40_0;
namespace al { class ByamlData; }
namespace al { class ByamlHeader; }
namespace al { class ByamlIter; }
namespace al { class ByamlStringTableIter; }
namespace nngx { class CommandList; }

// 0x4 bytes, as far as is known
class al::ByamlStringTableIter
{
public:
    s32 findStringIndex(const char* string); // 0028B510
    const char* getString(s32 index); // 0028CA28

    u32* mTable; // 0
};

// 0xc bytes, as far as is known
struct S_0028C378
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0028C4F8
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
class al::ByamlIter
{
public:
    ByamlIter(const al::ByamlIter& other); // 0028C2F0
    ByamlIter(u8* data); // 002905E8
    ByamlIter(); // 002910E0
    bool isTypeArray(); // 0024C854
    bool isTypeContainer(); // 0024FE68
    bool isValid(); // 00276A98
    bool tryGetFloatByKey(f32* value, const char* key); // 00278C28
    bool tryGetIntByKey(s32* out, const char* key); // 0027E060
    bool getByamlDataByKey(al::ByamlData* data, const char* key); // 0028CAAC
    bool tryGetBoolByKey(bool* out, const char* key); // 00290F58
    bool getByamlDataAndKeyName(al::ByamlData* data, const char**key, s32 index); // 00337534
    bool tryConvertInt(s32* value, al::ByamlData* data); // 00337518
    bool tryGetStringByKey(const char**out, const char* key); // 00291014
    bool tryGetIterByKey(al::ByamlIter* out, const char* key); // 00290FA8
    bool tryGetIterByIndex(al::ByamlIter* out, s32 index); // 00291074
    bool tryGetStringByIndex(const char**out, s32 index); // 00290EF8
    bool isExistKey(const char* key); // 00271208
    bool getByamlDataByIndex(al::ByamlData* data, s32 index); // 0028CA40
    s32 getSize(); // 002910F0

    al::ByamlHeader* mHeader; // 0
    u8* mRootNode; // 4
};

// 0x8 bytes, as far as is known
struct S_0028CA28_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_0028CA40_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

bool isValidByamlStringTable(u32* table); // 0028C378
void nngxDeleteCmdlists(s32 num, s32* cmdlists); // 0028C4F8
namespace nngx { void runNextRequest(); } // 0028C638
void nngxSplitDrawCmdlist(); // 0028C888
namespace nngx { void writeHwRegs(u32 address, void* data, u32 size); } // 0028CA0C
s32 glGetError(); // 0028CA10

extern bool sIsCommandListRunning;
extern s32 sMaxPendingRequestNum;
extern bool sIsCommandListStopped;
extern nngx::CommandList* sCommandLists[32];
extern nngx::CommandList* sRunningCommandList;
