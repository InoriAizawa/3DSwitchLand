#include "Library/Execute/ExecutorListLayoutDrawBaseParts.hpp"

#include "Library/Execute/ExecutorListLayoutDrawBase.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nw/Drawer.hpp"
#include "Library/Nw/Layout.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/ResExtUserDataList.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::lyt::Drawer::draw(nw::lyt::Layout* layout, nw::lyt::DrawInfo* drawInfo)
{
    if (layout) {
        nw::lyt::Pane* rootPane = layout->mRootPane;
        if (rootPane && (rootPane->mFlags & 1) != 0) nw::lyt::drawPaneTree(rootPane, drawInfo, this);
    }
}

void al::ExecutorListLayoutDrawBase::executeList()
{
    s32 layoutNum = mLayoutNum;
    s32 isAnyAlive = 0;
    s32 index = isAnyAlive;
    if (layoutNum > 0) {
        al::LayoutActor** layouts = mLayouts;
        do {
            al::LayoutActor* actor = layouts[index];
            index++;
            if (actor->mIsAlive) isAnyAlive = 1;
        } while (index < layoutNum);
        if (layoutNum > 0 && isAnyAlive != 0) {
            startDraw();
            for (s32 i = 0; mLayoutNum > i; i++) {
                al::LayoutActor* aliveActor = mLayouts[i];
                if (aliveActor->mIsAlive) {
                    nw::lyt::Layout* layout = al::getLayout(aliveActor);
                    s32 layoutSystem = field<s32>(this, 0x14);
                    ((nw::lyt::Drawer*)field<s32>(layoutSystem, 0xC))->draw(layout, (nw::lyt::DrawInfo*)field<s32>(layoutSystem, 0x8));
                }
            }
            s32 drawer = field<s32>(field<s32>(this, 0x14), 0xC);
            vcall<void>(drawer, 0x10, 0);
        }
    }
}

bool al::ExecutorListLayoutDrawBase::isActive()
{
    return mLayoutNum > 0 ? 1 : 0;
}
