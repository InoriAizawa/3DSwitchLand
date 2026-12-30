#include "Library/Layout/LayoutAnimTransformMapNode.hpp"

#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::LayoutAnimTransformMapNode::erase_()
{
    sead::StrTreeMap* map = mMap;
    field<s32>(this, 0x0) = (s32)map->mFreeNodes;
    map->mFreeNodes = (sead::StrTreeMapNode*)this;
    map->mNodeNum--;
}
