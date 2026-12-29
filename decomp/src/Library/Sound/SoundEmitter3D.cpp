#include "Library/Sound/SoundEmitter3D.hpp"

#include "Library/Cfl/CflManager.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Model/ModelKeeperJointMtx.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/Ubl.hpp"
#include "Library/Nw/Sound3DActor.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Sead/Audio3DActor.hpp"
#include "Library/Sead/Audio3DActorDelete.hpp"
#include "Library/Sead/Audio3DMgr.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Library/Sound/SoundEmitter.hpp"
#include "Library/Sound/SoundEmitterAmbient.hpp"
#include "Library/Sound/SoundHandle.hpp"
#include "Library/Sound/SoundPosition3D.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 func_001B8820()
{
    al::SeadAudioPlayer* seadAudioPlayer = al::getSeadAudioPlayer();
    return (s32)seadAudioPlayer->mAudio3DMgr;
}

bool al::SoundEmitter3D::startSound(sead::SoundHandle* handle, u32 soundId, void* startInfo)
{
    sead::Audio3DActor* actor = mActor;
    if (handle) handle = (sead::SoundHandle*)&handle->mHandle;
    return actor->startSound((nw::snd::SoundHandle*)handle, soundId, startInfo);
}

void al::SoundEmitter3D::update()
{
    updateEmitPosition();
}

void al::SoundEmitter3D::updateEmitPosition()
{
    updateShape();
    sead::Vector3f* vector3f = al::getSoundListenerPosition();
    sead::Vector3f* vector3f2 = calcEmitPosition(*vector3f);
    sead::Audio3DActor* actor = mActor;
    actor->setPosition(*vector3f2);
    f32 x13 = vector3f2->x - vector3f->x;
    f32 x14 = vector3f2->y - vector3f->y;
    f32 x15 = vector3f2->z - vector3f->z;
    f32 x16 = x13 * x13 + x14 * x14 + x15 * x15;
    mPriority = sMaxEmitDistanceSq < x16 ? -1 : data_003A2A88 - toInt(sEmitPriorityRate * x16);
}

void al::SoundEmitter3D::resetPosition()
{
    sead::Audio3DActor* actor = mActor;
    actor->resetPosition();
}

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

sead::Vector3f* al::getSoundListenerPosition()
{
    al::SeadAudioPlayer* seadAudioPlayer = al::getSeadAudioPlayer();
    return &seadAudioPlayer->mAudio3DMgr->mListener->mPosition;
}

al::SoundEmitter3D::SoundEmitter3D(const sead::SafeString& name, al::SoundPosition3D* position)
    : al::SoundEmitter(name)
{
    mActor = NULL;
    mPosition = position;
    mPriority = 0;
}

s32 al::SoundEmitter3D::getPriority()
{
    return mPriority;
}
