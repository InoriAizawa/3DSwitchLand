#include "Layout/CommonLayoutHolder.hpp"

#include "Types.hpp"

CommonLayoutHolder::CommonLayoutHolder()
{
    mIsUseGuide3D = true;
    m1UpLayout = NULL;
    mCountUp = NULL;
    mSpotLight = NULL;
    mCannonScope = NULL;
    mWhiteFadeUpper = NULL;
    mWhiteFadeLower = NULL;
    mConfirmWindow = NULL;
    mMessageWindow = NULL;
    mLetterWindow = NULL;
    mChangeCover = NULL;
    mGuide3D = NULL;
    mGuideView3D = NULL;
    mIsUseSpotLight = false;
    mIsUseCannonScope = false;
    mIsUseMessageWindow = false;
    mIsUseLetterWindow = false;
    mIsUseChangeCover = false;
    mIsUseGuideView3D = false;
}
