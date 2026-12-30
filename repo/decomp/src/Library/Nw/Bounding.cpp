#include "Library/Nw/Bounding.hpp"

#include "Library/Nw/Pane.hpp"
#include "Library/Nw/ResExtUserDataList.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"

nw::lyt::Bounding::Bounding(nw::lyt::ResPane* resBounding)
    : nw::lyt::Pane(resBounding)
{

}

nw::ut::internal::RuntimeTypeInfo* nw::lyt::Bounding::getRuntimeTypeInfo()
{
    return &sBoundingTypeInfo;
}
