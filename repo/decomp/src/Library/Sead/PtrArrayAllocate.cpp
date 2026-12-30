#include "Library/Sead/PtrArrayAllocate.hpp"

#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void* sead::allocatePtrArrayBuffer(sead::PtrArrayImpl* array, s32 capacity, sead::Heap* heap, s32 alignment)
{
    if (capacity <= 0) return array;
    void* buffer = allocFromHeap(capacity << 2, heap, alignment);
    if (buffer) {
        array->mPtrs = (void**)buffer;
        array->mPtrNum = 0;
        array->mPtrNumMax = capacity;
    }
    return buffer;
}

void al::ActorInitInfo::initViewIdHost(al::ByamlIter* placementInfo, const al::ActorInitInfo& hostInfo)
{
    mPlacementInfo = placementInfo;
    mLayoutInitInfo = hostInfo.mLayoutInitInfo;
    mExecuteDirector = hostInfo.mExecuteDirector;
    mEffectSystem = hostInfo.mEffectSystem;
    mClippingViewId = hostInfo.mClippingViewId;
}

bool al::tryGetArg5(f32* arg, const al::ActorInitInfo& info)
{
    return al::tryGetArgF32(arg, *info.mPlacementInfo, "Arg5");
}

f32 al::getMclAnimFrame(al::LiveActor* actor)
{
    return actor->mModelKeeper->mModelCtr->mMclAnim->getFrame();
}

ButtonGroup* rp::createButtonGroupUseCursor(const al::LayoutInitInfo& info)
{
    return (ButtonGroup*)new ButtonGroup((al::LayoutInitInfo*)&info, true, false);
}

NamedFlags::NamedFlags(const char**names, s32 num)
{
    mFlags = 0;
    mNames = names;
    mNum = num;
}
