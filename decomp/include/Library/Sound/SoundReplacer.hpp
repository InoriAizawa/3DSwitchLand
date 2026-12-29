#pragma once


namespace al { class SoundReplaceTarget; }
namespace al { class SoundReplacer; }

// Does nothing; what the sound director uses until the game sets its own.
// 0x4 bytes, as far as is known
class al::SoundReplacer
{
public:
    virtual ~SoundReplacer(); // 001E3E68 v00
    virtual void replace(al::SoundReplaceTarget* sound); // 00336260 v08

};
