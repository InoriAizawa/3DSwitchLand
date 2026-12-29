#pragma once

#include "Item/StockItem.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class NamedFlags;
class ProductStateStageNrvDestroy;
struct S_0015B478_4;
class StageSceneNrvClear;
class StageSceneNrvMissEnd;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_0015B478_4
{
    const char* unk0; // 0
};

// Up to 31 flags that are looked up by name.
// 0xc bytes, as far as is known
class NamedFlags
{
public:
    NamedFlags(const char**names, s32 num); // 0026AD14
    void off(const char* name); // 0015B478
    bool isOn(const char* name); // 0026B044
    void on(const char* name); // 0026B42C
    void clear(); // 0026AE90

    u32 mFlags; // 0
    const char**mNames; // 4
    s32 mNum; // 8
};

// Saves what the player got according to how the stage was left, destroys the scene and chooses what comes next.
// 0x4 bytes, as far as is known
class ProductStateStageNrvDestroy : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00183290 v00

};

namespace rp { void saveStageWorldWarp(); } // 0016B388
namespace rp { s32 getClearTime(); } // 0016B414
namespace rp { bool isExistStreetPassBox(); } // 0016B438
namespace rp { void saveStageClear(); } // 0016B464
namespace rp { void saveStageMiss(); } // 0016BDD4
namespace rp { void saveStageGoBack(); } // 0016BE38
namespace rp { void offPlaySessionFlag(const char* name); } // 00176A2C
namespace rp { void setCheckpointIndex(s32 checkpointIndex); } // 00176B34
namespace rp { void setPlaySessionStockItem(StockItem stockItem); } // 00176B54
namespace rp { bool tryOpenChampionship(); } // 0025B1EC

extern StageSceneNrvClear sStageSceneNrvClear;
extern StageSceneNrvMissEnd sStageSceneNrvMissEnd;
