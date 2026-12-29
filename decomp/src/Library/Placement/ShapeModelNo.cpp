#include "Library/Placement/ShapeModelNo.hpp"

#include "Library/Nn/NngxCmdlist.hpp"
#include "Types.hpp"

bool al::tryGetShapeModelNo(s32* shapeModelNo, const al::ByamlIter& iter)
{
    s32 modelNo;
    s32 isFound;
    *shapeModelNo = -1;
    if (((al::ByamlIter&)iter).isValid() && ((al::ByamlIter&)iter).tryGetIntByKey(&modelNo, "ShapeModelNo")) {
        s32 value = modelNo;
        if (value != -1) {
            isFound = 1;
            *shapeModelNo = value;
            return isFound;
        }
    }
    isFound = 0;
    return isFound;
}
