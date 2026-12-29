#include "Library/Save/SaveDataSequenceFormatParts.hpp"

#include "Library/Resource/Resource.hpp"
#include "Library/Save/SaveDataSequenceFormat.hpp"
#include "Raw.hpp"
#include "Types.hpp"

al::SaveDataSequenceFormat::SaveDataSequenceFormat()
{
    mMaxFileNum = 0;
    mMaxDirectoryNum = 0;
}

s32 al::SaveDataSequenceFormat::threadFunc(const char* fileName)
{
    s32 result = nn::fs::FormatSaveData(mMaxFileNum, mMaxDirectoryNum, true);
    if ((result & (s32)0x80000000) >= 0) result = 0;
    return result;
}

s32 nn::fs::FormatSaveData(s32 maxFileNum, s32 maxDirectoryNum, bool isDuplicateAll)
{
    s32 b28[2];
    s32 session;
    s32 directoryBucketNum = nn::fs::calcHashBucketNum(maxDirectoryNum);
    s32 fileBucketNum = nn::fs::calcHashBucketNum(maxFileNum);
    field<s32>(b28, 0x0) = (s32)b28;
    field<s32>(b28, 0x4) = 1;
    session = sFsSession;
    return nn::fs::ipcFormatSaveData((s32)&session, 4, 1, b28, 1, 0x200, maxDirectoryNum, maxFileNum, directoryBucketNum, fileBucketNum, isDuplicateAll);
}

s32 nn::fs::ipcFormatSaveData(s32 session, s32 archiveId, s32 pathType, void* path, u32 pathSize, u32 blockNum, s32 maxDirectoryNum, s32 maxFileNum, s32 directoryBucketNum, s32 fileBucketNum, bool isDuplicateAll)
{
    s32 args[] = { pathSize, blockNum, maxDirectoryNum, maxFileNum, directoryBucketNum, fileBucketNum, isDuplicateAll };
    s32 v8;
    s32 v = field<s32>(args, 0x4);
    s32 v2 = field<s32>(args, 0x8);
    s32 v3 = field<s32>(args, 0xC);
    s32 v4 = field<s32>(args, 0x10);
    s32 v5 = field<s32>(args, 0x14);
    s32 v6 = field<s32>(args, 0x0);
    field<s32>(tls(), 0x84) = archiveId;
    field<s32>(tls(), 0x88) = pathType;
    field<s32>(tls(), 0x8C) = v6;
    field<s32>(tls(), 0x90) = v;
    field<s32>(tls(), 0x94) = v2;
    field<s32>(tls(), 0x98) = v3;
    field<s32>(tls(), 0x9C) = v4;
    field<s32>(tls(), 0xA0) = v5;
    field<s32>(tls(), 0x80) = 0x84C0242;
    field<u8>(tls(), 0xA4) = field<u8>(args, 0x18);
    field<s32>(tls(), 0xA8) = 0 | v6 << 0xE | 2;
    field<s32>(tls(), 0xAC) = (s32)path;
    s32 result = ::svc<0x32, 0x1>(v8, field<s32>(session, 0x0));
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::fs::calcHashBucketNum(s32 entryNum)
{
    s32 bucketNum;
    if ((u32)entryNum <= 3) return 3;
    if ((u32)entryNum > 0x13) {
        s32 i = 0;
        s32 v = i;
        do {
            bucketNum = entryNum + i;
            if ((bucketNum & 1) != 0) {
                s32 v3 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)bucketNum)) >> 32) >> 1;
                if (v3 - (v3 << 2) + bucketNum != 0) {
                    s32 v4 = -((u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xCCCCCCCD * (u32)bucketNum)) >> 32) >> 2);
                    if (v4 * 5 + bucketNum != 0) {
                        s32 v5 = (u32)(s32)((join(0x49249249, v) + (s64)((u64)(u32)bucketNum * (u32)0x49249249)) >> 32) >> 1;
                        if (v5 - (v5 << 3) + bucketNum != 0 && (s32)(((u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xBA2E8BA3 * (u32)bucketNum)) >> 32) >> 3) * (-0xB) + bucketNum) != 0 && (s32)(((u32)(s32)(((s64)((u64)(u32)0x4EC4EC4F * (u32)bucketNum)) >> 32) >> 2) * (-0xD) + bucketNum) != 0) {
                            s32 v6 = -((u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xF0F0F0F1 * (u32)bucketNum)) >> 32) >> 4);
                            if (v6 * 0x11 + bucketNum != 0) return bucketNum;
                        }
                    }
                }
            }
            i++;
        } while ((u32)i < 0x64);
    }
    bucketNum = entryNum | 1;
    return bucketNum;
}
