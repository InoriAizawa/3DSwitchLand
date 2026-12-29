#pragma once

#include "Math/Vector.hpp"

namespace al { class LayoutInitInfo; }
namespace al { class LiveActorKit; }
namespace al { class MessageHolder; }
namespace nw { namespace lyt { class Pane; } }

namespace rp { void setPaneMessageRecursive(nw::lyt::Pane* pane, al::MessageHolder* messageHolder, const char* messageName); } // 00243E80
namespace al { bool isInPane(nw::lyt::Pane* pane, const sead::Vector2f& position); } // 00243F40
namespace al { void initLayoutInitInfo(al::LayoutInitInfo* info, al::LiveActorKit* kit); } // 00243FF0
