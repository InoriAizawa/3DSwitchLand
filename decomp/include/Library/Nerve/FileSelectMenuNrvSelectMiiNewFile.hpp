#pragma once

#include "Library/Cfl/StoreData.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class FileSelectMenuNrvSelectMiiNewFile;
class MiiSelectorConfig;
class MiiSelectorResult;
class MiiSelectorWork;
struct S_00377D30;
namespace al { class NerveKeeper; }
namespace cfl { class AdditionalInfo; }

// 0x8 bytes, as far as is known
struct S_00377D30
{
    s32 unk0; // 0
    u16 unk4; // 4
    u8 unk6[0x2];
};

// The system's Mii selector is open for an empty file: the chosen Mii begins it, canceling goes back to the files.
// 0x4 bytes, as far as is known
class FileSelectMenuNrvSelectMiiNewFile : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035CF38 v00

};

// 0x84 bytes, as far as is known
class MiiSelectorResult
{
public:
    s32 mIsCanceled; // 0
    s32 mIsGuest; // 4
    s32 mGuestIndex; // 8
    cfl::StoreData mMii; // C
    u8 unk6C[0x18];
};

namespace nn { namespace applet { bool isRegistered(s32 appletId); } } // 00296900
namespace nn { namespace applet { s32 startMiiSelector(MiiSelectorConfig* config, MiiSelectorWork* work); } } // 0030DC7C
namespace nn { namespace applet { void preloadMiiSelector(); } } // 0030DD14
namespace nn { namespace applet { void waitForPreloadedMiiSelector(); } } // 0030DD24
namespace rp { bool isNoNameMii(cfl::StoreData* mii); } // 00325DF8
namespace rp { bool getMiiInfo(cfl::AdditionalInfo* info, cfl::StoreData* mii); } // 00326030
namespace rp { bool selectMii(cfl::StoreData* mii, bool isCancelEnabled); } // 003260A4
namespace rp { void fillGuestWhitelist(u8* whitelist, u8 isAllowed); } // 00377D30
