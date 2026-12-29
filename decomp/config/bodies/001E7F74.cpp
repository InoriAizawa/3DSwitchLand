// Makes the actor's model and, where its file asks for one, the silhouette that shows behind walls.
void al::initActorModel(al::LiveActor* actor, const al::ActorInitInfo& info, const al::ByamlIter& iter, const char* archivePath, s32 blendAnimMax, const char* animArchivePath)
{
    al::ByamlIter& actorIter = (al::ByamlIter&)iter;
    bool isFixedModel = false;
    al::ByamlIter executorIter;
    const char* executorName = NULL;
    if (actorIter.tryGetIterByKey(&executorIter, "Executor") && executorIter.tryGetStringByKey(&executorName, "CategoryName")) {
        if (al::isEqualString(executorName, "\203\126\203\213\203\107\203\142\203\147\203\202\203\146\203\213" /* シルエットモデル */)) {
            al::ModelKeeper* silhouetteKeeper = new al::ModelKeeper();
            silhouetteKeeper->initResource(archivePath, animArchivePath, false);
            silhouetteKeeper->initSilhouetteMaterial();
            silhouetteKeeper->createModel(blendAnimMax, NULL);
            actor->mModelKeeper = silhouetteKeeper;
            silhouetteKeeper->createModel(blendAnimMax, NULL);
            actor->mModelKeeper = silhouetteKeeper;
            return;
        }
        if (al::isEqualSubString(executorName, "\214\305\222\350\222\156\214\140" /* 固定地形 */)) isFixedModel = true;
    }

    al::ByamlIter modelIter;
    if (actorIter.tryGetIterByKey(&modelIter, "Model")) {
        const char* silhouetteName = NULL;
        if (modelIter.tryGetStringByKey(&silhouetteName, "SilhouetteModel")) {
            sead::FormatFixedSafeString<128> silhouettePath("ObjectData/%s", silhouetteName);
            const char* silhouettePathString = silhouettePath.cstr();
            al::ModelKeeper* modelKeeper = new al::ModelKeeper();
            modelKeeper->initResource(archivePath, animArchivePath, false);
            modelKeeper->createModel(blendAnimMax, NULL);
            actor->mModelKeeper = modelKeeper;
            modelKeeper->enableMaterialFog();
            modelKeeper->mSilhouetteModel = new al::SilhouetteModel(actor, info, silhouettePathString, "\203\126\203\213\203\107\203\142\203\147\203\202\203\146\203\213" /* シルエットモデル */, 0);
            sead::Matrix34f baseMtx;
            vcall<void>(actor->mPoseKeeper, 0x40, &baseMtx);
            al::setModelMtxAndScale(actor, baseMtx, *vcall<sead::Vector3f*>(actor->mPoseKeeper, 0x4));
            return;
        }
        if (modelIter.tryGetStringByKey(&silhouetteName, "CustomSilhouetteModel")) {
            sead::FormatFixedSafeString<128> silhouettePath("ObjectData/%s", silhouetteName);
            const char* silhouetteExecutorName = NULL;
            modelIter.tryGetStringByKey(&silhouetteExecutorName, "SilhouetteExecName");
            const char* silhouettePathString = silhouettePath.cstr();
            al::ModelKeeper* modelKeeper = new al::ModelKeeper();
            modelKeeper->initResource(archivePath, animArchivePath, false);
            modelKeeper->createModel(blendAnimMax, NULL);
            actor->mModelKeeper = modelKeeper;
            modelKeeper->enableMaterialFog();
            modelKeeper->mSilhouetteModel = new al::SilhouetteModel(actor, info, silhouettePathString, silhouetteExecutorName, 1);
            sead::Matrix34f baseMtx;
            vcall<void>(actor->mPoseKeeper, 0x40, &baseMtx);
            al::setModelMtxAndScale(actor, baseMtx, *vcall<sead::Vector3f*>(actor->mPoseKeeper, 0x4));
            return;
        }
    }

    al::ModelKeeper* modelKeeper = new al::ModelKeeper();
    modelKeeper->initResource(archivePath, animArchivePath, isFixedModel);
    if (!actorIter.isValid() || !actorIter.isExistKey("UseMaterialFogEnableFlag")) modelKeeper->enableMaterialFog();
    modelKeeper->createModel(blendAnimMax, NULL);
    actor->mModelKeeper = modelKeeper;
    sead::Matrix34f baseMtx;
    vcall<void>(actor->mPoseKeeper, 0x40, &baseMtx);
    al::setModelMtxAndScale(actor, baseMtx, *vcall<sead::Vector3f*>(actor->mPoseKeeper, 0x4));
}
