#pragma once

#include "Library/Nn/SndVoiceImpl.hpp"
#include "Types.hpp"

namespace nn { namespace os { class LightEvent; } }
namespace nn { namespace srv { class EventNotificationHandler; } }

// A nn::srv::NotificationHandler that signals an event, here the one for the SD card.
// 0x14 bytes, as far as is known
class nn::srv::EventNotificationHandler
{
public:
    virtual void handleNotification(); // 00392A60 v00

    nn::srv::NotificationHandlerLink mLink; // 4
    u32 mNotificationId; // C
    nn::os::LightEvent* mEvent; // 10
};
