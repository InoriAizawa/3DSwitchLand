#include "Library/LiveActor/ModelMaterialIndex.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Which of the model's materials has that name, or -1.
s32 al::findModelMaterialIndex(al::ModelKeeper* modelKeeper, const char* materialName)
{
    nw::ut::ResDictionary* b10;
    nw::gfx::ResTransformNode* resModel = modelKeeper->mModelCtr->mGfxModel->mResource;
    if (resModel && (0x40000092 & ~resModel->mTypeInfo) != 0) resModel = NULL;
    if (resModel) {
        s32 v = field<s32>(resModel, 0xC0);
        s32 materialDic = (s32)(v == 0 ? NULL : (u8*)resModel + v + 0xC0);
        const char* p = (const char*)materialDic;
        s32 v3 = 0;
        if ((u32)(s32)p != (u32)v3) {
            p = materialName;
            v3 = 0;
        }
        b10 = (nw::ut::ResDictionary*)materialDic;
        if ((u32)(s32)p != (u32)v3) {
            nw::ut::ResDictionaryNode* resDictionaryNode = nw::ut::findDictionaryNode(&b10, materialName, strlen(materialName));
            if (resDictionaryNode) {
                resModel = (nw::gfx::ResTransformNode*)((s32)((u8*)resDictionaryNode + -(s32)b10 - 0x1C) >> 4);
                return (s32)resModel;
            }
        }
        return -1;
    }
    return (s32)resModel;
}
