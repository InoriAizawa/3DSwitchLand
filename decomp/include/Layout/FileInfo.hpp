#pragma once

#include "Layout/FileInfoSelect.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class ButtonBase;
class ButtonGroup;
class ButtonIdSet;
class CourseList;
class FileInfo;
class FileInfoNrvAppear;
class FileInfoNrvDecideMii;
class FileInfoNrvEnd;
class FileInfoNrvResetButton;
class FileInfoNrvWait;
class FileSelectMenu;
class GameDataCourse;
class GameDataFile;
class KinopioHousePresentData;
class MysteryBoxData;
class NamedFlags;
struct S_0026C02C_10;
struct S_0026C02C_10_0;
struct S_002CDB38;
struct S_002DA4A0;
struct S_002DA4A0_;
struct S_002DA4A0__;
struct S_002DA4A0___;
struct S_002DA4A0____;
struct S_002DA4A0_____;
namespace al { class LayoutInitInfo; }
namespace cfl { class StoreData; }
namespace nn { namespace fnd { class DateTime; } }
namespace sead { class CalendarTime; }
namespace sead { class DateSpan; }
namespace sead { class DateTime; }
namespace sead { class Stream; }

// A date and time as seconds since the beginning of 1970.
// 0x8 bytes, as far as is known
class sead::DateTime
{
public:
    s32 setNow(); // 002912F4
    void setDateTime(nn::fnd::DateTime* dateTime); // 002F25E4
    static void diff(sead::DateSpan* span, sead::DateTime* time, s32 otherLow, s32 otherHigh); // 0026395C
    void getCalendarTime(sead::CalendarTime* calendarTime); // 0036EDC8
    void setUnixTime(const s32& year, const s32& month, const s32& day, const s32& hour, const s32& minute, const s32& second); // 0028CE10

    u64 mUnixTime; // 0
};

// 0x60 bytes, as far as is known
class GameDataFile
{
public:
    GameDataFile(); // 00139278
    void init(CourseList* courseList); // 001390E8
    void clear(); // 0026B254
    bool isFlagOn(const char* name); // 0025BA90
    MysteryBoxData* getMysteryBox(s32 courseIndex); // 0025B934
    KinopioHousePresentData* getKinopioHousePresent(s32 courseIndex); // 0025B96C
    bool isEmpty(); // 00264D18
    s32 calcStarNum(); // 0027BB08
    bool isAssistBlockUnused(); // 0027BAC8
    s32 getBestTime(s32 courseIndex); // 0025BADC
    bool isOpenableByCollectCoin(s32 courseIndex); // 0025B71C
    s32 getMetMiiIndex(); // 0025B1A0
    void addMetMiiIndex(); // 00138F34
    s32 decideMysteryBoxStageType(s32 worldIndex); // 0025B3FC
    bool isCourseFlagOn(s32 courseIndex, const char* name); // 0025BB14
    bool isLuigi(); // 00326E48
    bool findWorldAndCourse(s32* world, s32* course); // 0026AE04
    s32 calcTotalMissNum(); // 00326F80
    void setMysteryBoxOrder(s32 order); // 00139040
    void setPhoto(s32 photoIndex); // 00138CC8
    bool updateBestTime(s32 courseIndex, s32 time); // 00138CDC
    void setCollectCoinGot(s32 courseIndex, s32 coinIndex); // 0025B2A0
    void setPowerUp(s32 powerUp); // 0025B390
    void openCourse(s32 courseIndex); // 0025BA34
    void addTotalCoin(); // 00138D34
    void resetPlayerLeft(); // 00138D94
    void refillKinopioHousePresents(); // 00138E00
    void clearKinopioHousePresentMiis(); // 00139064
    void nextKinopioGameOver(); // 00138F0C
    void addMysteryBoxCollectCoin(s32 stageType, s32 coinIndex, bool isCountAgain); // 00138F60
    bool isClearMario(s32 courseIndex); // 0025B9A4
    bool isClearLuigi(s32 courseIndex); // 0025B9EC
    bool isCourseCleared(s32 courseIndex); // 0025B8F4
    void setMii(cfl::StoreData* mii); // 0026B4B8
    void onFlag(const char* name); // 0025BA6C
    void write(sead::Stream* stream); // 00251668
    void read(sead::Stream* stream); // 00264204
    s32 calcLuigiAppearCourseIndex(); // 003273AC
    bool isGetAllCollectCoin(s32 courseIndex); // 00327104
    s32 getMissNum(s32 serialIndex); // 0025B500
    s32 getMissNum(s32 serialIndex, s32 checkpointIndex); // 0025B568
    s32 getLastCourseIndex(); // 0025B5B8
    s32 getGoalHeightRate(s32 courseIndex); // 0025B6CC
    s32 calcSerialIndex(s32 worldIndex, s32 courseIndex); // 0032707C
    void setCoinNum(s32 coinNum); // 0025B5D4
    s32 getPowerUp(); // 0025B7C4
    void resetPowerUp(); // 0025B5C8
    void onCourseFlag(s32 courseIndex, const char* name); // 0025B824
    void setCourseCleared(s32 courseIndex); // 0025B894
    bool isCourseNew(s32 courseIndex); // 00326E90
    bool isGetCollectCoin(s32 courseIndex, s32 coinIndex); // 00326ED4
    bool isGetAllCollectCoinInWorld(s32 worldIndex); // 00327234
    s32 calcLastCastleIndex(); // 003273BC

