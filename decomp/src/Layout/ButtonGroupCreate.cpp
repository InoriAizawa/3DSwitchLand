#include "Layout/ButtonGroupCreate.hpp"

#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/CameraMenu.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void rp::addButton(ButtonGroup* group, al::LayoutActor* layout, const char* paneName, const char* name, s32 id, const char* seName)
{
    ButtonInitInfo buttonInitInfo;
    buttonInitInfo.mPaneName = NULL;
    buttonInitInfo.mName = NULL;
    buttonInitInfo.mId = -1;
    buttonInitInfo.mIsNoTouch = false;
    buttonInitInfo.mIsStartAppear = false;
    buttonInitInfo.mIdSet = NULL;
    buttonInitInfo.mSeName = NULL;
    buttonInitInfo.mSeMax = 0;
    buttonInitInfo.set(paneName, name, id, seName);
    group->addButton(layout, buttonInitInfo);
}

ButtonGroup* rp::createButtonGroup(al::LayoutInitInfo* info)
{
    return (ButtonGroup*)new ButtonGroup(info, false, false);
}
