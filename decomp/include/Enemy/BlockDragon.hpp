#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockDragonHead;
class BlockDragonTail;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }
namespace al { class LiveActorGroup; }
namespace al { class MtxConnector; }

// Moves a head, a tail and up to seven blocks between them along a rail; it goes down when all the blocks are broken.
// 0xc4 bytes
class BlockDragon : public al::MapObjActor
{
public:
    BlockDragon(const sead::SafeString& name); // 0019347C
    virtual void init(const al::ActorInitInfo& info); // 00192C78 v04
    virtual void initAfterPlacement(); // 00192A08 v08
    virtual void startClipped(); // 00192988 v28
    virtual void endClipped(); // 00192908 v2C
    void startDown(); // 00192C00
    void startDamage(); // 00192C20
    bool isAllBodyBroken(); // 00192AC4
    bool isDown(); // 002620A0
    void appearCoin(al::LiveActor* part); // 00261FF4
    void startDownAllParts(); // 00192B40
    void startMove(); // 001931AC

    al::MtxConnector* mMtxConnector; // 60
    al::LiveActorGroup* mBodyParts; // 64
    BlockDragonHead* mHead; // 68
    BlockDragonTail* mTail; // 6C
    s32 mBlockNum; // 70
    f32 mPartsInterval; // 74
    f32 mMoveSpeed; // 78
    al::LiveActor* mLeadingPart; // 7C
    u8 unk80[0x4];
    u8 unk84; // 84
    u8 unk85; // 85
    u8 unk86[0x2];
    s32 mBlockTypes[7]; // 88
    sead::Vector3f mInitTrans; // A4
    sead::Vector3f mClippingCenter; // B0
    f32 mShadowLength; // BC
    f32 mShadowSizePercent; // C0
};
