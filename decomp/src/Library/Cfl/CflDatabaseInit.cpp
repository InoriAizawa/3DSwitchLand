#include "Library/Cfl/CflDatabaseInit.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflDatabaseLoad.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflDefaultMii.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflHiddenDatabaseWrite.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Cfl/Coordinate.hpp"
#include "Library/Cfl/FileFunctionTable.hpp"
#include "Library/Cfl/Manager.hpp"
#include "Library/Cfl/MiiDataOfficial.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Cfl/ResourcePart.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern cfl::FileFunctionTable sCflMemoryFileFunctions;
extern u8 data_003A7A98[];
extern cfl::MiiDataOfficial sDefaultMiis[6];

void cfl::initDatabase(void** work, s32* workSize)
{
    cfl::mountDatabase();
    cfl::FileFunctionTable* fileFunctionTable = (cfl::FileFunctionTable*)cfl::getFileAccessorTable();
    if (sCflMemoryFile) fileFunctionTable = &sCflMemoryFileFunctions;
    s32 file = ((s32 (*)(s32, s32))fileFunctionTable->mCreate)((s32)work, (s32)workSize);
    field<s32>(file, 0x0) = (s32)fileFunctionTable;
    strlcpy((const char*)(file + 0x2C), "$CFLDB:/CFL_DB.dat", 0x104);
    sCflDatabaseFile = (cfl::FileAccessor*)file;
    void* database = cfl::allocateWork(work, workSize, 0xE560);
    sCflDatabase = (cfl::Database*)database;
    field<u8>(database, 0xE4C0) = 0;
    field<u8>(database, 0xE4C1) = 0;
    field<s32>(database, 0xE4D8) = 0;
    field<s32>(database, 0xE4DC) = 0;
    field<s32>(database, 0xE4D4) = 0;
    field<s32>(database, 0x0) = 0x474F4643;
    field<s32>(database, 0x4) = field<s32>(database, 0x4) & 0x1FF | 0x100;
    field<u8>(database, 0x4) = 0;
    __aeabi_memclr((u8*)database + 0x8, 0x23F0);
    field<s32>(database, 0x23F8) = 0x45484643;
    field<u16>(database, 0x23FC) = -1;
    s32 i = 0;
    field<u16>(database, 0x23FE) = -1;
    do {
        void* hiddenEntry = (u8*)database + i * 14 + 0x2400;
        __aeabi_memclr(hiddenEntry, 0xE);
        i++;
        field<u16>(hiddenEntry, 0xA) |= 0x7FFF;
        field<u16>(hiddenEntry, 0xC) |= 0x7FFF;
    } while (i < 0xBB8);
    __aeabi_memclr((u8*)database + 0xC810, 0xE);
    cfl::setCrc16(0, database, 0xC820);
    void* hiddenDatabase = cfl::allocateWork(work, workSize, 0x2A28);
    sCflHiddenDatabase = (cfl::HiddenDatabase*)hiddenDatabase;
    field<s32>(hiddenDatabase, 0x2A04) = 0;
    field<u8>(hiddenDatabase, 0x2A08) = 0;
    field<s32>(hiddenDatabase, 0x2A10) = 0;
    field<s32>(hiddenDatabase, 0x2A18) = -1;
    field<s32>(hiddenDatabase, 0x2A20) = 0;
    field<s32>(hiddenDatabase, 0x2A1C) = -1;
    field<s32>(hiddenDatabase, 0x2A24) = 0;
    __aeabi_memclr((u8*)database + 0xC820, 0x1CA0);
    field<s32>(database, 0xC820) = 0x41524643;
    sDefaultMiiNum = 6;
    for (s32 j = 0; j < 6; j++) {
        cfl::MiiDataOfficial* miiDataOfficial = &sDefaultMiis[j];
        cfl::makeDefaultMii(miiDataOfficial, j);
        cfl::getDefaultMiiCreateID(&miiDataOfficial->mCreateID, j, 0, 0);
        cfl::clearCreatorName(miiDataOfficial);
    }
    sIsSpecialMiiAllowed = false;
}

cfl::FileAccessor* cfl::createFileAccessor(void** work, s32* workSize, const char* path, s32* table)
{
    s32 v = ((s32 (*)(s32, s32))*table)((s32)work, (s32)workSize);
    field<s32>(v, 0x0) = (s32)table;
    strlcpy((const char*)(v + 0x2C), path, 0x104);
    return (cfl::FileAccessor*)v;
}

cfl::Coordinate* cfl::resetCoordinate()
{
    copy8Bytes((void*)&sCflCoordinate, (void*)data_003A7A98);
    return &sCflCoordinate;
}

cfl::ResourcePart* cfl::clearResourceInfo()
{
    s32 v = cfl::isInitialized();
    if (v != 0) v = (s32)&cfl::getManager()->mResource;
    s32 v2 = v;
    s32 v3 = v + 2;
    s32 v4 = v + 4;
    s32 i = 0x14;
    do {
        field<u16>(v, 0x0) = 0;
        v += 8;
        field<u16>(v3, 0x0) = 0;
        v3 += 8;
        i--;
        field<s32>(v4, 0x0) = 0;
        v4 += 8;
    } while (i != 0);
    field<u16>(v2, 0xAC) = 0;
    field<s32>(v2, 0xB0) = 0;
    field<s32>(v2, 0xB4) = 0;
    field<u8>(v2, 0xA8) = 0;
    field<s32>(v2, 0xA4) = 0;
    field<s32>(v2, 0xA0) = 0;
    return (cfl::ResourcePart*)v;
}

void cfl::initResourceFile(void** work, s32* workSize)
{
    sCflResourceFile = cfl::createFileAccessor(work, workSize, "$CFLRES:/CFL_Res.dat", (s32*)cfl::getFileAccessorTable());
}
