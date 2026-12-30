#include "Library/Camera/CameraFactoryCreate.hpp"

#include "Camera/ParallelTargetCamera.hpp"
#include "Camera/ParallelVersusCamera.hpp"
#include "Camera/RailTowerCamera.hpp"
#include "Demo/DemoBase.hpp"
#include "Demo/DemoDefault.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Demo/DemoLastLetter.hpp"
#include "Demo/DemoLuigiLetter.hpp"
#include "Demo/DemoLuigiRescue.hpp"
#include "Demo/DemoOpening.hpp"
#include "Demo/DemoWorldInterval.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/DemoTargetCamera.hpp"
#include "Library/Camera/FixAllSpotCamera.hpp"
#include "Library/Camera/FixPosSpotCamera.hpp"
#include "Library/Camera/FollowCamera.hpp"
#include "Library/Camera/ParallelCamera.hpp"
#include "Library/Camera/ProgramableCamera.hpp"
#include "Library/Camera/TowerTargetCamera.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"

al::Camera* al::createFollowCamera(const char* name)
{
    return (al::Camera*)new al::FollowCamera(name);
}

al::Camera* al::createParallelCamera(const char* name)
{
    return (al::Camera*)new al::ParallelCamera(name);
}

// The camera that the data call "RailTower".
al::Camera* rp::createRailTowerCamera(const char* name)
{
    return (al::Camera*)new RailTowerCamera(name);
}

al::Camera* al::createDemoTargetCamera(const char* name)
{
    return (al::Camera*)new al::DemoTargetCamera(name);
}

al::Camera* al::createFixAllSpotCamera(const char* name)
{
    return (al::Camera*)new al::FixAllSpotCamera(name);
}

al::Camera* al::createFixPosSpotCamera(const char* name)
{
    return (al::Camera*)new al::FixPosSpotCamera(name);
}

al::Camera* al::createProgramableCamera(const char* name)
{
    return (al::Camera*)new al::ProgramableCamera(name);
}

al::Camera* al::createTowerTargetCamera(const char* name)
{
    return (al::Camera*)new al::TowerTargetCamera(name);
}

al::Camera* rp::createParallelTargetCamera(const char* name)
{
    return (al::Camera*)new ParallelTargetCamera(name);
}

al::Camera* rp::createParallelVersusCamera(const char* name)
{
    return (al::Camera*)new ParallelVersusCamera(name);
}

DemoBase* rp::createDemoDefault(const char* stageName)
{
    return (DemoBase*)new DemoDefault(stageName);
}

DemoBase* rp::createDemoEndRoll(const char* stageName)
{
    return (DemoBase*)new DemoEndRoll(stageName);
}

DemoBase* rp::createDemoOpening(const char* stageName)
{
    return (DemoBase*)new DemoOpening(stageName);
}

DemoBase* rp::createDemoLastLetter(const char* stageName)
{
    return (DemoBase*)new DemoLastLetter(stageName);
}

DemoBase* rp::createDemoLuigiLetter(const char* stageName)
{
    return (DemoBase*)new DemoLuigiLetter(stageName);
}

DemoBase* rp::createDemoLuigiRescue(const char* stageName)
{
    return (DemoBase*)new DemoLuigiRescue(stageName);
}

DemoBase* rp::createDemoWorldInterval(const char* stageName)
{
    return (DemoBase*)new DemoWorldInterval(stageName);
}
