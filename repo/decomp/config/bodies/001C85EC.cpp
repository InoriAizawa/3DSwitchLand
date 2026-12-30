al::ActionAnimCtrl* al::ActionAnimCtrl::tryCreate(al::LiveActor* actor, const char* modelName, const char* suffix)
{
    al::ModelKeeper* modelKeeper = actor->mModelKeeper;
    if (modelKeeper) {
        sead::FormatFixedSafeString<128> fileName;
        al::createFileNameBySuffix(&fileName, data_003F0278, suffix);
        if (!al::isExistAnimResourceYaml(actor, fileName.cstr(), NULL)) {
            if (!suffix || !al::isExistAnimResourceYaml(actor, data_003F0278, NULL)) return NULL;
            modelKeeper = (al::ModelKeeper*)operator new(0x18);
            if (modelKeeper) {
                new (modelKeeper) al::ActionAnimCtrl(actor, modelName, NULL);
                return (al::ActionAnimCtrl*)modelKeeper;
            }
        } else {
            return new al::ActionAnimCtrl(actor, modelName, suffix);
        }
    }
    return (al::ActionAnimCtrl*)modelKeeper;
}
