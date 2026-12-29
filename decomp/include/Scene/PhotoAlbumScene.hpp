#pragma once

#include "Library/Scene/SceneTypes.hpp"
#include "System/PhotoWriteState.hpp"
#include "Types.hpp"

class PhotoAlbumMenu;
class PhotoAlbumMenuNrvSelect;
class PhotoAlbumScene;
class PhotoAlbumSceneNrvAppear;
class PhotoAlbumSceneNrvEnd;
class PhotoAlbumSceneNrvSave;
class PhotoAlbumSceneNrvSaveEnd;
class PhotoAlbumSceneNrvSaveFail;
class PhotoAlbumSceneNrvSelect;
class PhotoLayout;
class PhotoLayoutNrvSave;
struct S_0011B750_24;
struct S_C_003CAF98_34;
struct S_C_003CAF98_34_0;
struct S_C_003CAF98_38;
struct S_C_003CAF98_38_0;
struct S_C_003CAF98_38_0_0;
class WindowConfirmSingle;
namespace al { class EffectSystem; }
namespace al { class IUseAudioKeeper; }
namespace al { class LayoutActor; }
namespace al { class LayoutInitInfo; }
namespace al { class SimpleLayoutAppearWaitEnd; }
namespace al { class WipeSimple; }

// 0x4 bytes, as far as is known
struct S_C_003CAF98_34
{
    S_C_003CAF98_34_0* unk0; // 0
};

// 0x2c bytes, as far as is known
struct S_C_003CAF98_34_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_C_003CAF98_38
{
    S_C_003CAF98_38_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0011B750_24
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003CAF98_38_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x48 bytes, as far as is known
struct S_C_003CAF98_38_0
{
    S_C_003CAF98_38_0_0* unk0; // 0
    u8 unk4[0x40];
    u8 unk44; // 44
    u8 unk45[0x3];
};

// Shows the photos that the player has opened, twelve at most, and saves them to the SD card.
// 0x54 bytes
class PhotoAlbumScene : public al::Scene
{
public:
    PhotoAlbumScene(); // 001605E8
    ~PhotoAlbumScene(); // 0016063C
    virtual void appear(); // 0016048C v0C
    virtual void init(); // 00160164 v14
    virtual void control(); // 001604AC v1C
    virtual void drawMain(); // 00160508 v20
    virtual void drawSub(); // 00160580 v24
    virtual void drawBottom(); // 001604B4 v28

    PhotoAlbumMenu* mMenu; // 34
    PhotoLayout** mPhotoLayouts; // 38
    al::WipeSimple* mFade; // 3C
    WindowConfirmSingle* mSavedWindow; // 40
    u8 unk44[0x4];
    al::SimpleLayoutAppearWaitEnd* mSavingWindow; // 48
    s32 mPhotoNum; // 4C
    s32 mPhotoIndex; // 50
};

namespace rp { bool isPhotoOpened(s32 index); } // 00138D64
namespace rp { const char**getPhotoFileNames(); } // 00140F04
namespace rp { void startWritePhoto(s32 index); } // 0014CB74
namespace rp { void loadPhotos(const char**names, s32 num); } // 0014CB98
namespace rp { PhotoWriteState updatePhotoWrite(); } // 0014CBF4
namespace rp { bool isPhotosLoaded(); } // 0014CC10
namespace rp { void destroySdCardAccess(al::IUseAudioKeeper* a0); } // 001891CC
namespace rp { void createSdCardAccess(bool isInit); } // 001891E8
void func_001CEAF0(al::EffectSystem* a0); // 001CEAF0
namespace rp { const char* getPhotoLayoutName(s32 index); } // 0025EB80
namespace rp { void setPaneSystemMessage(al::LayoutActor* actor, const char* paneName, const char* messageName, const char* label); } // 002D1680
namespace rp { WindowConfirmSingle* createWindowPhotoSaved(const al::LayoutInitInfo& info); } // 002D17DC

extern const char* sPhotoFileNames[12];
extern PhotoAlbumSceneNrvAppear sPhotoAlbumSceneNrvAppear;
extern PhotoAlbumSceneNrvSelect sPhotoAlbumSceneNrvSelect;
extern PhotoAlbumSceneNrvSave sPhotoAlbumSceneNrvSave;
extern PhotoAlbumSceneNrvSaveEnd sPhotoAlbumSceneNrvSaveEnd;
extern PhotoAlbumSceneNrvSaveFail sPhotoAlbumSceneNrvSaveFail;
extern PhotoAlbumSceneNrvEnd sPhotoAlbumSceneNrvEnd;
extern PhotoAlbumMenuNrvSelect sPhotoAlbumMenuNrvSelect;
extern PhotoLayoutNrvSave sPhotoLayoutNrvSave;
