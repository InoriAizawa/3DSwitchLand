#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class Resource; }

namespace al { al::Resource* findResource(const sead::SafeString& path); } // 001CAD8C
namespace al { void removeResourceCategory(const sead::SafeString& name); } // 001CADB0
namespace al { void setCurrentCategoryName(const char* name); } // 001CAF9C
