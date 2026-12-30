#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class BgmDirector; }
namespace al { class BgmLineDirector; }
namespace al { class BgmPlayParamList; }

// 0x14 bytes
class al::BgmDirector : public al::NerveExecutor
{
public:
    BgmDirector(bool isMute); // 001D5CD8
    void startBgm(const char* bgmName); // 0025FB48
    void startLineStarBgm(const char* bgmName); // 0025FB90
    void stopBgm(s32 fadeFrames); // 001D34D0
    void init(const char* stageName, s32 scenario, al::BgmPlayParamList* playParamList); // 001D5BC0
    void startStageBgm(const char* name); // 001D5B54
    void stopStarBgm(s32 fadeFrames); // 001D3564
    void pauseMiniGameLine(s32 fadeFrames); // 001D375C
    void changeVolume(s32 volumeKind, s32 frames); // 001D5A48
    s32 getPlayingKeyNumber(); // 001D3AA0
    void stopMiniGameLine(s32 fadeFrames); // 001D376C
    void pause(s32 fadeFrames); // 001D5830
    void resume(s32 fadeFrames); // 001D58B0
    bool isPlayingStarBgm(); // 001D3888
    bool isBeat(s32 beat); // 001D3AD0
    void startFanfare(const char* name); // 001D57CC
    bool isEnableStart(); // 0024551C

    al::BgmLineDirector* mLineDirector; // 8
    bool mIsPaused; // C
    bool mIsMute; // D
    bool mIsBeatStage; // E
    u8 unkF[0x1];
    s32 mVolumeKind; // 10
};
