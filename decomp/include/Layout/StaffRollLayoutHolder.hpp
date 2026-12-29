#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001BE170;
struct S_001BE170_;
struct S_001BE170_0;
struct S_00242AC0;
struct S_00252D2C;
struct S_C_003CFF7C_60_C;
struct S_C_003CFF7C_68_0;
struct S_C_003CFF7C_6C_0;
struct S_C_003CFF7C_70;
struct S_C_003CFF7C_70_0;
struct S_C_003CFF7C_74;
struct S_C_003CFF7C_74_0;
struct S_C_003CFF7C_80;
class StaffRollFin;
class StaffRollJob;
class StaffRollJobBuffer;
class StaffRollLayoutHolder;
class StaffRollLayoutHolderNrvDelay;
class StaffRollLayoutHolderNrvEnd;
class StaffRollLayoutHolderNrvScroll;
class StaffRollLayoutHolderNrvWait;
class StaffRollLineInfo;
class StaffRollLineInfoBuffer;
class StaffRollName;
class StaffRollNameBuffer;
class StaffRollNintendo;
class StaffRollShownLine;
class StaffRollShownLineBuffer;
namespace al { class ActorInitInfo; }
namespace al { class IUseNerve; }
namespace al { class LayoutActor; }
namespace al { class LayoutKeeper; }
namespace al { class MessageHolder; }
namespace al { class MessageProject; }
namespace al { class MessageSystem; }

// 0x4 bytes, as far as is known
struct S_C_003CFF7C_68_0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003CFF7C_6C_0
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
class StaffRollShownLineBuffer
{
public:
    StaffRollShownLine* mBuffer; // 0
    s32 mCapacity; // 4
    s32 mHead; // 8
    s32 mNum; // C
};

// 0x10 bytes, as far as is known
class StaffRollLineInfoBuffer
{
public:
    StaffRollLineInfo* mBuffer; // 0
    s32 mCapacity; // 4
    s32 mHead; // 8
    s32 mNum; // C
};

// 0x4 bytes, as far as is known
struct S_C_003CFF7C_80
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_001BE170_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_C_003CFF7C_70_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_C_003CFF7C_74_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// All the game's texts: one set for the system and one for the layouts.
// 0x2c bytes, as far as is known
class al::MessageSystem
{
public:
    MessageSystem(); // 001C71D4
    bool tryAddMessageHolder(sead::StrTreeMap* holders, const char* path, const char* archiveName, const char* pattern); // 0024D6F4
    al::MessageHolder* findSystemMessage(const char* messageName); // 00242AC0
    al::MessageHolder* findLayoutMessage(const char* layoutName); // 003314E4

    al::MessageProject* mProject; // 0
    sead::StrTreeMap mSystemMessages; // 4
    sead::StrTreeMap mLayoutMessages; // 18
};

// 0x10 bytes, as far as is known
class StaffRollJobBuffer
{
public:
    StaffRollJob** mBuffer; // 0
    s32 mCapacity; // 4
    s32 mHead; // 8
    s32 mNum; // C
};

// 0x10 bytes, as far as is known
class StaffRollNameBuffer
{
public:
    StaffRollName** mBuffer; // 0
    s32 mCapacity; // 4
    s32 mHead; // 8
    s32 mNum; // C
};

// 0x30 bytes, as far as is known
struct S_001BE170
{
    S_001BE170_0* unk0; // 0
    u8 unk4[0x14];
    al::LayoutKeeper* unk18; // 18
    u8 unk1C[0x10];
    u8 unk2C; // 2C
    u8 unk2D[0x3];
};

// 0x4 bytes, as far as is known
struct S_C_003CFF7C_60_C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003CFF7C_70
{
    S_C_003CFF7C_70_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003CFF7C_74
{
    S_C_003CFF7C_74_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00242AC0
{
    S_00242AC0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00252D2C
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

// 0x8 bytes, as far as is known
struct S_001BE170_
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// Scrolls the credits up the screen; only the lines in sight have a layout.
// 0x88 bytes
class StaffRollLayoutHolder : public al::MapObjActor
{
public:
    StaffRollLayoutHolder(const sead::SafeString& name); // 001A10CC
    virtual void init(const al::ActorInitInfo& info); // 001A098C v04
    virtual void appear(); // 001A0E14 v0C
    virtual s32 vf60() { return 0; } // never called: not in the game, v60
    void updateLinePositions(); // 001A08CC
    f32 calcLineY(s32 line); // 00252DF8
    al::LayoutActor* tryShowLine(s32 line); // 001A05C4
    void startFin(); // 001A0ECC

    StaffRollLineInfoBuffer* mLineInfos; // 60
    s32 mLineNum; // 64
    StaffRollJobBuffer* mJobs; // 68
    StaffRollNameBuffer* mNames; // 6C
    StaffRollFin* mFin; // 70
    StaffRollNintendo* unk74; // 74
    StaffRollShownLineBuffer* mShownLines; // 78
    s32 mJobNum; // 7C
    s32 mNameNum; // 80
    s32 mBlankNum; // 84
};

namespace rp { void setStaffRollJobText(al::LayoutActor* job, const char16* text); } // 0013E5F0
namespace rp { void setStaffRollNameText(al::LayoutActor* name, const char16* text); } // 0014400C
namespace al { void setLocalTrans(al::LayoutActor* actor, const sead::Vector2f& trans); } // 001BE170
namespace rp { s32 countTextLines(const char16* text); } // 001D25D8
namespace rp { void copyTextLine(const char16* outText, s32 size, const char16* text, s32 line); } // 00252D2C
namespace rp { const char16* getSystemMessageText(const char* messageName, const char* label); } // 00252DAC
namespace al { void setLocalTransAndCalcAnim(al::LayoutActor* actor, const sead::Vector2f& trans); } // 00264674
namespace al { s32 getNerveStep(al::IUseNerve* user); } // 0026A918

extern StaffRollLayoutHolderNrvDelay sStaffRollLayoutHolderNrvDelay;
extern StaffRollLayoutHolderNrvScroll sStaffRollLayoutHolderNrvScroll;
extern StaffRollLayoutHolderNrvWait sStaffRollLayoutHolderNrvWait;
extern StaffRollLayoutHolderNrvEnd sStaffRollLayoutHolderNrvEnd;
