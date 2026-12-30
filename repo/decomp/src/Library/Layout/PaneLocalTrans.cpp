#include "Library/Layout/PaneLocalTrans.hpp"

#include "Item/ItemStockDirectorStock.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nw/Pane.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"

void al::setPaneLocalTrans(al::LayoutActor* actor, const sead::SafeString& paneName, const sead::Vector3f& trans)
{
    nw::lyt::Pane* pane = al::getPane(actor, paneName);
    pane->mTranslate = trans;
    pane->mFlags &= 0xCF;
}
