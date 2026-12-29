#include "Library/Sead/Path.hpp"

#include "Item/ItemDirectorGet.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Eft/EditorCamera.hpp"
#include "Library/Eft/ParticleCalc.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Sead/SafeStringCompare.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool sead::Path::getDriveName(sead::BufferedSafeString* driveName, const sead::SafeString& path)
{
    s32 hasDrive;
    driveName->trim(0);
    s32 index = findStringIndex(path, ":");
    if (index == -1) {
        hasDrive = 0;
    } else {
        if ((u32)(s32)driveName != (u32)(s32)&path) {
            *((char*)driveName->mStringTop) = 0;
            copyStringAt(driveName, 0, path, index);
        }
        hasDrive = 1;
    }
    return hasDrive;
}

void sead::Path::getPathExceptDrive(sead::BufferedSafeString* pathNoDrive, const sead::SafeString& path)
{
    pathNoDrive->trim(0);
    s32 index = findStringIndex(path, "://");
    if (index == -1) {
        copyStringAt(pathNoDrive, 0, path, -1);
        return;
    }
    const char* length = (const char*)path.calcLength();
    const char* newLength = (const char*)(index + 3);
    s32 start = 0;
    if ((s32)newLength >= start) {
        newLength = length;
        start = index + 3;
        if ((s32)newLength >= start) length = path.mStringTop;
    }
    copyStringAt(pathNoDrive, 0, sead::SafeString((s32)newLength < start ? (const char*)data_003F3620 : &length[index + 3]), -1);
}

void nw::eft::EmitterSet::killEndlessEmitters()
{
    for (s32 i = 0; mCreatedEmitterNum > i; i++) {
        nw::eft::EmitterInstance* emitters = mEmitters[i];
        if (emitters->mCreateId == mId && emitters->mData->mParticleLife == 0x7FFFFFFF) mSystem->killEmitter(emitters);
    }
}

nw::eft::EmitterSet::EmitterSet()
{
    mEmitterNum = 0;
    mCreatedEmitterNum = 0;
    mId = 0;
    mColor.r = cColorElementMin;
    mColor.g = cColorElementMin;
    mColor.b = cColorElementMin;
    mColor.a = cColorElementMax;
}