    CourseList* mCourseList; // 0
    s8 mCoinNum; // 4
    s8 unk5; // 5
    u8 mPowerUp; // 6
    u8 mCourseIndex; // 7
    s8 mStockItem; // 8
    u8 unk9[0x3];
    s32 mTotalCoinNum; // C
    bool mIsLuigi; // 10
    s8 mMysteryBoxOrder; // 11
    s8 mPlayedMysteryBoxStageType; // 12
    u8 unk13[0x1];
    s32 mMysteryBoxCoinFlags; // 14
    u16 mMysteryBoxLongCoinFlags; // 18
    u16 mPhotoFlags; // 1A
    NamedFlags* mFlags; // 1C
    cfl::StoreData* mMii; // 20
    u8 unk24[4]; // 24
    sead::DateTime mSaveTime; // 28
    s32 mCourseNum; // 30
    GameDataCourse* mCourses; // 34
    u8 mKinopioGameOverIndex; // 38
    u8 unk39[0x1];
    u16 mMysteryBoxLongCoinFlags2; // 3A
    u8 mReserved; // 3C
    u8 unk3D[0x1];
    s16 mPlayerLeft; // 3E
    s16 mCollectCoinNum; // 40
    u8 unk42[0x2];
    s32 mReserved2[6]; // 44
    s32 mMetMiiIndex; // 5C
};

// 0x4 bytes, as far as is known
struct S_0026C02C_10_0
{
    ButtonBase* unk0; // 0
};

// 0x38 bytes, as far as is known
struct S_002CDB38
{
    u8 unk0[0x8];
    al::LayoutActor unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_002DA4A0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002DA4A0_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002DA4A0__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002DA4A0___
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002DA4A0____
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002DA4A0_____
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026C02C_10
{
    S_0026C02C_10_0* unk0; // 0
};

// The button's own number and the ones that the pad's four directions go to; -1 where there is none.
// 0x14 bytes, as far as is known
class ButtonIdSet
{
public:
    ButtonIdSet(const ButtonIdSet& other); // 0015F5A4
    void set(s32 id, s32 up, s32 down, s32 left, s32 right); // 0026C09C

    s32 mId; // 0
    s32 mUpId; // 4
    s32 mDownId; // 8
    s32 mLeftId; // C
    s32 mRightId; // 10
};

// What the file selection shows about the chosen save file, with the buttons that copy it, change its Mii or erase it.
// 0x4c bytes
class FileInfo : public al::LayoutActor
{
public:
    FileInfo(const al::LayoutInitInfo& info, FileSelectMenu* menu); // 001376CC
    virtual void appear(); // 0013762C v04
    virtual void kill(); // 00137610 v08
    void updateStarEffect(bool isOn); // 001370B4
    void updateText(); // 001371A0
    void clearSelect(); // 001375E0
    void setButtonActive(bool isActive); // 001375EC
    void end(); // 00137604
    bool isSelectMii(); // 00326D9C

    FileSelectMenu* mFileSelectMenu; // 30
    ButtonGroup* mButtonGroup; // 34
    s32 mFileIndex; // 38
    s32 mStarNum; // 3C
    bool mIsStarEffectOn; // 40
    u8 unk41[0x3];
    GameDataFile* mFile; // 44
    FileInfoSelect mSelect; // 48
    u8 unk49[0x3];
};

namespace rp { void addButton(ButtonGroup* buttonGroup, al::LayoutActor* actor, const char* paneName, const char* name, ButtonIdSet* idSet, const char* seName); } // 0026C02C
namespace rp { s32 getPlayerLeftNum(GameDataFile* file); } // 0026C1BC
namespace rp { s32 getCollectCoinNum(GameDataFile* file); } // 0026C260
namespace rp { void makeDateTimeText(const char16* buffer, s32 bufferSize, const sead::DateTime& dateTime); } // 002CDA88
namespace rp { void setPaneStringStar(al::LayoutActor* actor, const char* paneName, s32 starNum, bool isEmitEffect); } // 002CDB38
namespace rp { void setPaneStringDateTime(al::LayoutActor* actor, const char* paneName, const sead::DateTime& dateTime); } // 002CDCF0

extern s32 sDefaultHour;
extern s32 sDefaultMinute;
extern s32 sDefaultSecond;
extern FileInfoNrvAppear sFileInfoNrvAppear;
extern FileInfoNrvWait sFileInfoNrvWait;
extern FileInfoNrvEnd sFileInfoNrvEnd;
extern FileInfoNrvDecideMii sFileInfoNrvDecideMii;
extern FileInfoNrvResetButton sFileInfoNrvResetButton;
