#pragma once

#include "Types.hpp"

void setSdCardNotificationEvent(s32* event); // 001ECB0C
namespace nn { namespace srv { s32 subscribe(s32 notificationId); } } // 001FB53C
