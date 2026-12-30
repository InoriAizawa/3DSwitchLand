// The constructor of sead::Audio3DActor, which the game has inside this function.
static inline sead::Audio3DActor* createAudio3DActor()
{
    sead::Audio3DActor* actor = (sead::Audio3DActor*)operator new(sizeof(sead::Audio3DActor));
    if (actor == NULL) return NULL;
    __aeabi_memclr(actor, sizeof(sead::Audio3DActor));
    new ((u8*)actor + 0x4) nw::snd::Sound3DActor();
    new (&actor->mDisposer) sead::IDisposer();
    field<s32>(actor, 0x0) = (s32)data_003D732C;
    field<s32>(actor, 0x88) = (s32)data_003D73B8;
    field<s32>(actor, 0x5C) = (s32)data_003D73A4;
    field<s32>(actor, 0x4) = (s32)data_003D7380;
    return actor;
}

void al::SoundEmitter3D::init()
{
    mActor = createAudio3DActor();
    mActor->initialize((sead::Audio3DMgr*)func_001B8820());
    initShape();
    updateEmitPosition();
}
