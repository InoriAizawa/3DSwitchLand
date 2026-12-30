#pragma once

#include "System/PhotoArchiveSdmcParts.hpp"
#include "Types.hpp"

struct S_001ED6CC;
struct S_001ED6CC_0;
struct S_001EDA98;
struct S_001EDA98_;
struct S_001EDA98_0;
struct S_001EDA98__2C;
struct S_001EDE1C;
struct S_001EDEA0;
struct S_001EDEF0;
struct S_001EDEF0_;
struct S_001EDF80;
struct S_001EDF80_;
struct S_001EDFE0;
struct S_001EE0F8;
struct S_001EE134;
struct S_001EE1A8;
struct S_001EE1F8_;
struct S_001EE244;
struct S_001EE2A8;
struct S_001EE2A8_;
struct S_C_003D7DD8_0;
namespace nn { namespace fs { class ArchiveResource; } }
namespace nn { namespace fs { class Path; } }
namespace nn { namespace fs { class ServerArchive; } }
namespace nn { namespace fs { class ServerDirectory; } }
namespace nn { namespace fs { class ServerFile; } }

// 0x8 bytes, as far as is known
struct S_001EDEF0
{
    S_001EDEF0* unk0; // 0
    s32 unk4; // 4
};

// 0x30 bytes, as far as is known
struct S_C_003D7DD8_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x8 bytes, as far as is known
struct S_001ED6CC_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001ED6CC
{
    S_001ED6CC_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EDA98
{
    S_001EDA98_0* unk0; // 0
};

// An archive that the system's file server has opened; everything is asked of it.
// 0x10 bytes, as far as is known
class nn::fs::ServerArchive
{
public:
    virtual s32 openFile(nn::fs::ServerFile** outFile, nn::fs::Path* path, s32 openMode); // 001EDA98 v00
    virtual s32 openDirectory(nn::fs::ServerDirectory** outDirectory, nn::fs::Path* path); // 001ED6CC v04
    virtual s32 deleteFile(nn::fs::Path* path); // 001ED638 v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 deleteDirectory(nn::fs::Path* path); // 001ED808 v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 createFile(nn::fs::Path* path, s32 sizeLow, s32 sizeHigh); // 001ED5C8 v18
    virtual s32 createDirectory(nn::fs::Path* path); // 001ED79C v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual void destroy(); // 001ED6A0 v28
    virtual ~ServerArchive(); // 001EDC34 v2C
    s32 getSession(); // 0023E3F8

    s32 mSession; // 4
    s32 mArchiveLow; // 8
    s32 mArchiveHigh; // C
};

// 0x54 bytes, as far as is known
struct S_001EDA98_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    u8 unk1C[0x4];
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    S_001EDA98 unk2C; // 2C
    S_0023E420 unk30; // 30
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    nn::fs::ServerArchive unk44; // 44
};

// 0x8 bytes, as far as is known
struct S_001EDA98_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001EDE1C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EDEA0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EDEF0_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EDF80
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EDF80_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EDFE0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EE0F8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EE134
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EE1A8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EE1F8_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EE244
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EE2A8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EE2A8_
{
    s32 unk0; // 0
};

// How big a medium is and how much of it is free, in clusters.
// 0x10 bytes, as far as is known
class nn::fs::ArchiveResource
{
public:
    u32 mSectorSize; // 0
    u32 mClusterSize; // 4
    u32 mClusterNum; // 8
    u32 mFreeClusterNum; // C
};

// 0x4 bytes, as far as is known
struct S_001EDA98__2C
{
    s32* unk0; // 0
};

namespace nn { namespace fs { s32 ipcCreateFile(s32* session, s32 transaction, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize, s32 attributes, s32 sizeLow, s32 sizeHigh); } } // 001EDE1C
namespace nn { namespace fs { s32 ipcDeleteFile(s32* session, s32 transaction, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize); } } // 001EDEA0
namespace nn { namespace fs { s32 ipcGetFormatInfo(s32* session, u32* totalSize, s32* maxDirectoryNum, s32* maxFileNum, bool* isDuplicateAll, s32 archiveId, s32 pathType, void* path, u32 pathSize); } } // 001EDEF0
namespace nn { namespace fs { s32 ipcOpenDirectory(s32* session, s32* outDirectory, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize); } } // 001EDF80
namespace nn { namespace fs { s32 ipcControlArchive(s32* session, s32 a1, s32 archiveLow, s32 archiveHigh, s32 action, void* input, u32 inputSize, void* output, u32 outputSize); } } // 001EDFE0
namespace nn { namespace fs { s32 ipcIsSdmcWritable(s32* session, bool* outIsWritable); } } // 001EE0F8
namespace nn { namespace fs { s32 ipcCreateDirectory(s32* session, s32 transaction, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize, s32 attributes); } } // 001EE134
namespace nn { namespace fs { s32 ipcDeleteDirectory(s32* session, s32 transaction, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize); } } // 001EE1A8
namespace nn { namespace fs { s32 ipcGetArchiveResource(s32* session, nn::fs::ArchiveResource* outResource, s32 mediaType); } } // 001EE1F8
namespace nn { namespace fs { s32 ipcGetExtDataBlockSize(s32* session, s64* outTotalBlockNum, s64* outFreeBlockNum, s32* outBlockSize, s32 mediaType, s32 unused, s32 idLow, s32 idHigh); } } // 001EE244
namespace nn { namespace fs { s32 ipcOpenFile(s32* session, s32* outFile, s32 transaction, s32 unused, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize, s32 openMode, s32 attributes); } } // 001EE2A8
namespace nn { namespace fs { s32 ipcCloseArchive(s32* session, s32 unused, s32 archiveLow, s32 archiveHigh); } } // 0023E3CC

extern u8 data_003D7D8C[];
