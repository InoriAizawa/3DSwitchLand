#pragma once

#include "Library/Scene/ISceneObjTypes.hpp"
#include "Types.hpp"

class PlayerHolderEntry;
class PlayerPuppet;
namespace al { class LiveActor; }

// 0xc bytes
class PlayerHolder : public al::ISceneObj
{
public:
    PlayerHolder(); // 001369A4
    void endPuppet(); // 00276D14
    PlayerPuppet* tryStartPuppet(); // 002579F0
    void setPlayer(al::LiveActor* player); // 00274EAC

    PlayerHolderEntry* mEntry; // 4
    bool mIsPuppetActive; // 8
    u8 unk9[0x3];
};
