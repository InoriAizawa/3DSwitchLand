#pragma once

#include "Types.hpp"

class ButtonGroup;
namespace al { class LayoutActor; }
namespace al { class MessageHolder; }
namespace cfl { class StoreData; }

namespace rp { void setPaneMiiPicture(al::LayoutActor* layout, const char* miiPaneName, const char* shadowPaneName, cfl::StoreData* mii, s32 color); } // 00266CC4
namespace rp { void resetButtonGroup(ButtonGroup* group); } // 00266D68
namespace rp { void setPaneSystemMessage(al::LayoutActor* layout, const char* paneName, al::MessageHolder* messageHolder, const char* label); } // 00266D98
