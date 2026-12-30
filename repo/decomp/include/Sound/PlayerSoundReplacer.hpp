#pragma once

#include "Library/Sound/SoundReplacer.hpp"

namespace al { class SoundReplaceTarget; }

// Does nothing itself: Mario's sounds are played as they are.
// 0x4 bytes, as far as is known
class PlayerSoundReplacer : public al::SoundReplacer
{
public:
    PlayerSoundReplacer(); // 00211BC0
    ~PlayerSoundReplacer(); // 002D2A44
    virtual void replace(al::SoundReplaceTarget* sound); // 003449A8 v08

};
