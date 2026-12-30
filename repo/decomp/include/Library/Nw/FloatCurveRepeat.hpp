#pragma once

#include "Types.hpp"

namespace nw { namespace anim { f32 clampAtStart(f32 frame, f32 startFrame, f32 endFrame); } } // 002C9CC8
namespace nw { namespace anim { f32 clampAtEnd(f32 frame, f32 startFrame, f32 endFrame); } } // 002C9CD8
namespace nw { namespace anim { f32 repeatMirroredBeforeStart(f32 frame, f32 startFrame, f32 endFrame); } } // 002C9D48
namespace nw { namespace anim { f32 repeatBeforeStart(f32 frame, f32 startFrame, f32 endFrame); } } // 002C9D98
namespace nw { namespace anim { f32 repeatMirroredAfterEnd(f32 frame, f32 startFrame, f32 endFrame); } } // 002C9DD4
namespace nw { namespace anim { f32 repeatAfterEnd(f32 frame, f32 startFrame, f32 endFrame); } } // 002C9E24
