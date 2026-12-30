enum { cOfficialMiiNum = 100, cDefaultMiiNum = 6 };

CflResult cfl::getStoreData(cfl::StoreData* data, CflDataSource source, s32 index)
{
    if (!cfl::isInitialized()) return cCflResult_NotInitialized;

    cfl::MiiDataOfficial* mii = NULL;
    if (source == cCflDataSource_Official) {
        if ((u32)index >= cOfficialMiiNum) return cCflResult_InvalidParam;
        mii = cfl::getOfficialData(index, true);
    } else if (source == cCflDataSource_Default) {
        if ((u32)index >= cDefaultMiiNum) return cCflResult_InvalidParam;
        mii = cfl::getDefaultMii((cfl::DefaultMiiList*)&sDefaultMiiNum, index);
    }
    if (mii == NULL) return cCflResult_NotFound;

    cfl::makeStoreData(data, mii, true, mii->mCreatorName);
    return cCflResult_Success;
}
