#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

class DualWipe;
class ProductSequence;
class TitleLogo;
class WipeHolder;
namespace al { class FunctorBase; }
namespace al { class InitializeThread; }
namespace al { class LayoutInitInfo; }

// 0x24 bytes, as far as is known
class WipeHolder
{
public:
    WipeHolder(const al::LayoutInitInfo& info); // 00183FFC
    bool isAnyActive(); // 00257E48
    void closeEndMiss(); // 0025CB68
    void killAll(); // 0025BC38
    void closeEndCurtain(); // 00183F74
    void startCloseSoftReset(); // 0027393C
    void tryCloseFadeBlack(s32 step); // 00257328
    void startCloseSpecialDokan(); // 00183FB8
    void killSoftReset(); // 00183F30
    void tryStartCloseBox(); // 00183F38
    void tryStartCloseKinopio(); // 00183F7C
    void closeEndBox(); // 00183FF4
    bool isCloseEnd(); // 00257074
    void closeEndFadeBlack(); // 0025DDD8
    void startOpenTitleLogo(s32 step); // 00256FD8
    void startOpenAll(); // 00212FAC
    void tryStartOpenCurtain(); // 0025DDE0
    void tryCloseFadeWhite(s32 step); // 00255BBC
    bool isActiveFadeBlack(); // 00257028
    bool isCloseEndSoftReset(); // 002738A0

    DualWipe* mFadeBlack; // 0
    DualWipe* mFadeWhite; // 4
    DualWipe* mWipeRing; // 8
    DualWipe* mWipeKinopio; // C
    DualWipe* mWipeBox; // 10
    DualWipe* mWipeSpecialDokan; // 14
    DualWipe* mWipeCurtain; // 18
    DualWipe* mFadeSoftReset; // 1C
    TitleLogo* mTitleLogo; // 20
};

namespace rp { void requestCaptureScreen(ProductSequence* productSequence); } // 00257058
namespace rp { void setInTitle(bool isInTitle); } // 0025719C
namespace rp { al::InitializeThread* startSceneInitializeThread(sead::Heap* heap, s32 priority, const al::FunctorBase& functor); } // 002571B4
namespace rp { void createSceneHeap(const char* stageName); } // 00257234
namespace rp { void savePlaySessionFigure(); } // 00257368
namespace rp { void freeSceneHeap(bool isFreeSceneResource); } // 002573BC
namespace rp { void saveGameOver(); } // 00257444
namespace rp { void endDrawCapturedScreen(ProductSequence* sequence); } // 00257498

extern u8 data_003D5A9C[];
extern s32 sStageSceneInitPriority;
