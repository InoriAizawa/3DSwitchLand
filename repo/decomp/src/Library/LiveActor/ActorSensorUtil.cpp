#include "Library/LiveActor/ActorSensorUtil.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/ModelMaterialIndex.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::hideMaterialMesh(al::LiveActor* actor, const char* materialName)
{
    s32* meshOffsetsEnd2;
    s32* meshOffsetsBegin3;
    al::ModelKeeper* modelKeeper = actor->mModelKeeper;
    s32 materialIndex = al::findModelMaterialIndex(modelKeeper, materialName);
    s32 i = 0;
    s32 v3 = i;
    nw::gfx::Model* gfxModel = modelKeeper->mModelCtr->mGfxModel;
    s32* meshEnd = gfxModel->mMeshOffsetsEnd;
    s32* meshBegin = gfxModel->mMeshOffsetsBegin;
    if (meshBegin == meshEnd) {
        nw::gfx::ResTransformNode* resource = gfxModel->mResource;
        s32 v4 = field<s32>(resource, 0xB8);
        meshBegin = v4 != 0 ? (s32*)((u8*)resource + v4 + 0xB8) : (s32*)v3;
        meshEnd = &meshBegin[field<s32>(resource, 0xB4)];
    }
    if ((s32)((u32)(s32)((u8*)meshEnd + -(s32)meshBegin) >> 2) > 0) {
        do {
            s32* meshOffsetsBegin2 = gfxModel->mMeshOffsetsBegin;
            if (meshOffsetsBegin2 == gfxModel->mMeshOffsetsEnd) {
                nw::gfx::ResTransformNode* resource2 = gfxModel->mResource;
                s32 v5 = field<s32>(resource2, 0xB8);
                meshOffsetsBegin2 = v5 != 0 ? (s32*)((u8*)resource2 + v5 + 0xB8) : (s32*)v3;
            }
            s32 meshOffsetsBegin22 = meshOffsetsBegin2[i];
            s32* p = &meshOffsetsBegin2[i];
            i++;
            s32 mesh = (s32)(meshOffsetsBegin22 != 0 ? (u8*)p + meshOffsetsBegin22 : (u8*)(void*)v3);
            if (field<s32>(mesh, 0x1C) == materialIndex) field<u8>(mesh, 0x24) = v3;
            meshOffsetsEnd2 = gfxModel->mMeshOffsetsEnd;
            meshOffsetsBegin3 = gfxModel->mMeshOffsetsBegin;
            if (meshOffsetsBegin3 == meshOffsetsEnd2) {
                nw::gfx::ResTransformNode* resource3 = gfxModel->mResource;
                s32 v7 = field<s32>(resource3, 0xB8);
                meshOffsetsBegin3 = v7 != 0 ? (s32*)((u8*)resource3 + v7 + 0xB8) : (s32*)v3;
                meshOffsetsEnd2 = &meshOffsetsBegin3[field<s32>(resource3, 0xB4)];
            }
        } while ((s32)((u32)(s32)((u8*)meshOffsetsEnd2 + -(s32)meshOffsetsBegin3) >> 2) > i);
    }
}
