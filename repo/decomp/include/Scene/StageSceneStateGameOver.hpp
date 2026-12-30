#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class DemoSceneObjHolder;
class GameOverMenu;
namespace al { class ActorInitInfo; }
namespace al { class SimpleLayoutAppearWaitEnd; }

// The scene after the last life is lost: a demo with the player's puppet and the question whether to go on.
// 0x28 bytes, as far as is known
class StageSceneStateGameOver : public al::NerveStateBase
{
public:
    StageSceneStateGameOver(s32 a1, s32 a2); // 001A8768
    virtual void appear(); // 001A8720 v10
    virtual void kill(); // 001A8714 v14
    bool isEndGameOver(); // 0032E4D8
    void init(const al::ActorInitInfo& info); // 001A85C0

    s32 unkC; // C
    s32 unk10; // 10
    al::SimpleLayoutAppearWaitEnd* mHeader; // 14
    al::SimpleLayoutAppearWaitEnd* mBottomPicture; // 18
    GameOverMenu* mMenu; // 1C
    DemoSceneObjHolder* mDemoObjHolder; // 20
    bool mIsStarted; // 24
    u8 unk25[0x3];
};
