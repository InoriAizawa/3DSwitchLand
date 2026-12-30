#pragma once

#include "Library/Cfl/CflResult.hpp"
#include "Types.hpp"

class LmsBinary;
namespace cfl { class AuthorID; }
namespace cfl { class FileAccessor; }

s32 LMSi_AnalyzeMessageBinary(LmsBinary* binary); // 00110D4C
void LMS_CloseMessage(LmsBinary* message); // 00110E50
void LMSi_Free(void* memory); // 00110E70
s32 LMSi_GetHashTableIndexFromLabel(const char* label, s32 num); // 00110E80
const char* LMSi_GetTagGroup(LmsBinary* project, s32 group); // 00110EC0
s32 LMSi_MemCmp(const char* a, const char* b, s32 size); // 00110EFC
namespace cfl { void stepDeleteFile(cfl::FileAccessor* file); } // 00110F8C
namespace cfl { void drawBackground(s32 width, s32 height, u32 color, bool isBehind); } // 00111040
namespace cfl { CflResult copyFile(const char* to, const char* from, s32 size); } // 001111B8
namespace cfl { void finalizeImpl(bool isWithoutSave); } // 0011158C
namespace cfl { void stepGetFileSize(cfl::FileAccessor* file); } // 0011168C
namespace cfl { void stepWriteFile(cfl::FileAccessor* file); } // 001117C0
namespace cfl { cfl::AuthorID* getOwnAuthorID(); } // 00111958
namespace cfl { void stepDatabaseCrc(); } // 00111964

extern s32 data_003A7A7C;
extern u8 data_003A7A88[];
