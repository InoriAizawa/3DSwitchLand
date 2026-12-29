#pragma once

#include "Raw.hpp"

class DemoBase;
namespace al { class Camera; }

namespace al { al::Camera* createFollowCamera(const char* name); } // 0039902C
namespace al { al::Camera* createParallelCamera(const char* name); } // 00399054
namespace rp { al::Camera* createRailTowerCamera(const char* name); } // 0039907C
namespace al { al::Camera* createDemoTargetCamera(const char* name); } // 003990A4
namespace al { al::Camera* createFixAllSpotCamera(const char* name); } // 003990CC
namespace al { al::Camera* createFixPosSpotCamera(const char* name); } // 003990F4
namespace al { al::Camera* createProgramableCamera(const char* name); } // 0039911C
namespace al { al::Camera* createTowerTargetCamera(const char* name); } // 00399144
namespace rp { al::Camera* createParallelTargetCamera(const char* name); } // 0039916C
namespace rp { al::Camera* createParallelVersusCamera(const char* name); } // 00399194
namespace rp { DemoBase* createDemoDefault(const char* stageName); } // 003991BC
namespace rp { DemoBase* createDemoEndRoll(const char* stageName); } // 003991E4
namespace rp { DemoBase* createDemoOpening(const char* stageName); } // 0039920C
namespace rp { DemoBase* createDemoLastLetter(const char* stageName); } // 00399234
namespace rp { DemoBase* createDemoLuigiLetter(const char* stageName); } // 0039925C
namespace rp { DemoBase* createDemoLuigiRescue(const char* stageName); } // 00399284
namespace rp { DemoBase* createDemoWorldInterval(const char* stageName); } // 003992AC
