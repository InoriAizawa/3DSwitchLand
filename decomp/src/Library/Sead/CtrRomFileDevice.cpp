#include "Library/Sead/CtrRomFileDevice.hpp"


sead::CtrRomFileDevice::~CtrRomFileDevice()
{

}

const char* sead::CtrRomFileDevice::getArchiveName()
{
    return "rom";
}
