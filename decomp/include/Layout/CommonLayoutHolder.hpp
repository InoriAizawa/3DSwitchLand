#pragma once

#include "Library/Scene/ISceneObjTypes.hpp"
#include "Types.hpp"

class ChangeCover;
class GameCannonScope;
class GameCountUp;
class GameOneUp;
class Guide3D;
class GuideView3D;
class Spotlight;
class WindowConfirm;
class WindowMessage;
namespace al { class LayoutInitInfo; }
namespace al { class SimpleLayoutAppearWait; }
namespace al { class WipeSimple; }

// 0x3c bytes
class CommonLayoutHolder : public al::ISceneObj
{
public:
    CommonLayoutHolder(); // 00275630
    void createLayouts(const al::LayoutInitInfo& info); // 00274AA0
    void updateAreas(); // 0019C87C
    void killLayouts(); // 0019CA88

    GameOneUp* m1UpLayout; // 4
    GameCountUp* mCountUp; // 8
    Spotlight* mSpotLight; // C
    GameCannonScope* mCannonScope; // 10
    al::WipeSimple* mWhiteFadeUpper; // 14
    al::WipeSimple* mWhiteFadeLower; // 18
    WindowConfirm* mConfirmWindow; // 1C
    WindowMessage* mMessageWindow; // 20
    al::SimpleLayoutAppearWait* mLetterWindow; // 24
    ChangeCover* mChangeCover; // 28
    Guide3D* mGuide3D; // 2C
    GuideView3D* mGuideView3D; // 30
    bool mIsUseSpotLight; // 34
    bool mIsUseCannonScope; // 35
    bool mIsUseMessageWindow; // 36
    bool mIsUseLetterWindow; // 37
    bool mIsUseChangeCover; // 38
    bool mIsUseGuide3D; // 39
    bool mIsUseGuideView3D; // 3A
    u8 unk3B[0x1];
};
