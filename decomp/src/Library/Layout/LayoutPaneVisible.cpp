#include "Library/Layout/LayoutPaneVisible.hpp"

#include "Library/Clipping/ViewFrustum.hpp"
#include "Library/Layout/LayoutActor.hpp"

void al::hidePaneGroup(al::LayoutActor* layout, const char* groupName)
{
    layout->mLayoutKeeper->findPaneGroup(groupName)->hide();
}
