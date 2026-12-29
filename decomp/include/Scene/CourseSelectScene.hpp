#pragma once

#include "Library/Cfl/CflDataSource.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Scene/SceneTypes.hpp"
#include "Library/Sead/DirectProjection.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Stage/CourseType.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BottomScreenStereoCamera;
class CourseId;
class CourseSelectCursor;
class CourseSelectLayout;
class CourseSelectPlayer;
class CourseSelectScene;
class CourseSelectStateExit;
class CourseSelectStateStart;
class CourseSelectWorld;
class DualWipe;
class MysteryBoxData;
class MysteryBoxStreetPass;
class PauseMenuMap;
class ProductStageStartParam;
struct S_0017D760;
struct S_0017D760_;
struct S_00268FE0;
struct S_0026AE10_0;
struct S_0026AE10_0_0;
struct S_0026AE10_0_0_0;
struct S_0026AF2C_0;
struct S_0026AF2C_0_0;
struct S_0026AF2C_0_0_0;
struct S_0026AF98_0;
struct S_0026AF98_0_0;
struct S_0026AF98_0_0_0;
struct S_0026AF98_0_0_0_0;
struct S_0026AF98_0_0_0_0_0;
struct S_C_003CD21C_58;
struct S_C_003CD21C_58_2C;
struct S_C_003CD21C_5C;
class WipeHolder;
namespace al { class WipeSimple; }
namespace cfl { class CreateID; }
namespace cfl { class HiddenMiiData; }
namespace cfl { class StoreData; }
namespace cfl { class UnwrapWork; }
namespace cfl { class WrappedPack; }
namespace sead { class Camera; }
namespace sead { class DateSpan; }
namespace sead { class LookAtCamera; }
namespace sead { class PerspectiveProjection; }
namespace sead { class Projection; }
namespace sead { class StereoCamera; }

// 0x8 bytes, as far as is known
class sead::DateSpan
{
public:
    s64 mSpan; // 0
};

// 0x30 bytes, as far as is known
struct S_C_003CD21C_58
{
    u8 unk0[0x4];
    S_00268FE0* unk4; // 4
    sead::PerspectiveProjection* unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x14];
    S_C_003CD21C_58_2C* unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_0017D760_
{
    u8 unk0[0x4];
};

// Which course: its world and its place in the world, both counted from 0.
// 0x8 bytes, as far as is known
class CourseId
{
public:
    CourseId() {}
    CourseId(s32 serialIndex); // 0027BD88
    CourseType getCourseType(); // 002568C4
    bool isMysteryBox(); // 0027652C
    bool isStage(); // 0025BD00
    bool isDokan(); // 00257DF4
    bool isDokanClosed(); // 00260750
    bool isEmpty(); // 0025BB30
    bool isChampionship(); // 00274A88
    bool isKinopioHousePresent(); // 0026B024
    bool isKoopaCastle(); // 00253CC0
    bool isKoopaFortress(); // 00253CA8
    bool isKinopioHouse(); // 002654D8
    s32 calcSerialIndex(); // 002657BC
    bool isSpecialWorld(); // 0026AD38
    bool isWorldOpen(); // 00258264
    s32 getWorldNumber(); // 00216F14
    bool isKoopaBattleShip(); // 00256894
    bool isNormal(); // 002568AC
    bool isKinopioHouseAlbum(); // 0025B4C0
    bool isKoopaCourse(); // 002654F4
    s32 getCourseNumber(); // 00329508
    s32 getIconCharacter(); // 001A53B0
    static CourseId* fromStartParam(CourseId* courseId, ProductStageStartParam* startParam); // 00276544

    s32 mWorldIndex; // 0
    s32 mCourseIndex; // 4
};

