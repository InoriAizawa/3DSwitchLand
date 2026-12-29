#include "Library/Nerve/NerveSmoothValue.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Layout/LayoutAllocator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Model/JointFunctorCallback.hpp"
#include "Library/Model/JointScaler.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nw/Skeleton.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Resource/ResourceFind.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Raw.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/Application.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern f32 data_003A9840;
extern f32 data_003A9844;
extern u8 data_003D9394[];

f32 al::calcNerveSmoothValue(al::IUseNerve* user, s32 startStep, s32 endStep, f32 start, f32 end)
{
    return al::lerpValue(al::calcSmoothRate(al::calcNerveRate(user, startStep, endStep)), start, end);
}

void rp::createSceneResourceHeap(const char* stageName)
{
    s32 prevHeapValue;
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    sead::Heap* sequenceHeap = systemKit->mMemorySystem->mSequenceHeap;
    if (!sequenceHeap) {
        prevHeapValue = 1;
    } else {
        prevHeapValue = (s32)sHeapMgr->setCurrentHeap(sequenceHeap);
    }
    al::SystemKit* systemKit2 = alProjectInterface::getSystemKit();
    systemKit2->mMemorySystem->createSceneResourceHeap(stageName);
    al::SystemKit* systemKit3 = alProjectInterface::getSystemKit();
    al::addResourceCategory("\203\126\201\133\203\223" /* シーン */, 128, systemKit3->mMemorySystem->mSceneResourceHeap);
    al::setCurrentCategoryName("\203\126\201\133\203\223" /* シーン */);
    al::clearFileLoaderEntries();
    al::pushSoundHeapLevel("\203\126\201\133\203\223" /* シーン */);
    sead::Heap* prevHeap = (sead::Heap*)prevHeapValue;
    if (prevHeapValue != 1) sHeapMgr->setCurrentHeap(prevHeap);
}

al::JointScaler* al::initJointScaler(al::LiveActor* actor, bool* isValid, s32 maxJointNum)
{
    s32 b28[3];
    al::JointScaler* jointScaler;
    new (b28) al::LayoutAllocator(sead::Heap::getCurrent());
    al::JointFunctorCallback* callback = new al::JointFunctorCallback((nw::os::IAllocator*)b28, al::getModelSkeleton(actor->mModelKeeper->mModelCtr->mGfxModel));
    jointScaler = new al::JointScaler((S_001DC9A0_*)callback, isValid, maxJointNum);
    f32 functorRate = data_003A9840;
    f32 functorValue = data_003A9844;
    void* functor = operator new(16);
    if (functor) {
        field<s32>(functor, 0x4) = (s32)jointScaler;
        field<f32>(functor, 0x8) = functorRate;
        field<f32>(functor, 0xC) = functorValue;
        field<s32>(functor, 0x0) = (s32)data_003D9394;
    }
    field<s32>(callback, 0xC) = (s32)functor;
    nw::gfx::Skeleton* skeleton = al::getModelSkeleton(actor->mModelKeeper->mModelCtr->mGfxModel);
    skeleton->mPreCalculateCallbacks->pushBack(callback);
    return jointScaler;
}
