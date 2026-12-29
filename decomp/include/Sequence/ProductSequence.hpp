#pragma once

#include "Library/Sequence/SequenceTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class ProductSequence;
class ProductSequenceNrvCourseSelect;
class ProductSequenceNrvEnding;
class ProductSequenceNrvKinopioHouse;
class ProductSequenceNrvLoadPlayer;
class ProductSequenceNrvMysteryBox;
class ProductSequenceNrvOpening;
class ProductSequenceNrvSave;
class ProductSequenceNrvSoftReset;
class ProductSequenceNrvStage;
class ProductSequenceNrvTitle;
class ProductStageStartParam;
class ProductStateCourseSelect;
class ProductStateEnding;
class ProductStateKinopioGameOver;
class ProductStateKinopioHouse;
class ProductStateMysteryBox;
class ProductStateOpening;
class ProductStateStage;
class ProductStateTitle;
struct S_00216A0C_0;
struct S_ProductSequence_18C;
struct S_ProductSequence_190;
class WipeHolder;
namespace al { class AsyncFunctorThread; }
namespace al { class AudioKeeper; }
namespace al { class LayoutInitInfo; }
namespace al { class LayoutKit; }
namespace al { class Nerve; }
namespace al { class ScreenCaptureBuffer; }
namespace al { class ScreenCaptureExecutor; }
namespace sead { class DirectTextureCtr; }
namespace sead { class FrameBufferCtr; }
namespace sead { class Viewport; }

// 0x4 bytes, as far as is known
struct S_ProductSequence_18C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ProductSequence_190
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
class al::ScreenCaptureBuffer
{
public:
    void* mBuffer; // 0
    s32 mWidth; // 4
    s32 mHeight; // 8
};

// 0x10 bytes, as far as is known
struct S_00216A0C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// The course of the whole game: each nerve runs one state (title, opening, course select, stage...), and L+R+Start starts it over.
// 0x194 bytes
class ProductSequence : public al::Sequence
{
public:
    ProductSequence(const char* name); // 00163B80
    virtual void init(); // 00163318 v0C
    virtual void update(); // 00163808 v10
    virtual void unk1(); // 00162E24 v14
    virtual void unk2(); // 00163B78 v18
    virtual void unk3(); // 0016390C v1C
    virtual bool isDisposable(); // 00328EAC v20
    virtual s32 unk4(); // 00328F00 v24
    virtual bool isEnableApplet(); // 00328F20 v2C
    void drawTop(bool isMain); // 00162E2C
    bool isEnableSoftReset(); // 00328F48
    void loadPlayerCharacter(); // 00163288
    void clearCurrentScene(); // 0025DE2C
    void exeMysteryBox(); // 00162F0C
    void exeSoftReset(); // 0016304C
    void exeStage(); // 001639F4

    ProductStageStartParam* mStartParam; // 148
    s32 unk14C; // 14C
    al::LayoutKit* mLayoutKit; // 150
    WipeHolder* mWipeHolder; // 154
    al::ScreenCaptureExecutor* mScreenCaptureExecutor; // 158
    al::Nerve* mNextNerve; // 15C
    ProductStateTitle* mStateTitle; // 160
    ProductStateOpening* mStateOpening; // 164
    ProductStateCourseSelect* mStateCourseSelect; // 168
    ProductStateStage* mStateStage; // 16C
    ProductStateKinopioHouse* mStateKinopioHouse; // 170
    ProductStateMysteryBox* mStateMysteryBox; // 174
    ProductStateEnding* mStateEnding; // 178
    ProductStateKinopioGameOver* mStateGameOverRoom; // 17C
    al::AsyncFunctorThread* mPlayerLoadThread; // 180
    al::AsyncFunctorThread* mSecondResourceThread; // 184
    al::AudioKeeper* mAudioKeeper; // 188
    s32 mSoftResetCounter; // 18C
    s32 mIdleCounter; // 190
};

namespace rp { void createSaveDataAccessSequence(const al::LayoutInitInfo& info); } // 0014C518
namespace rp { void fadeOutSoundForSoftReset(); } // 001A6FCC
namespace rp { void setPlayerSound_001A7008(bool isLuigi); } // 001A7008
namespace al { s32 getPadIdleFrame(s32 port); } // 001CD644
namespace rp { bool isPadHoldSoftReset(s32 port); } // 001DB5CC
namespace al { s32 isCreatedSceneResourceHeap(); } // 001E5764
namespace al { void drawCapturedTexture(sead::Viewport* viewport, sead::DirectTextureCtr* texture, const sead::Vector3f& center, f32 width, f32 height, f32 u, f32 v, f32 uSize, f32 vSize); } // 00216A0C
void nngxAddBlockImageCopyCommand(u32 srcAddr, s32 srcWidth, s32 srcInterval, u32 dstAddr, s32 dstWidth, s32 dstInterval, s32 totalSize); // 00249944
namespace al { sead::Viewport* getLowerViewport(); } // 0025DCB0
namespace al { sead::FrameBufferCtr* getUpperFrameBuffer(); } // 00326784
namespace al { sead::FrameBufferCtr* getLowerFrameBuffer(); } // 003267A8
namespace rp { bool isActiveSaveDataAccess(); } // 0032E0FC
namespace al { bool isDoneSaveData(); } // 00333D04

extern ProductSequenceNrvTitle sProductSequenceNrvTitle;
extern ProductSequenceNrvOpening sProductSequenceNrvOpening;
extern ProductSequenceNrvCourseSelect sProductSequenceNrvCourseSelect;
extern ProductSequenceNrvStage sProductSequenceNrvStage;
extern ProductSequenceNrvKinopioHouse sProductSequenceNrvKinopioHouse;
extern ProductSequenceNrvMysteryBox sProductSequenceNrvMysteryBox;
extern ProductSequenceNrvEnding sProductSequenceNrvEnding;
extern ProductSequenceNrvSave sProductSequenceNrvSave;
extern ProductSequenceNrvLoadPlayer sProductSequenceNrvLoadPlayer;
extern ProductSequenceNrvSoftReset sProductSequenceNrvSoftReset;
extern s32 sProductSequenceThreadPriorities[7];
