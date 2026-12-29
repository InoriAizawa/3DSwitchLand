#pragma once

#include "Boss/PunpunStateBattleDamage.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CounterCollectCoinNrvWait;
class GameCountUpNrvAppear;
struct S_0012B870;
struct S_001B941C_8;
struct S_001CC8E4_C;
struct S_001CCF60_10;
struct S_001CCFB4_10;
struct S_001CCFB4_4;
struct S_001CCFB4_4_10;
struct S_001CCFB4_4_10_8;
struct S_001CCFB4_4_10_8_0;
struct S_001CD15C_10;
struct S_001CD15C_4;
struct S_001CD15C_4_10;
struct S_001CD15C_4_10_8;
struct S_001CD15C_4_10_8_0;
struct S_001CD1F0_10;
struct S_001CD244_10;
struct S_001CD244_8;
struct S_001D0A0C_18;
struct S_001D0B0C_18;
struct S_001DEC6C_C;
struct S_001DECAC_C;
struct S_001E1F64_2C;
struct S_001E35AC_28;
struct S_001E3BA8_10;
struct S_001E3BA8_C;
struct S_001E545C_10;
struct S_001E545C_C;
struct S_00242EF4_4;
struct S_0024EB24_;
struct S_00270BA4;
struct S_0027DEF4;
struct S_003362E8_4;
struct S_003362F4_4;
namespace al { class ActionEffectCtrl; }
namespace al { class ActionSeCtrl; }
namespace al { class ActionSeList; }
namespace al { class ActorSeInfo; }
namespace al { class AudioKeeper; }
namespace al { class ByamlIter; }
namespace al { class Effect; }
namespace al { class EffectKeeper; }
namespace al { class ExecuteDirector; }
namespace al { class ExecuteTableHolderDraw; }
namespace al { class ExecutorListLayoutDrawBase; }
namespace al { class ExecutorListLayoutUpdate; }
namespace al { class LayoutActor; }
namespace al { class LayoutAnimator; }
namespace al { class LayoutInitInfo; }
namespace al { class LayoutKeeper; }
namespace al { class LayoutPaneGroup; }
namespace al { class MessageHolder; }
namespace al { class Nerve; }
namespace al { class NerveKeeper; }
namespace al { class SoundActionInfo; }
namespace al { class SoundDataBaseHolder; }
namespace al { class SoundResourceLoader; }
namespace nw { namespace lyt { class Group; } }
namespace nw { namespace lyt { class Layout; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class TextBox; } }

