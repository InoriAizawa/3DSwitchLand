#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "MapObj/NoteObjItem.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class LifeTimer;
class NoteObjGenerator;
struct S_NoteObjGenerator_64;
namespace al { class ActorInitInfo; }
namespace al { class LiveActorGroup; }

// 0x4 bytes, as far as is known
struct S_NoteObjGenerator_64
{
    s32 unk0; // 0
};

// A big note that flies along its rail and leaves notes behind; whoever takes all of them in time gets the item.
// 0x88 bytes
class NoteObjGenerator : public al::MapObjActor
{
public:
    NoteObjGenerator(const sead::SafeString& name); // 00171828
    virtual void init(const al::ActorInitInfo& info); // 0017132C v04
    virtual void kill(); // 001715B0 v14
    virtual void control(); // 001715D0 v4C
    void exeDisappear(); // 00170F84
    void onGetNote(); // 001710CC

    al::LiveActorGroup* mNoteObjGroup; // 60
    LifeTimer** mLifeTimers; // 64
    f32 mMoveSpeed; // 68
    f32 mNoteInterval; // 6C
    s32 mAppearNum; // 70
    s32 mLifeTime; // 74
    bool mIsStartedBgm; // 78
    u8 unk79[0x3];
    f32 mFramesSinceGet; // 7C
    s32 mMelodyIndex; // 80
    NoteObjItem mItem; // 84
    u8 unk85[0x3];
};

namespace al { void stopNoteObjBgm(); } // 001D567C
namespace al { void changeToNoteObjBgm(); } // 001D5814
