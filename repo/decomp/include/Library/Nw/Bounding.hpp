#pragma once

#include "Library/Nw/Pane.hpp"

namespace nw { namespace lyt { class Bounding; } }
namespace nw { namespace lyt { class ResPane; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0xd4 bytes, as far as is known
class nw::lyt::Bounding : public nw::lyt::Pane
{
public:
    Bounding(nw::lyt::ResPane* resBounding); // 002B9370
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033DF7C v08

};
