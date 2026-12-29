#include "Library/Execute/ExecutorActorModelDrawBaseParts.hpp"

#include "Library/Execute/ExecutorActorModelDrawBase.hpp"
#include "Library/Execute/ExecutorActorModelDrawModelCache.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::ExecutorActorModelDrawBase::updateLight(al::ActorLightCtrl* lightCtrl)
{

}

void al::ExecutorActorModelDrawBase::createLightType(s32* defaultLightType)
{
    s32 defaultLightType2 = *defaultLightType;
    s32 lightType = mLightType;
    if (lightType != 0) defaultLightType2 = lightType;
    void* p = operator new(4);
    if (p) field<s32>(p, 0x0) = defaultLightType2;
    mLightTypePtr = (s32*)p;
}

al::ExecutorActorModelDrawBase::ExecutorActorModelDrawBase(const char* name)
{
    mName = name;
    mModel = NULL;
    mResModel = NULL;
    mResFile = NULL;
    mRenderContext = NULL;
    mLightType = 0;
    mLightTypePtr = NULL;
    mListLightTypePtr = NULL;
}
