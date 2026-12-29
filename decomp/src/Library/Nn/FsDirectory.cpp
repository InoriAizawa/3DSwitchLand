#include "Library/Nn/FsDirectory.hpp"
#include "Library/Sead/FileDevice.hpp"

nn::fs::Directory* nn::fs::Directory::destroy()
{
    nn::fs::closeDirectory((void*)mDirectory.mDirectory);
    mDirectory.mDirectory = 0;
    return this;
}
