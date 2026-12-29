#pragma once

#include "Library/Nw/LinkListNode.hpp"

namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class PaneLink; } }

// 0xc bytes, as far as is known
class nw::lyt::PaneLink
{
public:
    nw::ut::internal::LinkListNode mLink; // 0
    nw::lyt::Pane* mTarget; // 8
};
