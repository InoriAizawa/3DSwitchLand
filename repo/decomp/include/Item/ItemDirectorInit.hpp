#pragma once

#include "Library/Scene/ISceneObjTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AssistItem;
class AssistItemPool;
class BoomerangFlower;
class BoomerangFlowerPool;
class CoinCharger;
class CoinCollect;
class CoinCollectPool;
class CoinPopUp;
class CoinPopUpPool;
class CountUpCoin;
class CountUpCoinPool;
class CountUpTimerPool;
class FireFlower;
class FireFlowerPool;
class ItemCountUpTimer;
class ItemDirector;
class ItemPoolEntry;
class KickKoura;
class KickKouraPool;
class KinokoOneUp;
class KinokoOneUpFast;
class KinokoPoison;
class KinokoPoisonFast;
class KinokoSuper;
class KinokoSuperFast;
class KinokoSuperFastPool;
class KinokoSuperPool;
class OneUpFastPool;
class OneUpPool;
class PatapataWing;
class PatapataWingPool;
class PoisonFastPool;
class PoisonPool;
struct S_0027A7BC_;
class SuperLeaf;
class SuperLeafPool;
class SuperLeafSpecial;
class SuperLeafSpecialPool;
class SuperStar;
class SuperStarPool;
namespace al { class ActorInitInfo; }
namespace al { class LayoutInitInfo; }
namespace al { class LiveActor; }
namespace sead { class FreeList; }

// 0x4 bytes, as far as is known
struct S_0027A7BC_
{
    s32 unk0; // 0
};

// 0xa7c bytes, as far as is known
class CoinPopUpPool
{
public:
    s32 mItemNum; // 0
    s32 mMaxItemNum; // 4
    CoinPopUp** mItems; // 8
    u8 unkC[0x50];
    s32 mEntryNum; // 5C
    s32 mMaxEntryNum; // 60
    ItemPoolEntry** mEntries; // 64
    ItemPoolEntry* mFreeEntry; // 68
    u8 unk6C[0x4];
    S_0027A7BC_ unk70; // 70
    u8 unk74[0x9fc];
    sead::SafeString mItemName; // A70
    s32 mNextItemIndex; // A78
};

// 0xa50 bytes, as far as is known
class CountUpCoinPool
{
public:
    s32 mItemNum; // 0
    s32 mMaxItemNum; // 4
    CountUpCoin** mItems; // 8
    u8 unkC[0x24];
    s32 mEntryNum; // 30
    s32 mMaxEntryNum; // 34
    ItemPoolEntry** mEntries; // 38
    ItemPoolEntry* mFreeEntry; // 3C
    u8 unk40[0x4];
    S_0027A7BC_ unk44; // 44
    u8 unk48[0x9fc];
    sead::SafeString mItemName; // A44
    s32 mNextItemIndex; // A4C
};

// 0xa3c bytes, as far as is known
class FireFlowerPool
{
public:
    s32 mItemNum; // 0
    s32 mMaxItemNum; // 4
    FireFlower** mItems; // 8
    u8 unkC[0x10];
    s32 mEntryNum; // 1C
    s32 mMaxEntryNum; // 20
    ItemPoolEntry** mEntries; // 24
    ItemPoolEntry* mFreeEntry; // 28
    u8 unk2C[0x4];
    S_0027A7BC_ unk30; // 30
    u8 unk34[0x9fc];
    sead::SafeString mItemName; // A30
    s32 mNextItemIndex; // A38
};

// 0xa54 bytes, as far as is known
class OneUpPool
{
public:
    s32 mItemNum; // 0
    s32 mMaxItemNum; // 4
    KinokoOneUp** mItems; // 8
    u8 unkC[0x28];
    s32 mEntryNum; // 34
    s32 mMaxEntryNum; // 38
    ItemPoolEntry** mEntries; // 3C
    ItemPoolEntry* mFreeEntry; // 40
    u8 unk44[0x4];
    S_0027A7BC_ unk48; // 48
    u8 unk4C[0x9fc];
    sead::SafeString mItemName; // A48
    s32 mNextItemIndex; // A50
};

// 0xa34 bytes, as far as is known
class OneUpFastPool
{
public:
    s32 mItemNum; // 0
    s32 mMaxItemNum; // 4
    KinokoOneUpFast** mItems; // 8
    u8 unkC[0x8];
    s32 mEntryNum; // 14
    s32 mMaxEntryNum; // 18
    ItemPoolEntry** mEntries; // 1C
    ItemPoolEntry* mFreeEntry; // 20
    u8 unk24[0x4];
    S_0027A7BC_ unk28; // 28
    u8 unk2C[0x9fc];
    sead::SafeString mItemName; // A28
    s32 mNextItemIndex; // A30
};

