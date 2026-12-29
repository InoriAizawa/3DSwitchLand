#include "Library/Layout/LayoutHide.hpp"

#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nw/Layout.hpp"

void al::hideLayout(al::LayoutActor* layout)
{
    nw::lyt::Layout* nwLayout = al::getLayout(layout);
    al::hidePaneRecursive(nwLayout->mRootPane);
}
