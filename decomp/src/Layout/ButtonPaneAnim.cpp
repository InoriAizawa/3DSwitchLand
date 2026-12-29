#include "Layout/ButtonPaneAnim.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroup.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/Layout/LayoutPaneVisible.hpp"
#include "Types.hpp"

ButtonPaneAnim::ButtonPaneAnim(al::LayoutActor* layout, const char* groupName)
{
    mLayout = layout;
    mGroupName = groupName;
}

void ButtonPaneAnim::hide()
{
    al::hidePaneGroup(mLayout, mGroupName);
}

void ButtonPaneAnim::show()
{
    al::showPaneGroup(mLayout, mGroupName);
}

void ButtonPaneAnim::start(const char* animName, s32 animIndex)
{
    al::LayoutActor* layout = getLayout();
    al::startPaneGroupAnim(layout, mGroupName, animName, animIndex);
}

bool ButtonPaneAnim::isEnd()
{
    return al::isPaneGroupAnimEnd(getLayout(), mGroupName, 0);
}

al::LayoutActor* ButtonPaneAnim::getLayout()
{
    return mLayout;
}
