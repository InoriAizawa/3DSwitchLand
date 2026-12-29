#pragma once

#include "Types.hpp"

namespace nn { namespace fnd { class IAllocator; } }

namespace rp { void initPhotoLibrary(nn::fnd::IAllocator* allocator, nn::fnd::IAllocator* fileAllocator, bool isUseTwl, bool isUseSdmc, u32 maxFileSize); } // 002FF3D4
