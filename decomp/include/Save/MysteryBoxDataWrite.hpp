#pragma once

#include "Layout/FileInfo.hpp"
#include "Library/Cfl/CflDataSource.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class MysteryBoxData;
namespace cfl { class AdditionalInfo; }
namespace cfl { class UnwrapWork; }
namespace cfl { class WrappedPack; }
namespace sead { class RamReadStream; }
namespace sead { class Stream; }

// A mystery box of the course select: its stage, who sent it by StreetPass and what became of it.
// 0x70 bytes, as far as is known
class MysteryBoxData
{
public:
    MysteryBoxData(); // 0026AE9C
    void clear(); // 0014EAC0
    void setStageType(s32 stageType); // 0025B3A0
    bool tryRefill(); // 0014E804
    bool readMessage(sead::RamReadStream* stream, cfl::WrappedPack* wrappedPack, cfl::UnwrapWork* unwrapWork); // 0014E884
    void read(sead::RamReadStream* stream); // 0014E9B8
    void copy(MysteryBoxData* other); // 0014EA70
    void setOpened(); // 0014EB04
    void setEmpty(s32 worldIndex); // 00291298
    bool isLongStage(); // 0025B4EC
    void write(sead::Stream* stream); // 002170C4

    cfl::StoreData mMii; // 0
    s8 mStageType; // 60
    s8 mStarNum; // 61
    bool mIsAssistBlockUnused; // 62
    bool mIsEmpty; // 63
    bool mIsReceived; // 64
    bool mIsOpened; // 65
    u8 unk66[0x2];
    sead::DateTime mTime; // 68
};

namespace rp { void showErrorMessage(const char* label); } // 00217170
namespace cfl { CflResult getAdditionalInfo(cfl::AdditionalInfo* info, CflDataSource source, void* data, s32 index, bool isCheckFontRegion); } // 002171DC
