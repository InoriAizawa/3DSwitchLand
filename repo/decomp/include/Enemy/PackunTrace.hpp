#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PackunTrace;
class PackunTraceNrvWait;
struct S_001676FC;
namespace al { class ActorInitInfo; }
namespace al { class CollisionParts; }
namespace al { class CollisionPartsFilterBase; }
namespace al { class LiveActor; }
namespace al { class MtxConnector; }
namespace al { class TriangleFilterBase; }

// 0x8 bytes, as far as is known
struct S_001676FC
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x70 bytes
class PackunTrace : public al::MapObjActor
{
public:
    PackunTrace(const sead::SafeString& name); // 00279244
    virtual void init(const al::ActorInitInfo& info); // 00180E40 v04
    virtual void initAfterPlacement(); // 00180D68 v08
    virtual void appear(); // 00180EEC v0C

    al::MtxConnector* mMtxConnector; // 60
    sead::Vector3f mInitTrans; // 64
};

namespace al { al::CollisionParts* getFirstCollisionPartsOnArrow(const sead::Vector3f& start, const sead::Vector3f& arrow, al::CollisionPartsFilterBase* partsFilter, al::TriangleFilterBase* triangleFilter); } // 001676FC
namespace al { bool tryGetArg0(bool* arg, const al::ActorInitInfo& info); } // 0027928C
namespace al { bool attachMtxConnectorToCollision(al::MtxConnector* connector, al::LiveActor* actor, const sead::Vector3f& start, const sead::Vector3f& arrow); } // 002792A0

extern PackunTraceNrvWait sPackunTraceNrvWait;
