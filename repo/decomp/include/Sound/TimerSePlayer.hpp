#pragma once

#include "Library/Scene/ISceneObjTypes.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Sound/TimerSeState.hpp"
#include "Types.hpp"

namespace al { class AudioKeeper; }

// The ticking of everything that has a time limit; one player for all of them, so that it is heard only once.
// 0x14 bytes
class TimerSePlayer : public al::IUseAudioKeeper, public al::ISceneObj
{
public:
    TimerSePlayer(); // 00145158
    virtual al::AudioKeeper* getAudioKeeper(); // 0032768C v08
    void update(); // 00268E70
    void startTimeUp(); // 00145114

    al::AudioKeeper* mAudioKeeper; // 8
    TimerSeState mState; // C
    u8 unk10; // 10
    u8 unk11[0x3];
};
