#pragma once

#include "Raw.hpp"
#include "System/PhotoTime.hpp"
#include "Types.hpp"

class DcfNumber;
class PhotoAttribute;
class PhotoDatabase;
class PhotoInfo;

// What the photo cache keeps of one photo: its names on the card, when it was taken, and what its maker note says.
// 0x50 bytes, as far as is known
class PhotoInfo
{
public:
    void clear(); // 0021A5B4
    void copyForDirectory(PhotoInfo* photoInfo, bool isTwl); // 0021A048
    void setDirectoryNumber(s32 number); // 0021A0A0
    void setDirectory(DcfNumber* number, bool isTwl); // 0021BC90
    void setFile(DcfNumber* number); // 0021BCEC
    s32 copyFileName(const char16* outName); // 0021C4E4
    s32 copyExtension(const char16* outExtension); // 0021C5EC
    s32 copyDirectoryName(const char16* outName); // 0021C70C
    static void copyDirectoryName(const char16* outName, s32 maxLength, PhotoInfo* photoInfo); // 0021C6F8
    void setFileName(const char* name); // 0021C854
    void setExtension(const char16* extension); // 00218EA4
    void setExtension(const char* extension); // 00218F6C
    void setParam(s32 index, s32 param); // 0021CB4C
    void setType(s32 type); // 0021CB8C
    void setCategory(s32 category); // 0021CBA8
    void setFlags(s32 flags); // 0021CBDC
    bool isParamSet(s32 index); // 00374B28
    s32 getParam(s32 index); // 00374CA8
    s32 getType(); // 00374B60
    s32 getCategory(); // 00374BB4
    s32 getFlags(); // 00374B50
    bool isValidTime(); // 00374B70
    bool isValid(); // 00374BC4
    static void copyForType(PhotoInfo* outInfo, PhotoInfo* photoInfo, s32 fileType, bool isTwl); // 0021CF98
    void setExtensionByType(s32 fileType); // 0021D000
    void setFileName(const char16* name); // 0021D020
    void setUsed(bool isUsed); // 0021D030
    void setAttribute(PhotoAttribute* attribute); // 0021D048
    void clearAll(); // 0021D2E8
    s32 getNumber(); // 0021D61C
    s32 getFileType(); // 0021D670
    bool isUsed(); // 0021D758
    void clearParam(s32 index); // 0030290C
    bool isValidFileName(); // 00301C7C
    s32 getDirectoryNumber(); // 00301DA0
    bool isValidDirectoryName(); // 00301ED8
    void setDirectoryName(const char16* name); // 0030299C

    char mExtension[4]; // 0
    char mFileName[8]; // 4
    char mDirectoryName[8]; // C
    PhotoTime mTakenTime; // 14
    PhotoTime mNoteTime; // 1C
    u32 mUniqueId; // 24
    u32 mUsedAndFlags; // 28
    u32 mCategoryAndType; // 2C
    s32 mParams[4]; // 30
    u32 mFileSize; // 40
    u8 unk44[0xc];
};

namespace rp { s32 parsePhotoDirectoryName(const char* name); } // 00301DA8
namespace rp { s32 calcPhotoNumLeftInSize(s32 archiveType, s64 freeSize, u32 photoSize, bool isTwl); } // 00301E00

extern PhotoDatabase* sPhotoDatabase;
