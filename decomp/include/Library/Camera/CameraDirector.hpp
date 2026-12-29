#pragma once

#include "Library/Scene/ISceneObjTypes.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }
namespace al { class CameraAreaUpdater; }
namespace al { class CameraDashAngleTuner; }
namespace al { class CameraDirector; }
namespace al { class CameraInterpole; }
namespace al { class CameraParamVision; }
namespace al { class CameraRotator; }
namespace al { class CameraSwitcher; }
namespace al { class CameraTicket; }
namespace al { class CameraTicketHolder; }
namespace al { class CameraTicketId; }
namespace al { class CameraWaver; }
namespace al { class ExceptionCamera; }
namespace al { class PropellerCamera; }
namespace sead { class LookAtCamera; }
namespace sead { class PerspectiveProjection; }
namespace sead { class StereoCamera; }

// 0x44 bytes
class al::CameraDirector : public al::ISceneObj
{
public:
    CameraDirector(); // 001491E4
    void createParts(); // 00148FE8
    void init(const al::ByamlIter& cameraParam, const al::ByamlIter& railInfos); // 00148CD0
    al::CameraTicket* createTicket(const al::CameraTicketId& id); // 00148F94
    void update(); // 0027768C
    void updateProjection(); // 002745BC
    void endTicketCamera(al::CameraTicket* ticket); // 00148CC0

    sead::LookAtCamera* mLookAtCamera; // 4
    sead::LookAtCamera* mBaseLookAtCamera; // 8
    sead::PerspectiveProjection* mProjection; // C
    sead::StereoCamera* mStereoCamera; // 10
    f32 mStereoLevel; // 14
    al::CameraParamVision* mDefaultVisionParam; // 18
    al::CameraTicketHolder* mTicketHolder; // 1C
    al::ExceptionCamera* mExceptionCamera; // 20
    al::CameraSwitcher* mSwitcher; // 24
    al::CameraInterpole* mInterpole; // 28
    al::PropellerCamera* mPropellerCamera; // 2C
    al::CameraDashAngleTuner* mDashAngleTuner; // 30
    al::CameraRotator* mRotator; // 34
    al::CameraWaver* mWaver; // 38
    al::CameraAreaUpdater* mCameraAreaUpdater; // 3C
    bool mIsCameraStarted; // 40
    bool mIsRequestReset; // 41
    u8 unk42[0x2];
};
