#pragma once

#include "Item/ItemType.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GuideMiiPresent;
class PresentBox;
class PresentBoxNrvWait;
struct S_0015DAEC;
struct S_0015DAEC_;
struct S_C_003C4FD0_64;
struct S_C_003C4FD0_6C;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003C4FD0_64
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003C4FD0_6C
{
    u8 unk0[0x4];
};

// 0x4c bytes, as far as is known
struct S_0015DAEC_
{
    u8 unk0[0x40];
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
};

// 0xc bytes, as far as is known
struct S_0015DAEC
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// The present in a Toad House; which color it has and what is in it depends on how often the player met the Mii that is waiting there.
// 0x70 bytes
class PresentBox : public al::MapObjActor
{
public:
    PresentBox(const sead::SafeString& a1); // 0012179C
    virtual void init(const al::ActorInitInfo& info); // 00121704 v04
    virtual void startClipped(); // 001216D8 v28
    virtual void endClipped(); // 00121304 v2C
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00121330 v34
    void initItems(const al::ActorInitInfo& info); // 0012140C
    void appearItems(); // 001211EC

    GuideMiiPresent* mMiiIcon; // 60
    ItemType* mItemTypes; // 64
    s32 mItemNum; // 68
    s32 mBoxRank; // 6C
};

namespace rp { void addPresentBoxOpenNum(); } // 0014C240
namespace rp { s32 getPresentBoxItemListIndex(s32 listNum); } // 0016AEF4
namespace rp { void takeKinopioHousePresent(); } // 0016BC0C
namespace rp { ItemType findItemTypeByObjectName(const al::ActorInitInfo& info, const char* prefix); } // 002CC7AC
namespace rp { void appearItem(ItemType itemType, al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 002CFD60

extern PresentBoxNrvWait sPresentBoxNrvWait;
