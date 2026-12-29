#include "System/CloseApplication.hpp"

#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Types.hpp"

void rp::closeApplication()
{
    nn::applet::closeApplication(NULL, 0, sNoHandle);
}
