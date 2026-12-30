enum { cMiddleDBMagic = 0x444D4643 };                                      // CFMD

enum { cOfficialMiiNum = 100, cDefaultMiiNum = 6 };

// Miis that a program has collected.
struct MiddleDB
{
    u32 mMagic; // 0
    u8 unk4[0x8];
    cfl::MiiDataOfficial* mMiis; // C
    u16 mMaxNum; // 10
    u16 mNum; // 12
};

static CflResult readOfficialMii(cfl::CharInfo* charInfo, u32 index)
{
    if (charInfo == NULL || index >= cOfficialMiiNum) return cCflResult_InvalidParam;
    cfl::MiiDataOfficial* mii = cfl::getOfficialData(index, true);
    if (mii == NULL) return cCflResult_InvalidData;
    cfl::unpackCharInfo(charInfo, mii, true, mii->mCreatorName);
    return cfl::isCharInfoValid(charInfo, true) ? cCflResult_Success : cCflResult_InvalidData;
}

static bool readMiddleMii(cfl::CharInfo* charInfo, const MiddleDB* database, s32 index)
{
    if ((u32)index >= database->mMaxNum || database->mNum == 0) return false;
    const cfl::MiiDataOfficial* mii = &database->mMiis[index];
    if (cfl::isCreateIDEmpty(&mii->mCreateID)) return false;
    cfl::unpackCharInfo(charInfo, mii, true, mii->mCreatorName);
    return true;
}

CflResult cfl::getCharInfo(cfl::CharInfo* charInfo, CflDataSource source, void* data, s32 index)
{
    if (!cfl::isInitialized()) return cCflResult_NotInitialized;

    u32 magic = 0;
    if (data != NULL) memcpy(&magic, data, sizeof(magic));

    CflResult result = cCflResult_NotInitialized;
    switch (source) {
    case cCflDataSource_Official:
        result = readOfficialMii(charInfo, index);
        break;
    case cCflDataSource_Default: {
        if ((u32)index >= cDefaultMiiNum) return cCflResult_InvalidParam;
        cfl::MiiDataOfficial* mii = cfl::getDefaultMii((cfl::DefaultMiiList*)&sDefaultMiiNum, index);
        cfl::unpackCharInfo(charInfo, mii, true, mii->mCreatorName);
        result = cCflResult_Success;
        break;
    }
    case cCflDataSource_MiddleDB:
        if (data == NULL || magic != cMiddleDBMagic) return cCflResult_InvalidParam;
        result = readMiddleMii(charInfo, (const MiddleDB*)data, index) ? cCflResult_Success : cCflResult_InvalidData;
        break;
    case cCflDataSource_StoreDataOfficial:
    case cCflDataSource_StoreData: {
        if (data == NULL || magic == cMiddleDBMagic) return cCflResult_InvalidParam;
        const cfl::StoreData* storeData = &((const cfl::StoreData*)data)[index];
        if (cfl::calcCrc16(0, storeData, sizeof(cfl::StoreData)) != 0) return cCflResult_InvalidData;
        u16 officialIndex;
        if (source == cCflDataSource_StoreDataOfficial && cfl::findOfficialMii(&officialIndex, &storeData->mCreateID)) {
            result = readOfficialMii(charInfo, officialIndex);
        } else {
            cfl::unpackCharInfo(charInfo, storeData, true, storeData->mCreatorName);
            result = cCflResult_Success;
        }
        break;
    }
    }
    if (result != cCflResult_Success) return result;
    if (cfl::isCreateIDEmpty(&charInfo->mCreateID) || !cfl::isCharInfoValid(charInfo, true)) return cCflResult_InvalidData;
    return cCflResult_Success;
}
