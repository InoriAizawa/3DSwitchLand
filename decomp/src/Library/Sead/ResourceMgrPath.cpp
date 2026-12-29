#include "Library/Sead/ResourceMgrPath.hpp"

#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/FileDeviceMgr.hpp"
#include "Library/Sead/Path.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

sead::FileDevice* sead::FileDeviceMgr::findDeviceFromPath(const sead::SafeString& path, sead::BufferedSafeString* pathNoDrive)
{
    sead::FileDevice* device;
    sead::FileDevice* result;
    sead::FixedSafeString<32> driveName;
    if (!sead::Path::getDriveName(&driveName, path)) {
        device = mDefaultDevice;
        if (!device) {
            result = NULL;
            return result;
        }
    } else {
        device = findDevice(driveName);
    }
    if (pathNoDrive) sead::Path::getPathExceptDrive(pathNoDrive, path);
    result = device;
    return result;
}
