#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::SceneBuilder::createChildren(nw::os::MemorySizeCalculator* calculator, nw::os::MemorySizeCalculator* deviceCalculator, nw::gfx::TransformNode* parent, nw::gfx::ResTransformNode* resource, nw::os::IAllocator* allocator, nw::os::IAllocator* deviceAllocator, bool isSizeOnly)
{
    s32 r4;
    s32 v6;
    if (resource) {
        s32 childrenOffset = resource->mChildrenOffset;
        if (childrenOffset != 0) r4 = (s32)((u8*)resource + childrenOffset + 0x24);
        s32 childrenOffset2 = resource->mChildrenOffset;
        if (childrenOffset == 0) r4 = 0;
        s32* p = &resource->mChildrenOffset;
        if (childrenOffset2 != 0) p = (s32*)((u8*)p + childrenOffset2);
        s32 childNum = resource->mChildNum;
        if (childrenOffset2 == 0) p = NULL;
        s32 v = (u32)r4 != (u32)(s32)&p[childNum] ? 0 : 1;
        if ((v ^ 1) != 0) {
            do {
                if (!isSizeOnly) {
                    s32 v2 = field<s32>(r4, 0x0);
                    createNode(NULL, NULL, parent, v2 != 0 ? (nw::gfx::ResTransformNode*)(v2 + r4) : NULL, allocator, deviceAllocator, true, false);
                } else {
                    createNode(calculator, deviceCalculator, NULL, resource, NULL, NULL, true, true);
                }
                s32 childrenOffset3 = resource->mChildrenOffset;
                s32 childNum2 = resource->mChildNum;
                r4 += 4;
                s32 v5 = (s32)(childrenOffset3 == 0 ? NULL : (u8*)resource + childrenOffset3 + 0x24);
                v6 = r4 != v5 + (childNum2 << 2) ? 0 : 1;
            } while ((v6 ^ 1) != 0);
        }
    }
}
