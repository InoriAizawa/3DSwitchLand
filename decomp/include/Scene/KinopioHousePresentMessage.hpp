#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Types.hpp"

class KinopioHousePresentMessage;
class KinopioHousePresentMessageNrvEnd;
class KinopioHousePresentMessageNrvWait;
class PlayerPuppet;
namespace al { class LayoutInitInfo; }

// A Kinopio House with a present: who enters the area is told whose Mii left it.
// 0x10 bytes
class KinopioHousePresentMessage : public al::NerveExecutor
{
public:
    KinopioHousePresentMessage(const al::LayoutInitInfo& info); // 001B9264

    PlayerPuppet* mPuppet; // 8
    const char16* mText; // C
};

namespace rp { void replaceMessageNumber(const char16* buffer, s32 size, const char16* message, s32 number); } // 002CF670

extern KinopioHousePresentMessageNrvWait sKinopioHousePresentMessageNrvWait;
extern KinopioHousePresentMessageNrvEnd sKinopioHousePresentMessageNrvEnd;
