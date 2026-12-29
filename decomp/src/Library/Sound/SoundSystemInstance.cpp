#include "Library/Sound/SoundSystemInstance.hpp"


extern C_003D72CC* sSoundSystemInstance;

C_003D72CC::C_003D72CC()
{
    sSoundSystemInstance = this;
}
