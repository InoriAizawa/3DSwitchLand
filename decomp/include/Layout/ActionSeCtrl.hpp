#pragma once

#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActionSeCtrl; }
namespace al { class ActionSeList; }
namespace al { class AudioKeeper; }

// 0x18 bytes, as far as is known
class al::ActionSeCtrl
{
public:
    static al::ActionSeCtrl* tryCreate(al::AudioKeeper* audioKeeper); // 001CBF94
    void startAction(const sead::SafeString& actionName); // 00270BA4
    void update(f32 frame, f32 frameRate); // 001CBF68

    u8 unk0[0x4];
    sead::PtrArrayImpl mSeLists; // 4
    al::ActionSeList* mCurrentList; // 10
    al::AudioKeeper* mAudioKeeper; // 14
};
