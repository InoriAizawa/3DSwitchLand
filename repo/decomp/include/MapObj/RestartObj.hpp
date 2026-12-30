#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class RestartObj;
class RestartObjNrvAfter;
class RestartObjNrvBefore;
class RestartObjNrvShakeEnd;
class RestartObjNrvShakeInterval;
struct S_00185148;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_00185148
{
    s32 unk0; // 0
};

// The checkpoint flag in the middle of a course.
// 0x60 bytes
class RestartObj : public al::MapObjActor
{
public:
    RestartObj(const sead::SafeString& a1); // 00121E58
    virtual void init(const al::ActorInitInfo& info); // 00121DA4 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00121A80 v34

};

namespace rp { void tryGetStageTimerRestart(s32* time); } // 00185148
namespace rp { void restartStageTimer(); } // 0018B47C
namespace al { void startMtpAnimAndSetFrameAndStop(al::LiveActor* actor, const char* animName, f32 frame); } // 00277C90
namespace rp { bool isPlayerLuigi(); } // 00277CE4
namespace rp { s32 getCheckpointIndex(); } // 00277D14
namespace al { bool isMsgKickStoneAttack(u32 msg); } // 00277D24
namespace rp { void changePlayerFigureByKinokoSuper(al::HitSensor* playerSensor); } // 00277D34
namespace al { bool isMsgPlayerKick(u32 msg); } // 00277D5C

extern RestartObjNrvBefore sRestartObjNrvBefore;
extern RestartObjNrvAfter sRestartObjNrvAfter;
extern RestartObjNrvShakeEnd sRestartObjNrvShakeEnd;
extern RestartObjNrvShakeInterval sRestartObjNrvShakeInterval;
