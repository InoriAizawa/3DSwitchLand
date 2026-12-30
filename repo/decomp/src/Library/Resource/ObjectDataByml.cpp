#include "Library/Resource/ObjectDataByml.hpp"

#include "Library/Resource/Resource.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/System/SystemKit.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

u8* al::getObjectDataByml(const sead::SafeString& archiveName, const sead::SafeString& bymlName)
{
    sead::FormatFixedSafeString<256> string("ObjectData/%s", archiveName.cstr());
    return alProjectInterface::getSystemKit()->mResourceSystem->findOrCreateResource(string)->getByml(bymlName);
}

bool KinopioHousePresentData::hasPresent()
{
    return !mIsEmpty ? mHasPresent : 0;
}
