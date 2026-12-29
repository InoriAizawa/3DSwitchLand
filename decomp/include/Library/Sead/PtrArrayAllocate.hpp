#pragma once

#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class ButtonGroup;
namespace al { class ActorInitInfo; }
namespace al { class LayoutInitInfo; }
namespace al { class LiveActor; }

namespace sead { void* allocatePtrArrayBuffer(sead::PtrArrayImpl* array, s32 capacity, sead::Heap* heap, s32 alignment); } // 0026AC58
namespace al { bool tryGetArg5(f32* arg, const al::ActorInitInfo& info); } // 0026ACC0
namespace al { f32 getMclAnimFrame(al::LiveActor* actor); } // 0026ACD4
namespace rp { ButtonGroup* createButtonGroupUseCursor(const al::LayoutInitInfo& info); } // 0026ACE4
