#pragma once

#include "Library/Cfl/CflDataSource.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Types.hpp"

namespace cfl { class IconDesc; }

// A Mii for a picture on the screen.
// 0x68 bytes, as far as is known
class MiiIcon
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool load(); // 001D11B4 v08
    virtual void draw(s32 texture, s32 expression, cfl::IconDesc* desc); // 001D122C v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual bool isLoaded(); // 0033729C v14
    virtual bool isLoadable() { return false; } // v18
    virtual CflDataSource getSource(); // 001D1224 v1C

    bool mIsLoaded; // 4
    u8 unk5[0x3];
    cfl::StoreData mStoreData; // 8
};