// 0x8 bytes, as far as is known
class sead::FreeList
{
public:
    void setWork(void* work, s32 elemSize, s32 num); // 0027A7BC

    void* mFree; // 0
    void* mWork; // 4
};

// Holds a pool of every kind of item; actors register for the items they may let out and take them from here.
// 0x5c bytes
class ItemDirector : public al::ISceneObj
{
public:
    ItemDirector(bool isLeafSpecial, bool isOneUpDouble, s32 createNum); // 00275820
    void registerAssistItem(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info); // 0011C108
    void registerPatapataWing(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info); // 0011C544
    void registerOneUpFast(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info); // 0011C74C
    void registerKinokoSuperFast(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info); // 0011C860
    void registerBoomerangFlower(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info); // 00225D0C
    void registerKinokoSuper(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info); // 00226CBC
    void registerFireFlower(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info); // 00227380
    void registerSuperLeaf(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info); // 002279C8
    void registerSuperLeafSpecial(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info); // 00227AD0
    void registerOneUp(al::LiveActor* actor, const char* actorName, s32 num, const al::ActorInitInfo& info); // 00226DC4
    void registerCountUpCoin(al::LiveActor* actor, const char* actorName, s32 num, const al::ActorInitInfo& info); // 00226EEC
    void registerPopCoin(al::LiveActor* actor, const char* actorName, s32 num, const al::ActorInitInfo& info); // 00227BD8
    ItemCountUpTimer* getCountUpTimer(al::LiveActor* actor); // 0011C658
    KinokoSuper* getKinokoSuper(al::LiveActor* actor); // 00227488
    KinokoOneUp* getOneUp(al::LiveActor* actor); // 00227580
    CountUpCoin* getCountUpCoin(al::LiveActor* actor); // 002276D0
    CoinPopUp* getPopCoin(al::LiveActor* actor); // 00228044
    bool isRemainCountUpCoin(al::LiveActor* actor); // 00227148
    bool isRemainPopCoin(al::LiveActor* actor); // 0022813C
    void update(); // 002775A8
    CoinCollect* getCoinCollect(al::LiveActor* actor); // 0011BA14
    FireFlower* getFireFlower(al::LiveActor* actor); // 0022671C
    BoomerangFlower* getBoomerangFlower(al::LiveActor* actor); // 00226434
    void initCoinCharger(const al::LayoutInitInfo& info); // 002757F8
    KickKoura* getKickKoura(al::LiveActor* actor); // 00225E68
    AssistItem* getAssistItem(al::LiveActor* actor); // 00225F60
    PatapataWing* getPatapataWing(al::LiveActor* actor); // 00226058
    KinokoPoisonFast* getPoisonFast(al::LiveActor* actor); // 00226150
    KinokoPoison* getPoison(al::LiveActor* actor); // 00226244
    SuperStar* getSuperStar(al::LiveActor* actor); // 0022633C
    SuperLeafSpecial* getSuperLeafSpecial(al::LiveActor* actor); // 00226624
    KinokoSuperFast* getKinokoSuperFast(al::LiveActor* actor); // 00226814
    KinokoOneUpFast* getOneUpFast(al::LiveActor* actor); // 00226908
    SuperLeaf* getSuperLeaf(al::LiveActor* actor); // 0022652C
    void registerSuperStar(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info); // 0011C000
    void registerPoison(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info); // 0011C418

    CoinPopUpPool* mPopCoinPool; // 4
    CountUpCoinPool* mCountUpCoinPool; // 8
    FireFlowerPool* mFireFlowerPool; // C
    OneUpPool* mOneUpPool; // 10
    OneUpFastPool* mOneUpFastPool; // 14
    PoisonPool* mPoisonPool; // 18
    PoisonFastPool* mPoisonFastPool; // 1C
    KinokoSuperPool* mKinokoSuperPool; // 20
    KinokoSuperFastPool* mKinokoSuperFastPool; // 24
    BoomerangFlowerPool* mBoomerangFlowerPool; // 28
    PatapataWingPool* mPatapataWingPool; // 2C
    AssistItemPool* mAssistItemPool; // 30
    SuperLeafPool* mSuperLeafPool; // 34
    SuperLeafSpecialPool* mSuperLeafSpecialPool; // 38
    SuperStarPool* mSuperStarPool; // 3C
    CountUpTimerPool* mCountUpTimerPool; // 40
    CoinCollectPool* mCoinCollectPool; // 44
    KickKouraPool* mKickKouraPool; // 48
    CoinCharger* mCoinCharger; // 4C
    bool mIsValidPopCoin; // 50
    bool mIsLeafSpecial; // 51
    bool mIsOneUpDouble; // 52
    u8 unk53[0x1];
    s32 mCreateNum; // 54
    s32 mOneUpCreateNum; // 58
};
