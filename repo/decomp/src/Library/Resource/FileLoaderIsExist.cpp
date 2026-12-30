#include "Library/Resource/FileLoaderIsExist.hpp"

#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Raw.hpp"
#include "Scene/FileLoader.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool al::isExistFile(const sead::SafeString& path)
{
    s32 b8[2];
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    al::FileLoader* fileLoader = systemKit->mFileLoader;
    s32 v = field<s32>(b8, 0x4);
    if (0 != 0) fileLoader = NULL;
    field<s32>(b8, 0x4) = v;
    if (0 == 0) fileLoader = (al::FileLoader*)fileLoader->mFileDevice;
    field<u8>(b8, 0x0) = 0;
    ((sead::FileDevice*)fileLoader)->tryIsExistFile((bool*)b8, path);
    return field<s8>(b8, 0x0);
}
