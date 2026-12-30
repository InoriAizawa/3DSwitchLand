#include "Library/Memory/CourseSelectResourceHeap.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Resource/ResourceFind.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/Application.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void rp::createCourseSelectResourceHeap()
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
    systemKit2->mMemorySystem->createCourseSelectHeap();
    al::SystemKit* systemKit3 = alProjectInterface::getSystemKit();
    al::addResourceCategory("\203\122\201\133\203\130\203\132\203\214\203\116\203\147" /* コースセレクト */, 64, systemKit3->mMemorySystem->mCourseSelectResourceHeap);
    al::setCurrentCategoryName("\203\122\201\133\203\130\203\132\203\214\203\116\203\147" /* コースセレクト */);
    al::clearFileLoaderEntries();
    al::pushSoundHeapLevel("\203\122\201\133\203\130\203\132\203\214\203\116\203\147" /* コースセレクト */);
    sead::Heap* prevHeap = (sead::Heap*)prevHeapValue;
    if (prevHeapValue != 1) sHeapMgr->setCurrentHeap(prevHeap);
}

al::PartsModel* al::createPartsModel(al::LiveActor* parent, const al::ActorInitInfo& info, const char* name, const char* archiveName, const char* suffix, sead::Matrix34f* mtx)
{
    al::PartsModel* partsModel;
    sead::Matrix34f* baseMtx_ = mtx;
    partsModel = new al::PartsModel(name);
    if (!baseMtx_) baseMtx_ = parent->getBaseMtx();
    (partsModel)->initPartsModelBySuffix(parent, info, archiveName, suffix, baseMtx_);
    return partsModel;
}
