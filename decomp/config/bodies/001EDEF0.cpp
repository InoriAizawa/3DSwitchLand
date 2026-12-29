s32 nn::fs::ipcGetFormatInfo(s32* session, u32* totalSize, s32* maxDirectoryNum, s32* maxFileNum, bool* isDuplicateAll, s32 archiveId, s32 pathType, void* path, u32 pathSize)
{
    s32 v2;
    field<s32>(tls(), 0x8C) = pathSize;
    field<s32>(tls(), 0x90) = 0 | pathSize << 0xE | 2;
    field<s32>(tls(), 0x94) = (s32)path;
    field<s32>(tls(), 0x88) = pathType;
    field<s32>(tls(), 0x84) = archiveId;
    field<s32>(tls(), 0x80) = 0x84500C2;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *totalSize = field<s32>(tls(), 0x88);
        *maxDirectoryNum = field<s32>(tls(), 0x8C);
        *maxFileNum = field<s32>(tls(), 0x90);
        *(u8*)isDuplicateAll = field<u8>(tls(), 0x94);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}