// 0x4 bytes, as far as is known
struct S_0026AE10_0_0
{
    S_0026AE10_0_0_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0026AE10_0_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0026AF2C_0_0
{
    S_0026AF2C_0_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026AF98_0
{
    S_0026AF98_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026AF98_0_0
{
    S_0026AF98_0_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026AF98_0_0_0
{
    S_0026AF98_0_0_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026AF98_0_0_0_0
{
    S_0026AF98_0_0_0_0_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0026AF98_0_0_0_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// Sends and receives mystery boxes by StreetPass.
// 0xc bytes, as far as is known
class MysteryBoxStreetPass
{
public:
    MysteryBoxStreetPass(); // 00257EC8
    void receiveAll(); // 0016B03C
    bool receive(MysteryBoxData* box); // 0018A27C
    bool readMessage(MysteryBoxData* box); // 001B9BB0
    void send(s32 stageType); // 0018A240
    bool writeMessage(MysteryBoxData* box); // 001B9C3C

    u8* mBuffer; // 0
    cfl::WrappedPack* mWrappedPack; // 4
    cfl::UnwrapWork* mUnwrapWork; // 8
};

// 0x30 bytes, as far as is known
struct S_C_003CD21C_5C
{
    u8 unk0[0x2c];
    S_0017D760* unk2C; // 2C
};

// 0x1a8 bytes, as far as is known
struct S_C_003CD21C_58_2C
{
    u8 unk0[0xd4];
    sead::DirectProjection unkD4; // D4
};

// 0x210 bytes, as far as is known
struct S_0017D760
{
    u8 unk0[0x1a8];
    S_0017D760_ unk1A8; // 1A8
    u8 unk1AC[0x60];
    S_0017D760_ unk20C; // 20C
};

// 0x30 bytes, as far as is known
struct S_00268FE0
{
    u8 unk0[0x24];
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x8 bytes, as far as is known
struct S_0026AE10_0
{
    S_0026AE10_0_0* unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0026AF2C_0
{
    S_0026AF2C_0_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0026AF2C_0_0_0
{
    u8 unk0[0x4];
    S_0026AF2C_0_0_0* unk4; // 4
};

// 0x6c bytes
class CourseSelectScene : public al::Scene
{
public:
    CourseSelectScene(ProductStageStartParam* startParam, WipeHolder* wipeHolder); // 0017D8B8
    ~CourseSelectScene(); // 0017D928
    virtual void appear(); // 0017D390 v0C
    virtual void init(); // 0017CB14 v14
    virtual void drawMain(); // 0017D718 v20
    virtual void drawSub(); // 0017D6C4 v24
    virtual void drawBottom(); // 0013E22C v28
    void drawUpperLayout(sead::Camera* camera, sead::Projection* projection, bool isLeftEye); // 0017D760
    void exeWait(); // 0017D39C
    void updateActors(s32 isFollowPlayer); // 00258108
    void updateCourseStates(); // 0025801C
    void startDokanAppear(); // 0017C6D0
    void startStageClear(); // 0017C6F4
    void startChangePlayer(); // 0017C718
    void startKoopaRunaway(); // 0017C73C
    void startMysteryBoxMiss(); // 0017C760
    void startKinopioHouse(); // 0017C784
    void startMysteryBoxClear(); // 0017C7A8
    void startDokanOut(); // 0017C7CC
    void startOpening(); // 0017C988
    void startWorldChange(); // 0017C9AC
    void startSpecialDokanMessage(); // 0017C9D0
    bool isEndToTitle(); // 0032B310
    bool isPlayerStageIn(); // 0032B31C
    bool isWorldJump(); // 0032EAE8
    bool isChangePlayer(); // 0032EAFC
    bool isEnterDokan(); // 0032EB10
    bool isWorldChange(); // 0032EB60
    bool isNextWorldAfterKoopa(); // 0032EB74
    void requestPreLoadStage(); // 0017C9F4

    ProductStageStartParam* mStartParam; // 34
    WipeHolder* mWipeHolder; // 38
    CourseSelectCursor* mCursor; // 3C
    CourseSelectPlayer* mPlayer; // 40
    CourseSelectWorld* mWorld; // 44
    CourseSelectLayout* mLayout; // 48
    CourseSelectStateStart* mStateStart; // 4C
    CourseSelectStateExit* mStateExit; // 50
    PauseMenuMap* mPauseMenu; // 54
    BottomScreenStereoCamera* mMainCamera; // 58
    BottomScreenStereoCamera* mItemStockCamera; // 5C
    al::WipeSimple* mCinemaFrame; // 60
    DualWipe* mWipeFadeWhite; // 64
    MysteryBoxStreetPass* mMysteryBoxStreetPass; // 68
};

namespace cfl { s32 getUnwrapBufferSize(s32 packNum, s32 numPerPack); } // 0010CDA0
namespace cfl { void makeScaleMatrix(sead::Matrix34f* out, f32 x, f32 y, f32 z); } // 0010D008
namespace cfl { CflResult getStoreData(cfl::StoreData* data, CflDataSource source, s32 index); } // 0010D044
namespace cfl { CflResult initUnwrapWork(cfl::UnwrapWork* work, void* buffer, s32 ownIndex, s32 packNum, s32 numPerPack); } // 0010D188
namespace cfl { CflResult initWrappedPack(cfl::WrappedPack* pack, s32 num); } // 0010D21C
namespace cfl { bool findHiddenMii(u16* index, cfl::CreateID* id); } // 0010FBE0
const char**getCourseSelectAnimationNames(); // 0015277C
void initRandomSeed(); // 001DE864
s32 popStreetPassMessage(void* buffer, s32 size); // 001E8C2C
s32 getStreetPassMessageNum(); // 0023F944
namespace al { sead::Heap* getCourseSelectResourceHeap(); } // 00257F6C
void requestLoadStageArchive(const sead::SafeString& path, sead::Heap* heap); // 00257F80
namespace al { sead::Heap* getSceneResourceHeap(); } // 00257FDC
namespace al { void makeStageDataArchivePath(sead::BufferedSafeString* path, const char* stageName, s32 scenario, const char* dataName); } // 00257FF0
s32 decideMysteryBoxStageType(s32 worldIndex); // 0025B3E0
s32 getRandom(s32 max); // 0025B470
s32 getMiiPackSize(s32 num); // 0026394C
s32 getCurrentFileIndex(); // 0026398C
void setSceneCamera(sead::LookAtCamera* camera, sead::PerspectiveProjection* projection, sead::StereoCamera* stereoCamera); // 00268FE0
s32 modi(s32 a, s32 b); // 0026AFF8
s32 getMysteryBoxStageType(s32 worldIndex, s32 order); // 0026B008
bool isMiiCreateID(cfl::StoreData* mii, cfl::CreateID* id); // 00325F18
bool isEqualMii(cfl::StoreData* a, cfl::StoreData* b); // 00325F6C
void makeStoreData(cfl::StoreData* storeData, cfl::HiddenMiiData* mii); // 00325FEC
