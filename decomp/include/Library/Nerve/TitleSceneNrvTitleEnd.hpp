#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Types.hpp"

struct S_0010E928;
struct S_0010E928_;
struct S_0014E270_;
class TitleMenuNrvEnd;
class TitleSceneNrvFileSelect;
class TitleSceneNrvTitleEnd;
namespace al { class MiiSystem; }
namespace al { class NerveKeeper; }
namespace cfl { class AdditionalInfo; }
namespace cfl { class CreateID; }
namespace cfl { class HiddenMiiData; }
namespace sead { class DateTime; }

// 0x4c bytes, as far as is known
struct S_0010E928_
{
    u8 unk0[0x48];
    s32 unk48; // 48
};

// 0xb4 bytes, as far as is known
struct S_0010E928
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    S_0010A7F4 unk18; // 18
};

// 0x68c bytes, as far as is known
struct S_0014E270_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    u8 unkC[0x67c];
    s32 unk688; // 688
};

// The player pressed start: the logo goes, the Miis met on StreetPass are read, then the save files come.
// 0x4 bytes, as far as is known
class TitleSceneNrvTitleEnd : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035419C v00

};

namespace cfl { void unpackTime(u32* time, s32* year, s32* month, s32* day, s32* hour, s32* minute, s32* second); } // 0010E928
namespace cfl { s32 getHiddenMiiIndices(u16* indices, s32 order); } // 0010EA7C
bool getLatestSaveTime(sead::DateTime* time, s32 isIgnoreFuture); // 0016ADCC
void getHiddenMiiTime(sead::DateTime* time, cfl::HiddenMiiData* mii); // 00325E9C
bool isEqualCreateID(cfl::CreateID* a, cfl::CreateID* b); // 00325F04
bool isValidCreateID(cfl::CreateID* id); // 00325FF8
bool getMiiAdditionalInfo(cfl::AdditionalInfo* info, cfl::HiddenMiiData* mii); // 00326058
namespace al { al::MiiSystem* getMiiSystem(); } // 00326458

extern TitleSceneNrvFileSelect sTitleSceneNrvFileSelect;
extern TitleMenuNrvEnd sTitleMenuNrvEnd;
