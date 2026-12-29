#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class FileSelectMenuNrvDecideNewFile;
namespace al { class NerveKeeper; }

// An empty file was chosen: goes on if the console has the player's own Mii, else a message comes first.
// 0x4 bytes, as far as is known
class FileSelectMenuNrvDecideNewFile : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035CBC0 v00

};

namespace cfl { s32 getMyMiiIndex(); } // 0010CD48
namespace cfl { bool isOfficialDataAvailable(s32 index); } // 0010D358
s32 tryGetMyMiiIndex(); // 0032600C
