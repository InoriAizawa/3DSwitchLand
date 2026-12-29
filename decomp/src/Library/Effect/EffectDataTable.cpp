#include "Library/Effect/EffectDataTable.hpp"

#include "Library/Effect/EffectEmitEmitter.hpp"
#include "Library/Execute/ExecutorUserRegister.hpp"
#include "Library/LiveActor/EffectActionInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Util/StructInits.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);

al::EffectDataTable::EffectDataTable()
{
    const char* drawGroupName;
    sead::Vector3f posOffset;
    s32 drawGroup;
    s32 currentObjectNum;
    mObjectNum = 0;
    mObjectInfos = NULL;
    al::ByamlIter tableIter(al::findOrCreateResource("EffectData/EffectData")->getByml("EffectDataTable"));
    s32 size = tableIter.getSize();
    mObjectNum = size;
    mObjectInfos = (al::EffectObjectInfo**)operator new[](size << 2);
    s32 objectNum = mObjectNum;
    for (s32 i = 0; objectNum > i; i++) {
        al::ByamlIter objectIterInit;
        tableIter.tryGetIterByIndex(&objectIterInit, i);
        al::EffectObjectInfo* objectInfo = new al::EffectObjectInfo();
        mObjectInfos[i] = objectInfo;
        objectIterInit.tryGetStringByKey((const char**)objectInfo, "ObjectName");
        al::ByamlIter effectListIterInit;
        objectIterInit.tryGetIterByKey(&effectListIterInit, "EffectList");
        s32 effectNum = effectListIterInit.getSize();
        field<s32>(objectInfo, 0x4) = effectNum;
        void* effectInfos = operator new[](effectNum * 0x50 + 8);
        if (effectInfos) {
            field<s32>(effectInfos, 0x0) = 0x50;
            field<s32>(effectInfos, 0x4) = effectNum;
            constructArray((u8*)effectInfos + 0x8, (void*)&construct<al::EffectInfo>, 0x50, effectNum);
            effectInfos = (u8*)effectInfos + 0x8;
        }
        field<s32>(objectInfo, 0x8) = (s32)effectInfos;
        for (s32 j = 0; field<s32>(objectInfo, 0x4) > j; j++) {
            al::ByamlIter effectIterInit;
            effectListIterInit.tryGetIterByIndex(&effectIterInit, j);
            const char**effectInfo = (const char**)(field<s32>(objectInfo, 0x8) + j * 0x50);
            effectIterInit.tryGetStringByKey(effectInfo, "EffectName");
            al::ByamlIter resourceListIterInit;
            effectIterInit.tryGetIterByKey(&resourceListIterInit, "ResourceList");
            s32 resourceNum = resourceListIterInit.getSize();
            effectInfo[1] = (const char*)resourceNum;
            void* resourceInfos = operator new[](resourceNum << 4);
            if (resourceInfos) constructArray(resourceInfos, (void*)&construct<al::EffectResourceInfo>, 16, resourceNum);
            effectInfo[2] = (const char*)resourceInfos;
            for (s32 k = 0; (s32)effectInfo[1] > k; k++) {
                const char* resourceInfo = &effectInfo[2][k * 16];
                al::ByamlIter resourceIterInit;
                resourceListIterInit.tryGetIterByIndex(&resourceIterInit, k);
                resourceIterInit.tryGetStringByKey((const char**)resourceInfo, "ResourceName");
                resourceIterInit.tryGetStringByKey((const char**)&resourceInfo[4], "MaterialType");
            }
            drawGroupName = NULL;
            if (effectIterInit.tryGetStringByKey(&drawGroupName, "DrawGroup")) {
                if (al::isEqualString(drawGroupName, "Player")) {
                    effectInfo[3] = (const char*)1;
                } else {
                    if (al::isEqualString(drawGroupName, "Base2D")) {
                        drawGroup = 2;
                    } else if (al::isEqualString(drawGroupName, "2D")) {
                        drawGroup = 3;
                    } else if (al::isEqualString(drawGroupName, "BottomBase2D")) {
                        drawGroup = 4;
                    } else {
                        if (!al::isEqualString(drawGroupName, "Bottom2D")) goto LBB;
                        drawGroup = 5;
                    }
                    effectInfo[3] = (const char*)drawGroup;
                }
            }
        LBB:;
            effectIterInit.tryGetStringByKey(&effectInfo[4], "JointName");
            if (effectIterInit.isExistKey("EmitIgnoreRotate")) field<u8>(effectInfo, 0x3C) = 1;
            if (effectIterInit.isExistKey("EmitIgnoreScale")) field<u8>(effectInfo, 0x3D) = 1;
            if (effectIterInit.isExistKey("DeleteAtClipping")) field<u8>(effectInfo, 0x3E) = 1;
            if (effectIterInit.isExistKey("FollowPos")) field<u8>(effectInfo, 0x3F) = 1;
            if (effectIterInit.isExistKey("FollowMtx")) field<u8>(effectInfo, 0x40) = 1;
            if (effectIterInit.isExistKey("NeedProgramInfo")) field<u8>(effectInfo, 0x41) = 1;
            if (effectIterInit.isExistKey("DirectPos")) field<u8>(effectInfo, 0x44) = 1;
            posOffset.x = 0.0f;
            posOffset.y = 0.0f;
            posOffset.z = 0.0f;
            if (al::tryGetByamlIntV3f(&posOffset, effectIterInit, "PosOffset")) {
                (f32&)effectInfo[5] = (f32)bits(posOffset.x);
                (f32&)effectInfo[6] = (f32)bits(posOffset.y);
                s32 posOffsetZ = bits(posOffset.z);
                field<u8>(effectInfo, 0x45) = 1;
                (f32&)effectInfo[7] = (f32)posOffsetZ;
            }
            effectIterInit.tryGetFloatByKey((f32*)&effectInfo[8], "Scale");
            effectIterInit.tryGetFloatByKey((f32*)&effectInfo[9], "ParticleScale");
            effectIterInit.tryGetFloatByKey((f32*)&effectInfo[10], "EmitRatio");
            if (al::tryGetByamlColor((sead::Color4f*)&effectInfo[11], effectIterInit, "Color")) field<u8>(effectInfo, 0x46) = 1;
            al::ByamlIter actionListIterInit;
            if (effectIterInit.tryGetIterByKey(&actionListIterInit, "ActionList")) {
                s32 actionNum = actionListIterInit.getSize();
                effectInfo[18] = (const char*)actionNum;
                void* actionInfos = operator new[](actionNum * 0x14);
                if (actionInfos) constructArray(actionInfos, (void*)&construct<al::EffectActionInfo>, 0x14, actionNum);
                effectInfo[19] = (const char*)actionInfos;
                for (s32 m = 0; (s32)effectInfo[18] > m; m++) {
                    al::ByamlIter actionIterInit;
                    actionListIterInit.tryGetIterByIndex(&actionIterInit, m);
                    const char* actionInfo = &effectInfo[19][m * 20];
                    actionIterInit.tryGetStringByKey((const char**)actionInfo, "ActionName");
                    actionIterInit.tryGetIntByKey((s32*)&actionInfo[4], "StartFrame");
                    actionIterInit.tryGetIntByKey((s32*)&actionInfo[8], "EndFrame");
                    actionIterInit.tryGetBoolByKey((bool*)&actionInfo[12], "KeepEmitter");
                }
            }
        }
        objectNum = mObjectNum;
    }
    s32 n = 0;
    if (objectNum - 1 > 0) {
        do {
            currentObjectNum = mObjectNum;
            s32 otherIndex = n + 1;
            while (currentObjectNum > otherIndex) {
                al::EffectObjectInfo** objectInfos = mObjectInfos;
                al::EffectObjectInfo* objectInfoA = objectInfos[n];
                al::EffectObjectInfo* objectInfoB = objectInfos[otherIndex];
                if (strcasecmp(objectInfoA->mObjectName, objectInfoB->mObjectName) > 0) {
                    mObjectInfos[n] = objectInfoB;
                    mObjectInfos[otherIndex] = objectInfoA;
                }
                currentObjectNum = mObjectNum;
                otherIndex++;
            }
            n++;
        } while (currentObjectNum - 1 > n);
    }
}
