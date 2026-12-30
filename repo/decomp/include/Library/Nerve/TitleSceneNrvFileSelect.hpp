#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class FileSelectMenuNrvEnd;
struct S_0014C4F8;
struct S_001CC4E0;
class TitleSceneNrvFileSelect;
namespace al { class NerveKeeper; }

// 0xc bytes, as far as is known
struct S_0014C4F8
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_001CC4E0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// Runs the choice of the save file, over the title's own music and pictures.
// 0x4 bytes, as far as is known
class TitleSceneNrvFileSelect : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00353F8C v00

};

namespace rp { void setCurrentFileIndex(s32 fileIndex); } // 0014C4F8
namespace al { void stopAllSe(); } // 001BAAC4

extern s32 sSeVolumePlayerIds[12];
extern FileSelectMenuNrvEnd sFileSelectMenuNrvEnd;