// 0xc bytes, as far as is known
struct S_0012B870
{
    s32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001B941C_8
{
    al::Effect* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001CC8E4_C
{
    al::ExecuteTableHolderDraw* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001CCFB4_10
{
    al::LayoutAnimator* unk0; // 0
};

// 0x44 bytes, as far as is known
struct S_001CCFB4_4_10_8_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x14 bytes, as far as is known
struct S_001CCFB4_4
{
    u8 unk0[0x10];
    S_001CCFB4_4_10* unk10; // 10
};

// 0x3c bytes, as far as is known
struct S_001CD15C_4_10_8_0
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

// 0x4 bytes, as far as is known
struct S_001CD244_10
{
    al::LayoutAnimator* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001CD244_8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001DECAC_C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001DEC6C_C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E1F64_2C
{
    al::ExecutorListLayoutDrawBase* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E35AC_28
{
    al::ExecutorListLayoutUpdate* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E3BA8_C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E3BA8_10
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E545C_C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E545C_10
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00242EF4_4
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x1c bytes, as far as is known
class al::ActorSeInfo
{
public:
    ActorSeInfo(); // 002494F8

    sead::SafeString mUserName; // 0
    s32 mMaxSeNum; // 8
    sead::Vector3f* mTransPtr; // C
    sead::Matrix34f* mBaseMtx; // 10
    al::SoundDataBaseHolder* mDataBaseHolder; // 14
    al::SoundResourceLoader* mResourceLoader; // 18
};

// 0x8 bytes, as far as is known
struct S_0024EB24_
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0027DEF4
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x11 bytes, as far as is known
struct S_003362E8_4
{
    u8 unk0[0x10];
    s8 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_003362F4_4
{
    u8 unk0[0x8];
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001CCF60_10
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001CCFB4_4_10_8
{
    S_001CCFB4_4_10_8_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001CCFB4_4_10
{
    S_001CCFB4_4_10* unk0; // 0
    u8 unk4[0x4];
    S_001CCFB4_4_10_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001CD15C_10
{
    s32 unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_001CD15C_4
{
    u8 unk0[0x10];
    S_001CD15C_4_10* unk10; // 10
};

// 0xc bytes, as far as is known
struct S_001CD15C_4_10
{
    S_001CD15C_4_10* unk0; // 0
    u8 unk4[0x4];
    S_001CD15C_4_10_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001CD15C_4_10_8
{
    S_001CD15C_4_10_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001CD1F0_10
{
    s32 unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_001D0A0C_18
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x14 bytes, as far as is known
struct S_001D0B0C_18
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_00270BA4
{
    al::ActionSeList* unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

// 0x30 bytes
class al::LayoutActor : public al::IUseNerve, public al::IUseAudioKeeper, public al::IUseEffectKeeper
{
public:
    LayoutActor(const char* name); // 0027E640
    virtual al::NerveKeeper* getNerveKeeper(); // 0032FA70 v00
    virtual void appear(); // 0027E824 v04
    virtual void kill(); // 0027E854 v08
    virtual void movement(); // 001BE044 v0C
    virtual void calcAnim(); // 001BE020 v10
    virtual al::AudioKeeper* getAudioKeeper(); // v14
    virtual al::EffectKeeper* getEffectKeeper(); // 0032FA78 v18
    virtual void control(); // 001BE01C v1C
    virtual ~LayoutActor() {} // v20
    void initAudioKeeper(const al::ActorSeInfo& info); // 001BDF38
    void initEffectKeeper(al::EffectKeeper* effectKeeper); // 001BDF80
    void initLayoutKeeper(const char* archiveName, const al::ByamlIter& initInfo); // 001BDFB4
    void initLayoutKeeper(const char* archiveName, s32 textBufferSize); // 001BDFE8
    void initNerve(al::Nerve* nerve, s32 maxStateNum); // 0027E608

    sead::SafeString mName; // C
    al::NerveKeeper* mNerveKeeper; // 14
    al::LayoutKeeper* mLayoutKeeper; // 18
    al::EffectKeeper* mEffectKeeper; // 1C
    al::ActionEffectCtrl* mActionEffectCtrl; // 20
    al::AudioKeeper* mAudioKeeper; // 24
    al::ActionSeCtrl* mActionSeCtrl; // 28
    bool mIsAlive; // 2C
    u8 unk2D; // 2D
    u8 unk2E[0x2];
};

// A group of panes with animations of its own, several at once if it has more than one animator.
// 0x14 bytes, as far as is known
class al::LayoutPaneGroup
{
public:
    LayoutPaneGroup(al::LayoutKeeper* layoutKeeper, const char* groupName, s32 animNum); // 001CD244
    al::LayoutAnimator* startAnim(const char* animName, s32 index); // 001CD074
    al::LayoutAnimator* startFreezeAnim(const char* animName, s32 index, f32 frame); // 001CCFB4
    void updateAnim(); // 001CD1F0
    void calcAnim(); // 001CD15C
    void clearStarted(); // 001CCF60
    void hide(); // 001CD014
    void show(); // 001CD044

    al::LayoutKeeper* mLayoutKeeper; // 0
    nw::lyt::Group* mGroup; // 4
    sead::PtrArrayImpl mAnimators; // 8
};

// The sounds that belong to one animation.
// 0x10 bytes, as far as is known
class al::ActionSeList
{
public:
    ActionSeList(al::SoundActionInfo* actionInfo); // 001DEE40
    void update(al::AudioKeeper* audioKeeper, f32 frame, f32 frameRate); // 001DEDEC
    void start(al::AudioKeeper* audioKeeper); // 001DEC6C
    void stopHoldSes(al::AudioKeeper* audioKeeper); // 001DECAC
    void stopHoldSesExcept(al::AudioKeeper* audioKeeper, al::ActionSeList* nextList); // 001DED10
    const char* getActionName(); // 00335358

    u8 unk0[0x4];
    sead::PtrArrayImpl mSes; // 4
};

namespace al { void copyString(const char* dst, const char* src, u32 size); } // 0010C8B8
s32 getPlayerIconChar(); // 001A5344
namespace al { sead::Matrix34f* getPaneMtx(al::LayoutActor* actor, const sead::SafeString& paneName); } // 001BCF6C
namespace al { void createPaneGroup(al::LayoutActor* actor, const char* groupName, s32 animNum); } // 001C7F24
namespace al { void initTextBox(nw::lyt::TextBox* textBox, al::MessageHolder* message, const char* label, s32 bufferSize); } // 00243008
namespace al { void registerLayoutExecutor(al::LayoutActor* actor, al::ExecuteDirector* director, const char* updateName, const char* drawName); } // 0024AFA8
namespace al { void showPaneRecursive(nw::lyt::Pane* pane); } // 0024EAE4
namespace al { al::LayoutAnimator* getMainAnimator(al::LayoutActor* actor); } // 0024EB68
namespace al { void hidePaneRecursive(nw::lyt::Pane* pane); } // 0024ED88
namespace al { nw::lyt::Layout* getLayout(al::LayoutActor* actor); } // 0024EDC4
namespace al { bool isInStack(void* address); } // 0024F718
namespace al { nw::lyt::Pane* getPane(al::LayoutActor* actor, const sead::SafeString& paneName); } // 00253BDC
namespace al { void setLayoutTrans(al::LayoutActor* actor, const sead::Vector3f& trans); } // 0025F7BC
namespace al { void setRootPaneTrans(al::LayoutActor* actor, const sead::Vector3f& trans); } // 0025F7C0
void setTimeText(al::LayoutActor* actor, const char* paneName, s32 time); // 0026097C
namespace al { void startFreezePaneGroupAnim(al::LayoutActor* actor, const char* groupName, const char* animName, s32 index, f32 frame); } // 0026545C
void setPlayerLeftText(al::LayoutActor* actor, const char* paneName, s32 playerLeft, s32 playerIcon); // 0026C3CC
s32 getTimeLeftToShow(); // 00270C9C
namespace al { void startLayoutAnim(al::LayoutActor* actor, const sead::SafeString& animName); } // 00270CC4
void setCoinNumText(al::LayoutActor* actor, const char* paneName, s32 coinNum); // 00270DA8
namespace al { void hidePane(al::LayoutActor* actor, const char* paneName); } // 00273450
namespace al { void setPaneString(al::LayoutActor* actor, const sead::SafeString& paneName, const char16* string, s32 start); } // 0027BF2C
namespace al { void initLayoutAudioKeeper(al::LayoutActor* actor, const sead::SafeString& name, s32 maxSound); } // 0027DEF4
namespace al { void initLayoutActor(al::LayoutActor* actor, const al::LayoutInitInfo& info, const char* archiveName, const char* suffix); } // 0027E320
namespace al { void startPaneGroupAnim(al::LayoutActor* actor, const char* groupName, const char* animName, s32 index); } // 0027E6C0
namespace al { nw::lyt::Pane* getNextPane(nw::lyt::Pane* pane); } // 002B4F5C
void setCollectCoinNumText(al::LayoutActor* actor, const char* paneName, s32 coinNum); // 002D0F4C
s32 func_003314B4(); // 003314B4

extern s32 cSeHoldForever;
extern GameCountUpNrvAppear sGameCountUpNrvAppear;
extern CounterCollectCoinNrvWait sCounterCollectCoinNrvWait;
