#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class ProductStageStartParam;
namespace al { class LayoutInitInfo; }

// The curtain that closes before a course with its name, the star coins, the lives and the best time, and after it with the time it took.
// 0x38 bytes
class WipeCurtain : public al::LayoutActor
{
public:
    WipeCurtain(const char* name, const al::LayoutInitInfo& info); // 00186654
    void setBestTime(s32 time); // 001863D0
    void setClearTime(s32 time, bool isNew); // 001864A4
    void appearResult(); // 00186484
    void setPlayerLeftNum(s32 num); // 001865A0
    void startClose(); // 00186628
    void startOpen(); // 00186594
    void startOpenResult(); // 00186648
    bool isResultWait(); // 0032B970
    void setWorldText(ProductStageStartParam* startParam); // 0018655C
    void setCollectCoinText(ProductStageStartParam* startParam); // 001865BC

    s32 mTime; // 30
    bool mIsClearTimeNew; // 34
    u8 unk35[0x3];
};
