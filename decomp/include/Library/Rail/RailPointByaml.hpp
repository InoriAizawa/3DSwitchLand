#pragma once

#include "Math/Vector.hpp"

namespace al { class ByamlIter; }

namespace al { bool tryGetRailPointHandleNext(sead::Vector3f* handle, const al::ByamlIter& pointIter); } // 001E4B34
namespace al { bool tryGetRailPointHandlePrev(sead::Vector3f* handle, const al::ByamlIter& pointIter); } // 001E4BCC
