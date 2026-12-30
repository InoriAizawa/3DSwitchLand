#pragma once

#include "Types.hpp"

namespace sead { class Matrix44f; }

namespace sead { void getFrustum(f32* top, f32* bottom, f32* left, f32* right, f32* nearDistance, f32* farDistance, const sead::Matrix44f& projection); } // 002D9C18
