#pragma once

#include "Library/Nw/ModelDescription.hpp"

namespace nw { namespace gfx { class SkeletalModelDescription; } }
namespace nw { namespace gfx { class Skeleton; } }

// 0x20 bytes, as far as is known
class nw::gfx::SkeletalModelDescription : public nw::gfx::ModelDescription
{
public:
    nw::gfx::Skeleton* mSharedSkeleton; // 1C
};
