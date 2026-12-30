#include "MapObj/GeneratorBox.hpp"
#include "Types.hpp"

bool GeneratorBox::isInHurry()
{
    return (u32)(mTimer - 1) <= 0x63 ? 1 : 0;
}
