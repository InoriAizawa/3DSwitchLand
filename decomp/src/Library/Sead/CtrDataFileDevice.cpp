#include "Library/Sead/CtrDataFileDevice.hpp"


sead::CtrDataFileDevice::~CtrDataFileDevice()
{

}

const char* sead::CtrDataFileDevice::getArchiveName()
{
    return "data";
}
