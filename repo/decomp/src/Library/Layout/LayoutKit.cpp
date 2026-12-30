#include "Library/Layout/LayoutKit.hpp"

#include "Layout/ButtonBack.hpp"
#include "Library/Layout/FontHolder.hpp"
#include "Library/Layout/LayoutStereoCameraMatrix.hpp"
#include "Library/Layout/PaneMessage.hpp"
#include "Library/Memory/GfxMemoryMgr.hpp"
#include "Library/Resource/ResourceSystem.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/Application.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::LayoutKit::draw(const char* listName)
{
    al::ExecuteDirector* executeDirector = mExecuteDirector;
    if (!executeDirector) return;
    executeDirector->draw(listName);
}

void al::LayoutKit::endInit()
{
    mLayoutSystem->resetProjection();
}

void al::createPlayerShaderVariation(const sead::SafeString& category)
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mMemorySystem->mGfxMemoryMgr->clearCurrentHeap();
    al::SystemKit* systemKit2 = alProjectInterface::getSystemKit();
    systemKit2->mMemorySystem->savePlayerVramPosition();
    al::createCategoryShader((const char*)&category);
    al::SystemKit* systemKit3 = alProjectInterface::getSystemKit();
    systemKit3->mMemorySystem->mGfxMemoryMgr->useAllHeap();
}

void al::LayoutKit::createExecutorListTable()
{
    al::ExecuteDirector* executeDirector = mExecuteDirector;
    if (!executeDirector) return;
    executeDirector->createExecutorListTable();
}

void al::initLayoutInitInfo(al::LayoutInitInfo* info, al::LayoutKit* kit)
{
    info->init(kit->mExecuteDirector, kit->mEffectSystem);
}

al::LayoutInitInfo::LayoutInitInfo()
{
    mExecuteDirector = NULL;
    unk4 = 0;
    mEffectSystem = NULL;
}

al::LayoutKit::LayoutKit(al::FontHolder* fontHolder)
{
    mLayoutCameraInfo = NULL;
    mFontHolder = fontHolder;
    mExecuteDirector = NULL;
    mEffectSystem = NULL;
    unk10 = 0;
    mLayoutSystem = NULL;
}
