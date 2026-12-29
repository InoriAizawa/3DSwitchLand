#pragma once

#include "Types.hpp"

class FileSelectMenuNrvAppear;
class MiiTexture;
struct S_002647A4;
struct S_002647FC;
class WindowConfirm;
class WindowConfirmSingle;
namespace al { class LayoutInitInfo; }
namespace cfl { class CreateID; }
namespace cfl { class StoreData; }

// 0x4 bytes, as far as is known
struct S_002647FC
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_002647A4
{
    s32 unk0; // 0
    s32 unk4; // 4
    u16 unk8; // 8
    u8 unkA[0x2];
};

MiiTexture* createMiiTexture(s32 width, s32 height, s32 format, u32 backgroundColor); // 002645BC
bool isEqualMiiData(cfl::StoreData* a, cfl::StoreData* b); // 00264720
bool tryGetOfficialMii(cfl::StoreData* mii, cfl::CreateID* createId); // 00264768
bool tryGetMiiCreateID(cfl::CreateID* createId, cfl::StoreData* mii); // 002647A4
namespace rp { s32 findLastSavedFileIndex(); } // 00264830
namespace rp { WindowConfirm* createWindowFileCopy(al::LayoutInitInfo* info); } // 002CF8C0
namespace rp { WindowConfirm* createWindowFileRemove(al::LayoutInitInfo* info); } // 002D04D0
namespace rp { WindowConfirm* createWindowFileReplace(al::LayoutInitInfo* info); } // 002D0CE0
namespace rp { WindowConfirmSingle* createWindowFileCopyResult(al::LayoutInitInfo* info); } // 002D108C
namespace rp { WindowConfirmSingle* createWindowFileCreateResult(al::LayoutInitInfo* info); } // 002D12E4
namespace rp { WindowConfirmSingle* createWindowFileRemoveResult(al::LayoutInitInfo* info); } // 002D1330
namespace rp { WindowConfirmSingle* createWindowFileReplaceResult(al::LayoutInitInfo* info); } // 002D13F0
namespace rp { WindowConfirmSingle* createWindowNotCreatedMyMii(al::LayoutInitInfo* info); } // 002D1644

extern FileSelectMenuNrvAppear sFileSelectMenuNrvAppear;
