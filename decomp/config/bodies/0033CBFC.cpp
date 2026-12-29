void nw::lyt::drawPaneTree(nw::lyt::Pane* pane, nw::lyt::DrawInfo* drawInfo, nw::lyt::Drawer* drawer)
{
    pane->drawSelf(drawInfo, drawer);
    nw::ut::internal::LinkListNode* end = &pane->mChildren.mNode;
    for (nw::ut::internal::LinkListNode* node = end->mNext; node != end; node = node->mNext) {
        nw::lyt::Pane* child = (nw::lyt::Pane*)((u8*)node + -0x4);
        if ((child->mFlags & 1) != 0) nw::lyt::drawPaneTree(child, drawInfo, drawer);
    }
}
