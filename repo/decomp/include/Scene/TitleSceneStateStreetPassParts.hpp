#pragma once


class TitleSceneStateStreetPassNrvStart;
class WindowConfirm;
class WindowConfirmSingle;
namespace al { class LayoutInitInfo; }

namespace rp { void setStreetPassSettingShown(); } // 0016AF38
namespace rp { bool isStreetPassSettingShown(); } // 0016BE24
namespace rp { WindowConfirm* createWindowStreetPassSetting(const al::LayoutInitInfo& info); } // 002D143C
namespace rp { WindowConfirmSingle* createWindowStreetPassBegin00(const al::LayoutInitInfo& info); } // 002D1A48
namespace rp { WindowConfirmSingle* createWindowStreetPassBegin01(const al::LayoutInitInfo& info); } // 002D1A90
namespace rp { WindowConfirmSingle* createWindowStreetPassBegin02(const al::LayoutInitInfo& info); } // 002D1AD8
namespace rp { WindowConfirmSingle* createWindowStreetPassDisable(const al::LayoutInitInfo& info); } // 002D1B20
namespace rp { WindowConfirmSingle* createWindowStreetPassSuccess(const al::LayoutInitInfo& info); } // 002D1B64
namespace rp { WindowConfirmSingle* createWindowStreetPassWireless(const al::LayoutInitInfo& info); } // 002D1BA8
namespace rp { WindowConfirmSingle* createWindowStreetPassNotAvailable(const al::LayoutInitInfo& info); } // 002D1C5C
namespace rp { WindowConfirmSingle* createWindowStreetPassParentalLock(const al::LayoutInitInfo& info); } // 002D1CAC
namespace rp { WindowConfirmSingle* createWindowStreetPassMessageBoxFull(const al::LayoutInitInfo& info); } // 002D1D00

extern TitleSceneStateStreetPassNrvStart sTitleSceneStateStreetPassNrvStart;
