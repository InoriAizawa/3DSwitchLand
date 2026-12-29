#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

class CounterCollectCoin;
class CounterCollectCoinNrvAppear;
class CounterCollectCoinNrvStandBy;
class MessageTagReplacer;
struct S_001E5D44_0;
struct S_001E5D44_14;
namespace al { class LayoutInitInfo; }
namespace nw { namespace lyt { class Pane; } }

// 0x30 bytes, as far as is known
struct S_001E5D44_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_001E5D44_14
{
    S_001E5D44_14* unk0; // 0
};

// Shows which of the three star coins of the course were collected.
// 0x34 bytes
class CounterCollectCoin : public al::LayoutActor
{
public:
    CounterCollectCoin(const al::LayoutInitInfo& info); // 00187CD4
    virtual void appear(); // 00187CB4 v04
    void updatePane(const char* paneName); // 002D16C4

    bool* mIsGot; // 30
};

namespace rp { void setTextBoxStringRecursive(nw::lyt::Pane* pane, const char16* text, MessageTagReplacer* replacer); } // 001E5D44
namespace rp { s32 getStringLengthWithTag(const char16* text); } // 001E8A18
namespace rp { void setPaneStringWithTagProcessor(al::LayoutActor* layout, const char* paneName, const char16* text, MessageTagReplacer* replacer); } // 002256E0
namespace rp { void setPaneStringWithTag(al::LayoutActor* layout, const char* paneName, const char16* text); } // 00268DA4

extern u8 data_003D1184[];
extern CounterCollectCoinNrvAppear sCounterCollectCoinNrvAppear;
extern CounterCollectCoinNrvStandBy sCounterCollectCoinNrvStandBy;
