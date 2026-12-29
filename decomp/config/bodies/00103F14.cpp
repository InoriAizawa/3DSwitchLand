s32 nn::fs::getRomRequiredMemorySize(s32 maxFile, s32 maxDirectory, bool usesCache)
{
    s32 header[10]; // the size of the header, then the offset and the size of each of the four tables
    s32 session;
    s32 b3c[4];
    s32 b2c;
    s32 b28;
    s32 fileHandle;
    s32 v7;
    s32 requiredSize;
    s32 v16;
    fileHandle = 0;
    b2c = (s32)&b2c;
    b28 = 1;
    field<s32>(b3c, 0x0) = 0;
    field<s32>(b3c, 0x4) = 0;
    field<s32>(b3c, 0xC) = 1;
    field<s32>(b3c, 0x8) = 0;
    session = sFsSession;
    s32 result = nn::fs::ipcOpenFileDirectly(&session, &fileHandle, 0, 3, 1, (void*)b2c, 1, 2, b3c, 0xC, 1, 0);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    s32 fileHandle2 = fileHandle;
    void* file = sServerFileHeap.alloc();
    if (file) {
        field<s32>(file, 0x0) = (s32)data_003D7D8C;
        field<s32>(file, 0x4) = fileHandle2;
    }
    if (!file) {
        s32 v6 = ::svc<0x23, 0x1>(v7, fileHandle);
        nn::err::throwFatalResult((s32)(s32)0xF96047A2);
    }
    s32 v10 = 0;
    if (usesCache) {
        s32 v12 = vcall<s32>(file, 0x0, (s32)&b28, 0, 0, (s32)header, 0x28) & (s32)0x80000000;
        s32 v13 = 0;
        requiredSize = -1;
        if (v12 >= v13) {
            v12 = b28;
            v13 = 0x28;
        }
        v10 = v12 != v13 ? requiredSize : header[2] + header[4] + header[6] + header[8];
        if (v10 < 0) goto L5E;
    }
    requiredSize = (maxFile << 4) + maxDirectory * 0x14 + v10;
L5E:;
    if (requiredSize <= 0) {
        s32 v15 = ::svc<0x23, 0x1>(v16, fileHandle);
        nn::err::throwFatalResult((s32)(s32)0xF96047A2);
    }
    vcall<void>(file, 0x20);
    return requiredSize;
}
