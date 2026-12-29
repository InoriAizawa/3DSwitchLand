void al::initActorByInitActorFile(al::LiveActor* actor, const al::ActorInitInfo& info, const sead::SafeString& actorName, const sead::SafeString& archivePath, const char* suffix)
{
    f32 b3184;
    const char* b2180;
    const char* animArcName2;
    f32 transOffset2;
    const char* b133c;
    s32 b1188[45];
    f32 transOffset;
    f32 b33c;
    s32 b338;
    s32 b2a8[70];
    const char* b178;
    const char* animArcName;
    s32 b154;
    const char* b150;
    const char* b14c;
    f32 bfc;
    f32 bf8;
    s32 size2;
    s32 y;
    const char* animArchivePath;
    f32 z;
    al::Resource* resource = al::findOrCreateResource(archivePath);
    sead::FormatFixedSafeString<128> yamlName;
    al::createFileNameBySuffix(&yamlName, "InitActor", suffix);
    al::ByamlIter initActorIter(resource->getByml(yamlName));
    field<s32>(b2a8, 0xC) = 0;
    if (initActorIter.tryGetStringByKey((const char**)((s32)b2a8 + 0xC), "Pose")) {
        s32 poseName = field<s32>(b2a8, 0xC);
        field<s32>(b2a8, 0x4) = poseName;
        if (poseName != 0) {
            s32 i = 0;
            while (!al::isEqualString((const char*)((s32*)&data_003EF600)[i * 2], (const char*)field<s32>(b2a8, 0x4))) {
                i++;
                if (i >= 4) goto L39;
            }
            s32 initPoseFunction = data_003EF604[i * 2];
            if (initPoseFunction != 0) ((void (*)(s32))initPoseFunction)((s32)actor);
        }
    }
L39:;
    al::initActorSRT(actor, info);
    al::ByamlIter modelIter;
    if (initActorIter.tryGetIterByKey(&modelIter, "Model")) {
        animArcName = NULL;
        modelIter.tryGetStringByKey(&animArcName, "AnimArc");
        field<s32>(b2a8, 0x110) = 1;
        modelIter.tryGetIntByKey((s32*)((s32)b2a8 + 0x110), "BlendAnimMax");
        s32 animArcName3 = (s32)animArcName;
        if (animArcName3 == 0) {
            animArchivePath = NULL;
        } else {
            new (b2a8) sead::FormatFixedSafeString<256>("ObjectData/%s", animArcName3);
            animArchivePath = ((sead::SafeString*)b2a8)->cstr();
        }
        const char* archivePathString = archivePath.cstr();
        al::initActorModel(actor, info, initActorIter, archivePathString, field<s32>(b2a8, 0x110), animArchivePath);
    }
    if (actor->mModelKeeper) {
        s32 hasModel = al::isExistModel(actor);
        if (hasModel != 0) {
            field<s32>(b2a8, 0x4) = (s32)b2a8 + 0xC;
            const char* lightYamlName = "InitLight";
            field<s32>(b2a8, 0x8) = 64;
            field<u8>(b2a8, 0x4B) = 0;
            field<u8>(b2a8, 0xC) = 0;
            field<s32>(b2a8, 0x0) = (s32)data_003D7AF8;
            if (suffix) {
                ((sead::BufferedSafeString*)b2a8)->format("InitLight_%s", suffix);
                if (al::isExistModelResourceYaml(actor, ((sead::SafeString*)b2a8)->cstr(), NULL)) lightYamlName = ((sead::SafeString*)b2a8)->cstr();
            }
            if (al::isExistModelResourceYaml(actor, lightYamlName, NULL)) {
                al::ByamlIter lightIter(al::getModelResourceYaml(actor, lightYamlName, NULL));
                al::initActorLight(actor, lightIter);
            }
        }
    }
    new ((void*)((s32)b2a8 + 16)) al::ByamlIter();
    if (initActorIter.tryGetIterByKey((al::ByamlIter*)((s32)b2a8 + 16), "MaterialController")) {
        new (b2a8) al::ByamlIter();
        if (!((al::ByamlIter*)((s32)b2a8 + 16))->tryGetIterByKey((al::ByamlIter*)b2a8, "ProjTex1dRelTransY")) {
            if (((al::ByamlIter*)((s32)b2a8 + 16))->tryGetIterByKey((al::ByamlIter*)b2a8, "ProjTex1dLocalTransY")) {
                field<f32>(b2a8, 0x8) = 0.0f;
                ((al::ByamlIter*)b2a8)->tryGetFloatByKey((f32*)((s32)b2a8 + 8), "Offset");
                transOffset = 300.0f;
                ((al::ByamlIter*)b2a8)->tryGetFloatByKey(&transOffset, "HeightScale");
                al::initMaterialProjTex1dFollowTransY(actor, field<f32>(b2a8, 0x8), transOffset);
            }
        } else {
            transOffset2 = 0.0f;
            ((al::ByamlIter*)b2a8)->tryGetFloatByKey(&transOffset2, "Offset");
            field<f32>(b2a8, 0x8) = 300.0f;
            ((al::ByamlIter*)b2a8)->tryGetFloatByKey((f32*)((s32)b2a8 + 8), "HeightScale");
            al::initMaterialProjTex1dRelTransY(actor, transOffset2, field<f32>(b2a8, 0x8));
        }
    }
    new ((void*)((s32)b2a8 + 8)) al::ByamlIter();
    if (initActorIter.tryGetIterByKey((al::ByamlIter*)((s32)b2a8 + 8), "Executor")) {
        field<s32>(b2a8, 0x0) = 0;
        if (!((al::ByamlIter*)((s32)b2a8 + 8))->tryGetStringByKey((const char**)b2a8, "CategoryName")) {
            al::initExecutorDefault(actor, info);
        } else {
            al::initExecutor(actor, info, (const char*)field<s32>(b2a8, 0x0));
        }
    }
    field<s32>(b2a8, 0x4) = (s32)b2a8 + 0xC;
    field<s32>(b2a8, 0x8) = 128;
    field<u8>(b2a8, 0x8B) = 0;
    field<u8>(b2a8, 0xC) = 0;
    field<s32>(b2a8, 0x0) = (s32)data_003D7ABC;
    al::createFileNameBySuffix((sead::BufferedSafeString*)b2a8, "InitSensor", suffix);
    field<s32>(b2a8, 0x90) = (s32)b2a8 + 0x98;
    field<s32>(b2a8, 0x94) = 128;
    field<u8>(b2a8, 0x117) = 0;
    field<u8>(b2a8, 0x98) = 0;
    field<s32>(b2a8, 0x8C) = (s32)data_003D7ABC;
    al::createFileNameBySuffix((sead::BufferedSafeString*)((s32)b2a8 + 0x8C), "init", suffix);
    al::ByamlIter byamlIter;
    sead::FormatFixedSafeString<128> string("%s.byml", ((sead::SafeString*)b2a8)->cstr());
    if (!resource->isExistFile(string)) {
        new ((void*)((s32)b1188 + 0x28)) sead::FormatFixedSafeString<128>("%s.byml", ((sead::SafeString*)((s32)b2a8 + 0x8C))->cstr());
        if (!resource->isExistFile(*(sead::SafeString*)((s32)b1188 + 0x28))) goto L1D1;
        al::ByamlIter byamlIter3(resource->getByml(*(sead::SafeString*)((s32)b2a8 + 0x8C)));
        byamlIter3.tryGetIterByKey(&byamlIter, "Sensor");
        if (byamlIter.getSize() <= 0) goto L1D1;
    } else {
        al::ByamlIter byamlIter6(resource->getByml(*(sead::SafeString*)b2a8));
        byamlIter = byamlIter6;
    }
    size2 = byamlIter.getSize();
    if (size2 > 0) {
        al::initHitSensor(actor, size2);
        s32 j = 0;
        do {
            new ((void*)((s32)b1188 + 64)) al::ByamlIter();
            if (byamlIter.tryGetIterByIndex((al::ByamlIter*)((s32)b1188 + 64), j)) {
                b2180 = NULL;
                if (((al::ByamlIter*)((s32)b1188 + 64))->tryGetStringByKey(&b2180, "Name")) {
                    b150 = NULL;
                    if (((al::ByamlIter*)((s32)b1188 + 64))->tryGetStringByKey(&b150, "Type")) {
                        b3184 = 0.0f;
                        ((al::ByamlIter*)((s32)b1188 + 64))->tryGetFloatByKey(&b3184, "Radius");
                        b154 = 8;
                        ((al::ByamlIter*)((s32)b1188 + 64))->tryGetIntByKey(&b154, "MaxCount");
                        s32 x89 = bits(sead::Vector3f::zero.x);
                        y = bits(sead::Vector3f::zero.y);
                        field<s32>(b1188, 0x30) = bits(sead::Vector3f::zero.z);
                        field<s32>(b1188, 0x28) = x89;
                        field<s32>(b1188, 0x2C) = y;
                        al::tryGetByamlV3f((sead::Vector3f*)((s32)b1188 + 0x28), *(al::ByamlIter*)((s32)b1188 + 64));
                        s32 v80 = alSensorFunction::findSensorTypeByName(b150);
                        if (v80 == 0xD) b154 = 0;
                        al::addHitSensor(actor, b2180, v80, (u16)b154, b3184, *(sead::Vector3f*)((s32)b1188 + 0x28));
                        b14c = NULL;
                        ((al::ByamlIter*)((s32)b1188 + 64))->tryGetStringByKey(&b14c, "Joint");
                        const char* p11 = b14c;
                        if (p11) al::setHitSensorJointMtx(actor, b2180, p11);
                    }
                }
            }
            j++;
        } while (j < size2);
    }
L1D1:;
    al::ByamlIter byamlIter2;
    if (initActorIter.tryGetIterByKey(&byamlIter2, "Collision")) {
        b178 = NULL;
        byamlIter2.tryGetStringByKey(&b178, "Name");
        field<s32>(b2a8, 0x4) = (s32)b2a8 + 0xC;
        field<s32>(b2a8, 0x8) = 256;
        field<u8>(b2a8, 0x10B) = 0;
        field<u8>(b2a8, 0xC) = 0;
        field<s32>(b2a8, 0x0) = (s32)data_003D7AD0;
        if (!b178) b178 = al::getBaseName(al::getResourceName(resource));
        al::HitSensor* hitSensor2 = NULL;
        field<s32>(b2a8, 0x10C) = 0;
        if (byamlIter2.tryGetStringByKey((const char**)((s32)b2a8 + 0x10C), "Sensor")) hitSensor2 = al::getHitSensor(actor, (const char*)field<s32>(b2a8, 0x10C));
        sead::Matrix34f* matrix34f = NULL;
        animArcName2 = NULL;
        byamlIter2.tryGetStringByKey(&animArcName2, "Joint");
        const char* animArcName22 = animArcName2;
        if (animArcName22) matrix34f = al::getJointMtxPtr(actor, animArcName22);
        al::initActorCollisionWithResource(actor, resource, b178, hitSensor2, matrix34f, suffix);
    }
    new ((void*)((s32)b2a8 + 16)) al::ByamlIter();
    if (initActorIter.tryGetIterByKey((al::ByamlIter*)((s32)b2a8 + 16), "Collider")) {
        b33c = 0.0f;
        ((al::ByamlIter*)((s32)b2a8 + 16))->tryGetFloatByKey(&b33c, "Radius");
        s32 y2 = bits(sead::Vector3f::zero.y);
        field<s32>(b2a8, 0x4) = bits(sead::Vector3f::zero.x);
        field<s32>(b2a8, 0x8) = y2;
        al::tryGetByamlV3f((sead::Vector3f*)((s32)b2a8 + 4), *(al::ByamlIter*)((s32)b2a8 + 16));
        actor->initCollider(0, b33c, field<f32>(b2a8, 0x8));
    }
    new ((void*)((s32)b2a8 + 8)) al::ByamlIter();
    if (initActorIter.tryGetIterByKey((al::ByamlIter*)((s32)b2a8 + 8), "Effect")) {
        b133c = NULL;
        if (((al::ByamlIter*)((s32)b2a8 + 8))->tryGetStringByKey(&b133c, "Name")) al::initActorEffectKeeper(actor, info, b133c);
    }
    field<s32>(b2a8, 0x10) = 0;
    field<s32>(b2a8, 0x0) = 0;
    if (al::tryGetLayoutSoundInfo(initActorIter, (const char**)((s32)b2a8 + 16), (s32*)b2a8)) al::initActorSeKeeper(actor, sead::SafeString((const char*)field<s32>(b2a8, 0x10)), field<s32>(b2a8, 0x0), NULL, NULL);
    new ((void*)((s32)b2a8 + 8)) al::ByamlIter();
    if (initActorIter.tryGetIterByKey((al::ByamlIter*)((s32)b2a8 + 8), "Rail") && al::isExistRail(info)) actor->initRailKeeper(info);
    new (b2a8) al::ByamlIter();
    if (initActorIter.tryGetIterByKey((al::ByamlIter*)b2a8, "Switch")) {
        s32 v124 = ((al::ByamlIter*)b2a8)->isExistKey("UseAppear");
        if (v124 != 0) {
            al::IUseStageSwitch* iUseStageSwitch = (al::IUseStageSwitch*)(void*)actor;
            if (iUseStageSwitch) iUseStageSwitch = &((al::IUseStageSwitch&)*actor);
            al::initStageSwitchAppear(iUseStageSwitch, info);
        }
        s32 v128 = ((al::ByamlIter*)b2a8)->isExistKey("UseKill");
        if (v128 != 0) {
            al::IUseStageSwitch* iUseStageSwitch2 = (al::IUseStageSwitch*)(void*)actor;
            if (iUseStageSwitch2) iUseStageSwitch2 = &((al::IUseStageSwitch&)*actor);
            al::initStageSwitchKill(iUseStageSwitch2, info);
        }
        s32 v132 = ((al::ByamlIter*)b2a8)->isExistKey("UseDeadOn");
        if (v132 != 0) {
            al::IUseStageSwitch* iUseStageSwitch3 = (al::IUseStageSwitch*)(void*)actor;
            if (iUseStageSwitch3) iUseStageSwitch3 = &((al::IUseStageSwitch&)*actor);
            al::initSwitchDeadOn(iUseStageSwitch3, info);
        }
        s32 v136 = ((al::ByamlIter*)b2a8)->isExistKey("UseReadA");
        if (v136 != 0) {
            al::IUseStageSwitch* iUseStageSwitch4 = (al::IUseStageSwitch*)(void*)actor;
            if (iUseStageSwitch4) iUseStageSwitch4 = &((al::IUseStageSwitch&)*actor);
            al::initStageSwitchA(iUseStageSwitch4, info);
        }
        s32 v140 = ((al::ByamlIter*)b2a8)->isExistKey("UseWriteA");
        if (v140 != 0) {
            al::IUseStageSwitch* iUseStageSwitch5 = (al::IUseStageSwitch*)(void*)actor;
            if (iUseStageSwitch5) iUseStageSwitch5 = &((al::IUseStageSwitch&)*actor);
            al::initStageSwitchWriteA(iUseStageSwitch5, info);
        }
        s32 v144 = ((al::ByamlIter*)b2a8)->isExistKey("UseReadB");
        if (v144 != 0) {
            al::IUseStageSwitch* iUseStageSwitch6 = (al::IUseStageSwitch*)(void*)actor;
            if (iUseStageSwitch6) iUseStageSwitch6 = &((al::IUseStageSwitch&)*actor);
            al::initStageSwitchB(iUseStageSwitch6, info);
        }
        s32 v148 = ((al::ByamlIter*)b2a8)->isExistKey("UseWriteB");
        if (v148 != 0) {
            al::IUseStageSwitch* iUseStageSwitch7 = (al::IUseStageSwitch*)(void*)actor;
            if (iUseStageSwitch7) iUseStageSwitch7 = &((al::IUseStageSwitch&)*actor);
            al::initStageSwitchWriteB(iUseStageSwitch7, info);
        }
    }
    al::initActorClipping(actor, info);
    field<s32>(b2a8, 0x4) = (s32)b2a8 + 0xC;
    field<s32>(b2a8, 0x8) = 128;
    field<u8>(b2a8, 0x8B) = 0;
    field<u8>(b2a8, 0xC) = 0;
    field<s32>(b2a8, 0x0) = (s32)data_003D7ABC;
    al::createFileNameBySuffix((sead::BufferedSafeString*)b2a8, "InitClipping", suffix);
    al::ByamlIter byamlIter5;
    new (b1188) sead::FormatFixedSafeString<128>("%s.byml", ((sead::SafeString*)b2a8)->cstr());
    if (!resource->isExistFile(*(sead::SafeString*)b1188)) {
        field<s32>(b2a8, 0x90) = (s32)b2a8 + 0x98;
        field<s32>(b2a8, 0x94) = 128;
        field<u8>(b2a8, 0x117) = 0;
        field<u8>(b2a8, 0x98) = 0;
        field<s32>(b2a8, 0x8C) = (s32)data_003D7ABC;
        al::createFileNameBySuffix((sead::BufferedSafeString*)((s32)b2a8 + 0x8C), "InitActor", suffix);
        sead::FormatFixedSafeString<128> string2("%s.byml", ((sead::SafeString*)((s32)b2a8 + 0x8C))->cstr());
        if (resource->isExistFile(string2)) {
            al::ByamlIter byamlIter4(resource->getByml(*(sead::SafeString*)((s32)b2a8 + 0x8C)));
            byamlIter4.tryGetIterByKey(&byamlIter5, "Clipping");
        }
    } else {
        new ((void*)((s32)b2a8 + 0x90)) al::ByamlIter(resource->getByml(*(sead::SafeString*)b2a8));
        copy<2>(&byamlIter5, (void*)((s32)b2a8 + 0x90));
    }
    string.mBuffer[104] = 0;
    byamlIter5.tryGetBoolByKey((bool*)&string.mBuffer[104], "Invalidate");
    if (string.mBuffer[104] != 0) al::invalidateClipping(actor);
    bf8 = 0.0f;
    if (!byamlIter5.tryGetFloatByKey(&bf8, "Radius")) {
        if (actor->mModelKeeper) {
            sead::Vector3f* vector3f = &al::getScale(actor);
            f32 x190 = vector3f->x;
            f32 y3 = vector3f->y;
            if (!(x190 > 0.0f)) x190 = -x190;
            if (!(y3 > 0.0f)) y3 = -y3;
            z = vector3f->z;
            if (!(x190 > y3)) x190 = y3;
            if (!(z > 0.0f)) z = -z;
            if (x190 > z) z = x190;
            al::setClippingInfo(actor, NULL, al::calcModelBoundingRadius(actor) * z);
        }
    } else {
        al::setClippingInfo(actor, NULL, bf8);
    }
    bfc = 0.0f;
    if (byamlIter5.tryGetFloatByKey(&bfc, "NearClipDistance")) al::setNearClipDistance(actor, bfc);
    new ((void*)((s32)b2a8 + 8)) al::ByamlIter();
    if (initActorIter.tryGetIterByKey((al::ByamlIter*)((s32)b2a8 + 8), "GroupClipping")) {
        b338 = 16;
        ((al::ByamlIter*)((s32)b2a8 + 8))->tryGetIntByKey(&b338, "MaxCount");
        al::initGroupClipping(actor, info, b338);
    }
    if (actor->mModelKeeper) {
        s32 v187 = al::isExistModel(actor);
        if (v187 != 0) {
            field<s32>(b2a8, 0x4) = (s32)b2a8 + 0xC;
            const char* p16 = "InitShadow";
            field<s32>(b2a8, 0x8) = 64;
            field<u8>(b2a8, 0x4B) = 0;
            field<u8>(b2a8, 0xC) = 0;
            field<s32>(b2a8, 0x0) = (s32)data_003D7AF8;
            if (suffix) {
                ((sead::BufferedSafeString*)b2a8)->format("InitShadow_%s", suffix);
                if (al::isExistModelResourceYaml(actor, ((sead::SafeString*)b2a8)->cstr(), NULL)) p16 = ((sead::SafeString*)b2a8)->cstr();
            }
            if (al::isExistModelResourceYaml(actor, p16, NULL)) al::initActorShadow(actor, info, p16);
        }
    }
    new (b2a8) al::ByamlIter();
    if (initActorIter.tryGetIterByKey((al::ByamlIter*)b2a8, "Flag")) {
        new ((void*)((s32)b2a8 + 8)) al::ByamlIter();
        if (((al::ByamlIter*)b2a8)->tryGetIterByKey((al::ByamlIter*)((s32)b2a8 + 8), "MaterialCode")) al::validateMaterialCode(actor);
    }
    const char* p17 = al::getBaseName(actorName.cstr());
    al::initActorActionKeeper(actor, p17, suffix, NULL);
    if (actor->mModelKeeper && !al::tryStartActionIfExist(actor, p17)) {
        al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
        if (actorActionKeeper) actorActionKeeper->startActionWithAnim(p17);
    }
    if (actor->getNerveKeeper()) {
        al::NerveKeeper* nerveKeeper6 = actor->getNerveKeeper();
        if (nerveKeeper6->mActionCtrl) actor->startNerveAction();
    }
    if (!actor->mSubActorKeeper) al::initSubActorKeeper(actor, info, suffix, 0);
}
